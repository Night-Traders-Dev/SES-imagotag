/**
 * @file drv_ble.h
 * @brief Bluetooth Low Energy Driver
 * 
 * This module provides a hardware-independent interface for BLE communication
 * on the SES-imagotag E300 device using the Qualcomm QCC710 SoC.
 */

#ifndef DRV_BLE_H
#define DRV_BLE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup drv_ble BLE Driver
 * @{
 */

/**
 * @brief BLE address type
 */
typedef enum {
    BLE_ADDR_TYPE_PUBLIC = 0,       /**< Public device address */
    BLE_ADDR_TYPE_RANDOM,           /**< Random static device address */
    BLE_ADDR_TYPE_PRIVATE_RESOLVABLE, /**< Private resolvable address */
    BLE_ADDR_TYPE_PRIVATE_NON_RESOLVABLE /**< Private non-resolvable address */
} ble_addr_type_t;

/**
 * @brief BLE address structure
 */
typedef struct {
    uint8_t addr[6];                /**< 6-byte MAC address */
    ble_addr_type_t type;           /**< Address type */
} ble_addr_t;

/**
 * @brief BLE device role
 */
typedef enum {
    BLE_ROLE_PERIPHERAL = 0,        /**< Peripheral role (connects to central) */
    BLE_ROLE_CENTRAL,               /**< Central role (connects to peripherals) */
    BLE_ROLE_BROADCASTER,           /**< Broadcaster role (advertises only) */
    BLE_ROLE_OBSERVER               /**< Observer role (scans only) */
} ble_role_t;

/**
 * @brief BLE PHY (Physical layer)
 */
typedef enum {
    BLE_PHY_1M = 0,                 /**< 1 Mbps PHY */
    BLE_PHY_2M,                     /**< 2 Mbps PHY */
    BLE_PHY_CODED_S2,               /**< Coded PHY with S=2 coding */
    BLE_PHY_CODED_S8                /**< Coded PHY with S=8 coding */
} ble_phy_t;

/**
 * @brief BLE connection parameters
 */
typedef struct {
    uint16_t min_interval;          /**< Minimum connection interval (1.25ms units) */
    uint16_t max_interval;          /**< Maximum connection interval (1.25ms units) */
    uint16_t slave_latency;         /**< Slave latency (connection events to skip) */
    uint16_t supervision_timeout;   /**< Supervision timeout (10ms units) */
} ble_conn_params_t;

/**
 * @brief BLE advertising parameters
 */
typedef struct {
    uint16_t min_interval;          /**< Minimum advertising interval (0.625ms units) */
    uint16_t max_interval;          /**< Maximum advertising interval (0.625ms units) */
    uint8_t adv_type;               /**< Advertising type */
    uint8_t own_addr_type;          /**< Own address type */
    uint8_t peer_addr_type;         /**< Peer address type (for directed advertising) */
    ble_addr_t peer_addr;           /**< Peer address (for directed advertising) */
    uint8_t channel_map;            /**< Advertising channel map (bit 37, 38, 39) */
    uint8_t filter_policy;          /**< Advertising filter policy */
} ble_adv_params_t;

/**
 * @brief BLE scan parameters
 */
typedef struct {
    uint16_t interval;              /**< Scan interval (0.625ms units) */
    uint16_t window;                /**< Scan window (0.625ms units) */
    uint8_t scan_type;              /**< Scan type (0=passive, 1=active) */
    uint8_t own_addr_type;          /**< Own address type */
    uint8_t filter_policy;          /**< Scan filter policy */
} ble_scan_params_t;

/**
 * @brief BLE security parameters
 */
typedef struct {
    uint8_t level;                  /**< Security level */
    uint8_t key_size;               /**< Encryption key size (7-16 bytes) */
    uint8_t io_caps;                /**< IO capabilities */
    uint8_t oob_data_flag;          /**< Out-of-band data available */
    uint32_t mitm;                  /**< Man-in-the-middle protection */
    uint32_t bonding;               /**< Bonding flags */
    uint32_t lesc;                  /**< LE Secure Connections */
} ble_security_params_t;

/**
 * @brief BLE event types
 */
typedef enum {
    BLE_EVT_CONNECTED = 0,          /**< Connection established */
    BLE_EVT_DISCONNECTED,           /**< Connection terminated */
    BLE_EVT_ADV_REPORT,             /**< Advertising report received */
    BLE_EVT_SCAN_TIMEOUT,           /**< Scan timeout */
    BLE_EVT_DATA_RECEIVED,          /**< Data received */
    BLE_EVT_DATA_SENT,              /**< Data sent */
    BLE_EVT_MTU_UPDATED,            /**< MTU updated */
    BLE_EVT_PHY_UPDATED,            /**< PHY updated */
    BLE_EVT_CONN_PARAM_UPDATED,     /**< Connection parameters updated */
    BLE_EVT_SECURITY_CHANGED,       /**< Security level changed */
    BLE_EVT_PAIRING_COMPLETE,       /**< Pairing complete */
    BLE_EVT_BONDING_COMPLETE,       /**< Bonding complete */
    BLE_EVT_ERROR                   /**< Error occurred */
} ble_event_type_t;

/**
 * @brief BLE event structure
 */
typedef struct {
    ble_event_type_t type;          /**< Event type */
    union {
        struct {
            uint16_t conn_handle;           /**< Connection handle */
            ble_addr_t peer_addr;           /**< Peer address */
            ble_phy_t phy;                  /**< Connection PHY */
            uint16_t interval;              /**< Connection interval */
            uint16_t latency;               /**< Connection latency */
            uint16_t timeout;               /**< Supervision timeout */
        } connected;                        /**< Connection established event */
        
        struct {
            uint16_t conn_handle;           /**< Connection handle */
            uint8_t reason;                 /**< Disconnect reason */
        } disconnected;                     /**< Connection terminated event */
        
        struct {
            ble_addr_t addr;                /**< Advertiser address */
            int8_t rssi;                    /**< RSSI value */
            uint8_t data_len;               /**< Advertising data length */
            const uint8_t *data;            /**< Advertising data */
            uint8_t scan_response_len;      /**< Scan response data length */
            const uint8_t *scan_response;   /**< Scan response data */
        } adv_report;                       /**< Advertising report event */
        
        struct {
            uint16_t conn_handle;           /**< Connection handle */
            uint16_t len;                   /**< Data length */
            const uint8_t *data;            /**< Data buffer */
        } data_received;                    /**< Data received event */
        
        struct {
            uint16_t conn_handle;           /**< Connection handle */
            uint16_t mtu;                   /**< New MTU size */
        } mtu_updated;                      /**< MTU updated event */
        
        struct {
            uint16_t conn_handle;           /**< Connection handle */
            ble_phy_t tx_phy;               /**< TX PHY */
            ble_phy_t rx_phy;               /**< RX PHY */
        } phy_updated;                      /**< PHY updated event */
        
        struct {
            uint8_t error_code;             /**< Error code */
            const char *error_msg;          /**< Error message */
        } error;                            /**< Error event */
    } data;                                 /**< Event-specific data */
} ble_event_t;

/**
 * @brief BLE callback function type
 */
typedef void (*ble_callback_t)(const ble_event_t *event, void *context);

/**
 * @brief BLE configuration
 */
typedef struct {
    ble_role_t role;                /**< Device role */
    ble_addr_t addr;                /**< Device address */
    const char *device_name;        /**< Device name */
    uint16_t mtu;                   /**< Maximum transmission unit */
    ble_phy_t preferred_phy;        /**< Preferred PHY */
    uint8_t tx_power;               /**< Transmit power (dBm) */
    uint32_t event_queue_size;      /**< Event queue size */
} ble_config_t;

/**
 * @brief BLE statistics
 */
typedef struct {
    uint32_t adv_events;            /**< Advertising events */
    uint32_t scan_events;           /**< Scan events */
    uint32_t connections;           /**< Connection attempts */
    uint32_t disconnections;         /**< Disconnections */
    uint32_t tx_bytes;              /**< Bytes transmitted */
    uint32_t rx_bytes;              /**< Bytes received */
    uint32_t tx_packets;            /**< Packets transmitted */
    uint32_t rx_packets;            /**< Packets received */
    uint32_t crc_errors;            /**< CRC errors */
    uint32_t timeouts;              /**< Timeout events */
    uint32_t security_events;       /**< Security events */
} ble_statistics_t;

/**
 * @brief BLE error codes
 */
typedef enum {
    BLE_OK = 0,                     /**< Operation successful */
    BLE_ERROR_NOT_INITIALIZED = -1, /**< BLE not initialized */
    BLE_ERROR_BUSY = -2,            /**< BLE is busy */
    BLE_ERROR_TIMEOUT = -3,         /**< Operation timeout */
    BLE_ERROR_INVALID_PARAM = -4,   /**< Invalid parameter */
    BLE_ERROR_NO_MEMORY = -5,       /**< Memory allocation failed */
    BLE_ERROR_HARDWARE = -6,        /**< Hardware error */
    BLE_ERROR_CONNECTION = -7,      /**< Connection error */
    BLE_ERROR_SECURITY = -8,        /**< Security error */
    BLE_ERROR_NOT_SUPPORTED = -9,   /**< Feature not supported */
    BLE_ERROR_INVALID_STATE = -10   /**< Invalid state */
} ble_error_t;

/**
 * @brief Initialize BLE driver
 * 
 * @param config BLE configuration (can be NULL for defaults)
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_init(const ble_config_t *config);

/**
 * @brief Deinitialize BLE driver
 * 
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_deinit(void);

/**
 * @brief Register BLE event callback
 * 
 * @param callback Callback function
 * @param context Callback context
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_register_callback(ble_callback_t callback, void *context);

/**
 * @brief Unregister BLE event callback
 * 
 * @param callback Callback function to unregister
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_unregister_callback(ble_callback_t callback);

/**
 * @brief Start advertising
 * 
 * @param adv_data Advertising data
 * @param adv_len Advertising data length
 * @param scan_rsp Scan response data
 * @param scan_rsp_len Scan response data length
 * @param params Advertising parameters (can be NULL for defaults)
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_start_advertising(const uint8_t *adv_data, uint8_t adv_len,
                                  const uint8_t *scan_rsp, uint8_t scan_rsp_len,
                                  const ble_adv_params_t *params);

/**
 * @brief Stop advertising
 * 
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_stop_advertising(void);

/**
 * @brief Start scanning
 * 
 * @param params Scan parameters (can be NULL for defaults)
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_start_scanning(const ble_scan_params_t *params);

/**
 * @brief Stop scanning
 * 
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_stop_scanning(void);

/**
 * @brief Connect to device
 * 
 * @param addr Device address
 * @param params Connection parameters (can be NULL for defaults)
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_connect(const ble_addr_t *addr, const ble_conn_params_t *params);

/**
 * @brief Disconnect from device
 * 
 * @param conn_handle Connection handle
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_disconnect(uint16_t conn_handle);

/**
 * @brief Send data
 * 
 * @param conn_handle Connection handle
 * @param data Data to send
 * @param len Data length
 * @return Number of bytes sent, or negative error code
 */
int ble_send_data(uint16_t conn_handle, const uint8_t *data, size_t len);

/**
 * @brief Receive data
 * 
 * @param conn_handle Connection handle
 * @param buffer Buffer to store received data
 * @param max_len Maximum bytes to receive
 * @param timeout_ms Timeout in milliseconds
 * @return Number of bytes received, or negative error code
 */
int ble_receive_data(uint16_t conn_handle, uint8_t *buffer, size_t max_len,
                     uint32_t timeout_ms);

/**
 * @brief Get connection information
 * 
 * @param conn_handle Connection handle
 * @param addr Pointer to store peer address
 * @param rssi Pointer to store RSSI value
 * @param interval Pointer to store connection interval
 * @param latency Pointer to store latency
 * @param timeout Pointer to store supervision timeout
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_get_connection_info(uint16_t conn_handle, ble_addr_t *addr,
                                    int8_t *rssi, uint16_t *interval,
                                    uint16_t *latency, uint16_t *timeout);

/**
 * @brief Update connection parameters
 * 
 * @param conn_handle Connection handle
 * @param params New connection parameters
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_update_connection_params(uint16_t conn_handle,
                                         const ble_conn_params_t *params);

/**
 * @brief Update PHY
 * 
 * @param conn_handle Connection handle
 * @param tx_phy TX PHY
 * @param rx_phy RX PHY
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_update_phy(uint16_t conn_handle, ble_phy_t tx_phy,
                           ble_phy_t rx_phy);

/**
 * @brief Get MTU size
 * 
 * @param conn_handle Connection handle
 * @return MTU size, or negative error code
 */
int ble_get_mtu(uint16_t conn_handle);

/**
 * @brief Request MTU update
 * 
 * @param conn_handle Connection handle
 * @param mtu Desired MTU size
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_request_mtu_update(uint16_t conn_handle, uint16_t mtu);

/**
 * @brief Set transmit power
 * 
 * @param power Transmit power in dBm
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_set_tx_power(int8_t power);

/**
 * @brief Get RSSI
 * 
 * @param conn_handle Connection handle
 * @return RSSI value in dBm, or negative error code
 */
int8_t ble_get_rssi(uint16_t conn_handle);

/**
 * @brief Start pairing
 * 
 * @param conn_handle Connection handle
 * @param params Security parameters (can be NULL for defaults)
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_start_pairing(uint16_t conn_handle,
                              const ble_security_params_t *params);

/**
 * @brief Cancel pairing
 * 
 * @param conn_handle Connection handle
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_cancel_pairing(uint16_t conn_handle);

/**
 * @brief Remove bond
 * 
 * @param addr Bonded device address
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_remove_bond(const ble_addr_t *addr);

/**
 * @brief Clear all bonds
 * 
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_clear_all_bonds(void);

/**
 * @brief Get bonded devices
 * 
 * @param addrs Array to store bonded addresses
 * @param max_count Maximum number of addresses to retrieve
 * @param count Pointer to store actual count
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_get_bonded_devices(ble_addr_t *addrs, uint8_t max_count,
                                   uint8_t *count);

/**
 * @brief Set device name
 * 
 * @param name Device name (null-terminated string)
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_set_device_name(const char *name);

/**
 * @brief Get device name
 * 
 * @param buffer Buffer to store device name
 * @param max_len Maximum buffer length
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_get_device_name(char *buffer, size_t max_len);

/**
 * @brief Set appearance
 * 
 * @param appearance Appearance value
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_set_appearance(uint16_t appearance);

/**
 * @brief Get appearance
 * 
 * @return Appearance value
 */
uint16_t ble_get_appearance(void);

/**
 * @brief Get BLE statistics
 * 
 * @param stats Pointer to store statistics
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_get_statistics(ble_statistics_t *stats);

/**
 * @brief Reset BLE statistics
 * 
 * @return BLE_OK on success, error code on failure
 */
ble_error_t ble_reset_statistics(void);

/**
 * @brief Get BLE capabilities
 * 
 * @return Bitmask of BLE capabilities
 */
uint32_t ble_get_capabilities(void);

/**
 * @brief BLE capability flags
 */
#define BLE_CAP_ADVERTISING          (1 << 0)    /**< Supports advertising */
#define BLE_CAP_SCANNING             (1 << 1)    /**< Supports scanning */
#define BLE_CAP_CENTRAL              (1 << 2)    /**< Supports central role */
#define BLE_CAP_PERIPHERAL           (1 << 3)    /**< Supports peripheral role */
#define BLE_CAP_2M_PHY               (1 << 4)    /**< Supports 2M PHY */
#define BLE_CAP_CODED_PHY            (1 << 5)    /**< Supports coded PHY */
#define BLE_CAP_EXTENDED_ADVERTISING (1 << 6)    /**< Supports extended advertising */
#define BLE_CAP_PERIODIC_ADVERTISING (1 << 7)    /**< Supports periodic advertising */
#define BLE_CAP_SECURITY             (1 << 8)    /**< Supports security */
#define BLE_CAP_BONDING              (1 << 9)    /**< Supports bonding */
#define BLE_CAP_DATA_LENGTH_EXT      (1 << 10)   /**< Supports data length extension */
#define BLE_CAP_PHY_UPDATE           (1 << 11)   /**< Supports PHY update */
#define BLE_CAP_MTU_NEGOTIATION      (1 << 12)   /**< Supports MTU negotiation */

/** @} */ // end of drv_ble group

#ifdef __cplusplus
}
#endif

#endif /* DRV_BLE_H */