/**
 * @file hal_spi.h
 * @brief SPI Hardware Abstraction Layer
 * 
 * This module provides a hardware-independent interface for SPI communication.
 */

#ifndef HAL_SPI_H
#define HAL_SPI_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup hal_spi SPI HAL
 * @{
 */

/**
 * @brief SPI instance identifiers
 */
typedef enum {
    SPI_INSTANCE_0 = 0,  /**< SPI instance 0 */
    SPI_INSTANCE_1,      /**< SPI instance 1 */
    SPI_INSTANCE_2,      /**< SPI instance 2 */
    SPI_INSTANCE_3,      /**< SPI instance 3 */
    SPI_INSTANCE_MAX
} spi_instance_t;

/**
 * @brief SPI mode configuration
 */
typedef enum {
    SPI_MODE_0 = 0,  /**< CPOL=0, CPHA=0 */
    SPI_MODE_1,      /**< CPOL=0, CPHA=1 */
    SPI_MODE_2,      /**< CPOL=1, CPHA=0 */
    SPI_MODE_3       /**< CPOL=1, CPHA=1 */
} spi_mode_t;

/**
 * @brief SPI data size
 */
typedef enum {
    SPI_DATA_SIZE_4BIT = 4,   /**< 4-bit data size */
    SPI_DATA_SIZE_5BIT = 5,   /**< 5-bit data size */
    SPI_DATA_SIZE_6BIT = 6,   /**< 6-bit data size */
    SPI_DATA_SIZE_7BIT = 7,   /**< 7-bit data size */
    SPI_DATA_SIZE_8BIT = 8,   /**< 8-bit data size (default) */
    SPI_DATA_SIZE_9BIT = 9,   /**< 9-bit data size */
    SPI_DATA_SIZE_10BIT = 10, /**< 10-bit data size */
    SPI_DATA_SIZE_11BIT = 11, /**< 11-bit data size */
    SPI_DATA_SIZE_12BIT = 12, /**< 12-bit data size */
    SPI_DATA_SIZE_13BIT = 13, /**< 13-bit data size */
    SPI_DATA_SIZE_14BIT = 14, /**< 14-bit data size */
    SPI_DATA_SIZE_15BIT = 15, /**< 15-bit data size */
    SPI_DATA_SIZE_16BIT = 16  /**< 16-bit data size */
} spi_data_size_t;

/**
 * @brief SPI direction configuration
 */
typedef enum {
    SPI_DIRECTION_2LINES_FULL_DUPLEX = 0,  /**< Full duplex */
    SPI_DIRECTION_2LINES_RX_ONLY,          /**< Receive only */
    SPI_DIRECTION_1LINE_RX,                /**< Single line receive */
    SPI_DIRECTION_1LINE_TX                 /**< Single line transmit */
} spi_direction_t;

/**
 * @brief SPI baud rate prescaler
 */
typedef enum {
    SPI_BAUD_PRESCALER_2 = 0,      /**< Baud rate = PCLK/2 */
    SPI_BAUD_PRESCALER_4,          /**< Baud rate = PCLK/4 */
    SPI_BAUD_PRESCALER_8,          /**< Baud rate = PCLK/8 */
    SPI_BAUD_PRESCALER_16,         /**< Baud rate = PCLK/16 */
    SPI_BAUD_PRESCALER_32,         /**< Baud rate = PCLK/32 */
    SPI_BAUD_PRESCALER_64,         /**< Baud rate = PCLK/64 */
    SPI_BAUD_PRESCALER_128,        /**< Baud rate = PCLK/128 */
    SPI_BAUD_PRESCALER_256         /**< Baud rate = PCLK/256 */
} spi_baud_prescaler_t;

/**
 * @brief SPI slave select management
 */
typedef enum {
    SPI_SS_DISABLE = 0,    /**< Software slave select management */
    SPI_SS_ENABLE          /**< Hardware slave select management */
} spi_ss_mode_t;

/**
 * @brief SPI first bit configuration
 */
typedef enum {
    SPI_FIRST_BIT_MSB = 0, /**< Most significant bit first */
    SPI_FIRST_BIT_LSB      /**< Least significant bit first */
} spi_first_bit_t;

/**
 * @brief SPI CRC calculation
 */
typedef enum {
    SPI_CRC_DISABLE = 0,   /**< CRC calculation disabled */
    SPI_CRC_ENABLE         /**< CRC calculation enabled */
} spi_crc_t;

/**
 * @brief SPI DMA configuration
 */
typedef enum {
    SPI_DMA_DISABLE = 0,   /**< DMA disabled */
    SPI_DMA_ENABLE_TX,     /**< DMA enabled for transmit */
    SPI_DMA_ENABLE_RX,     /**< DMA enabled for receive */
    SPI_DMA_ENABLE_BOTH    /**< DMA enabled for both transmit and receive */
} spi_dma_t;

/**
 * @brief SPI configuration structure
 */
typedef struct {
    spi_instance_t instance;           /**< SPI instance */
    spi_mode_t mode;                   /**< SPI mode */
    spi_data_size_t data_size;         /**< Data size in bits */
    spi_baud_prescaler_t baud_prescaler; /**< Baud rate prescaler */
    spi_direction_t direction;         /**< Data direction */
    spi_ss_mode_t ss_mode;             /**< Slave select mode */
    spi_first_bit_t first_bit;         /**< First bit order */
    spi_crc_t crc;                     /**< CRC calculation */
    spi_dma_t dma;                     /**< DMA configuration */
    uint32_t timeout_ms;               /**< Default timeout in milliseconds */
} spi_config_t;

/**
 * @brief SPI transfer structure
 */
typedef struct {
    uint8_t *tx_data;          /**< Transmit data buffer (NULL for receive-only) */
    uint8_t *rx_data;          /**< Receive data buffer (NULL for transmit-only) */
    size_t length;             /**< Number of bytes to transfer */
    uint32_t timeout_ms;       /**< Transfer timeout in milliseconds */
    void *user_context;        /**< User context for callback */
} spi_transfer_t;

/**
 * @brief SPI transfer callback function type
 */
typedef void (*spi_transfer_callback_t)(spi_instance_t instance, 
                                        const spi_transfer_t *transfer,
                                        int status, 
                                        void *user_context);

/**
 * @brief SPI status flags
 */
typedef enum {
    SPI_STATUS_TX_EMPTY = (1 << 0),     /**< Transmit buffer empty */
    SPI_STATUS_RX_NOT_EMPTY = (1 << 1), /**< Receive buffer not empty */
    SPI_STATUS_BUSY = (1 << 2),         /**< SPI busy flag */
    SPI_STATUS_OVERRUN = (1 << 3),      /**< Overrun error */
    SPI_STATUS_MODE_FAULT = (1 << 4),   /**< Mode fault error */
    SPI_STATUS_CRC_ERROR = (1 << 5),    /**< CRC error */
    SPI_STATUS_TX_UNDERRUN = (1 << 6),  /**< TX underrun error */
    SPI_STATUS_RX_OVERRUN = (1 << 7)    /**< RX overrun error */
} spi_status_t;

/**
 * @brief Initialize SPI subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_spi_init_system(void);

/**
 * @brief Deinitialize SPI subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_spi_deinit_system(void);

/**
 * @brief Initialize a specific SPI instance
 * 
 * @param config Pointer to SPI configuration structure
 * @return 0 on success, negative error code on failure
 */
int hal_spi_init(const spi_config_t *config);

/**
 * @brief Deinitialize a specific SPI instance
 * 
 * @param instance SPI instance to deinitialize
 * @return 0 on success, negative error code on failure
 */
int hal_spi_deinit(spi_instance_t instance);

/**
 * @brief Configure SPI instance
 * 
 * Can be used to reconfigure an already initialized SPI instance.
 * 
 * @param instance SPI instance to configure
 * @param config New configuration
 * @return 0 on success, negative error code on failure
 */
int hal_spi_configure(spi_instance_t instance, const spi_config_t *config);

/**
 * @brief Get current SPI configuration
 * 
 * @param instance SPI instance
 * @param config Pointer to store configuration
 * @return 0 on success, negative error code on failure
 */
int hal_spi_get_config(spi_instance_t instance, spi_config_t *config);

/**
 * @brief Transmit and receive data (blocking)
 * 
 * @param instance SPI instance
 * @param tx_data Transmit data buffer (can be NULL for receive-only)
 * @param rx_data Receive data buffer (can be NULL for transmit-only)
 * @param length Number of bytes to transfer
 * @param timeout_ms Timeout in milliseconds (0 for default)
 * @return Number of bytes transferred, or negative error code
 */
int hal_spi_transmit_receive(spi_instance_t instance,
                             const uint8_t *tx_data,
                             uint8_t *rx_data,
                             size_t length,
                             uint32_t timeout_ms);

/**
 * @brief Transmit data (blocking)
 * 
 * @param instance SPI instance
 * @param data Data to transmit
 * @param length Number of bytes to transmit
 * @param timeout_ms Timeout in milliseconds (0 for default)
 * @return Number of bytes transmitted, or negative error code
 */
int hal_spi_transmit(spi_instance_t instance,
                     const uint8_t *data,
                     size_t length,
                     uint32_t timeout_ms);

/**
 * @brief Receive data (blocking)
 * 
 * @param instance SPI instance
 * @param data Buffer to store received data
 * @param length Number of bytes to receive
 * @param timeout_ms Timeout in milliseconds (0 for default)
 * @return Number of bytes received, or negative error code
 */
int hal_spi_receive(spi_instance_t instance,
                    uint8_t *data,
                    size_t length,
                    uint32_t timeout_ms);

/**
 * @brief Start asynchronous transfer
 * 
 * @param instance SPI instance
 * @param transfer Pointer to transfer structure
 * @param callback Callback function (can be NULL for polling)
 * @return 0 on success, negative error code on failure
 */
int hal_spi_transfer_async(spi_instance_t instance,
                           const spi_transfer_t *transfer,
                           spi_transfer_callback_t callback);

/**
 * @brief Cancel asynchronous transfer
 * 
 * @param instance SPI instance
 * @return 0 on success, negative error code on failure
 */
int hal_spi_cancel_transfer(spi_instance_t instance);

/**
 * @brief Check if SPI instance is busy
 * 
 * @param instance SPI instance
 * @return true if busy, false otherwise
 */
bool hal_spi_is_busy(spi_instance_t instance);

/**
 * @brief Get SPI status flags
 * 
 * @param instance SPI instance
 * @return Bitmask of status flags
 */
uint32_t hal_spi_get_status(spi_instance_t instance);

/**
 * @brief Clear SPI status flags
 * 
 * @param instance SPI instance
 * @param flags Flags to clear
 * @return 0 on success, negative error code on failure
 */
int hal_spi_clear_status(spi_instance_t instance, uint32_t flags);

/**
 * @brief Set SPI baud rate
 * 
 * @param instance SPI instance
 * @param baud_rate Desired baud rate in Hz
 * @return Actual baud rate set, or negative error code
 */
int hal_spi_set_baud_rate(spi_instance_t instance, uint32_t baud_rate);

/**
 * @brief Get SPI baud rate
 * 
 * @param instance SPI instance
 * @return Current baud rate in Hz, or negative error code
 */
int hal_spi_get_baud_rate(spi_instance_t instance);

/**
 * @brief Enable SPI instance
 * 
 * @param instance SPI instance
 * @return 0 on success, negative error code on failure
 */
int hal_spi_enable(spi_instance_t instance);

/**
 * @brief Disable SPI instance
 * 
 * @param instance SPI instance
 * @return 0 on success, negative error code on failure
 */
int hal_spi_disable(spi_instance_t instance);

/**
 * @brief Select SPI slave (software slave select)
 * 
 * @param instance SPI instance
 * @param slave_index Slave index (0-based)
 * @return 0 on success, negative error code on failure
 */
int hal_spi_select_slave(spi_instance_t instance, uint8_t slave_index);

/**
 * @brief Deselect SPI slave (software slave select)
 * 
 * @param instance SPI instance
 * @param slave_index Slave index (0-based)
 * @return 0 on success, negative error code on failure
 */
int hal_spi_deselect_slave(spi_instance_t instance, uint8_t slave_index);

/**
 * @brief Write to SPI register (for advanced use)
 * 
 * @param instance SPI instance
 * @param reg_address Register address
 * @param value Value to write
 * @return 0 on success, negative error code on failure
 */
int hal_spi_write_register(spi_instance_t instance, 
                           uint32_t reg_address, 
                           uint32_t value);

/**
 * @brief Read from SPI register (for advanced use)
 * 
 * @param instance SPI instance
 * @param reg_address Register address
 * @param value Pointer to store read value
 * @return 0 on success, negative error code on failure
 */
int hal_spi_read_register(spi_instance_t instance,
                          uint32_t reg_address,
                          uint32_t *value);

/**
 * @brief SPI error codes
 */
typedef enum {
    SPI_OK = 0,                     /**< Operation successful */
    SPI_ERROR_INVALID_INSTANCE = -1, /**< Invalid SPI instance */
    SPI_ERROR_INVALID_CONFIG = -2,  /**< Invalid configuration */
    SPI_ERROR_NOT_INITIALIZED = -3, /**< SPI not initialized */
    SPI_ERROR_BUSY = -4,            /**< SPI is busy */
    SPI_ERROR_TIMEOUT = -5,         /**< Operation timeout */
    SPI_ERROR_OVERRUN = -6,         /**< Overrun error */
    SPI_ERROR_MODE_FAULT = -7,      /**< Mode fault error */
    SPI_ERROR_CRC = -8,             /**< CRC error */
    SPI_ERROR_DMA = -9,             /**< DMA error */
    SPI_ERROR_HARDWARE = -10,       /**< Hardware error */
    SPI_ERROR_NO_MEMORY = -11,      /**< Memory allocation failed */
    SPI_ERROR_INVALID_PARAM = -12,  /**< Invalid parameter */
    SPI_ERROR_TRANSFER_CANCELLED = -13 /**< Transfer cancelled */
} spi_error_t;

/** @} */ // end of hal_spi group

#ifdef __cplusplus
}
#endif

#endif /* HAL_SPI_H */