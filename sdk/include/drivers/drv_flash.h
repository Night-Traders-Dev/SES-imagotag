/**
 * @file drv_flash.h
 * @brief Flash Memory Driver
 * 
 * This module provides a hardware-independent interface for flash memory operations
 * on the SES-imagotag E300 device.
 */

#ifndef DRV_FLASH_H
#define DRV_FLASH_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup drv_flash Flash Driver
 * @{
 */

/**
 * @brief Flash memory type
 */
typedef enum {
    FLASH_TYPE_INTERNAL = 0,    /**< Internal flash memory */
    FLASH_TYPE_EXTERNAL,        /**< External flash memory */
    FLASH_TYPE_EEPROM           /**< EEPROM memory */
} flash_type_t;

/**
 * @brief Flash protection level
 */
typedef enum {
    FLASH_PROT_NONE = 0,        /**< No protection */
    FLASH_PROT_READ,            /**< Read protection */
    FLASH_PROT_WRITE,           /**< Write protection */
    FLASH_PROT_READ_WRITE,      /**< Read and write protection */
    FLASH_PROT_FULL             /**< Full protection */
} flash_protection_t;

/**
 * @brief Flash operation mode
 */
typedef enum {
    FLASH_MODE_STANDARD = 0,    /**< Standard operation mode */
    FLASH_MODE_FAST,            /**< Fast operation mode */
    FLASH_MODE_LOW_POWER        /**< Low power operation mode */
} flash_mode_t;

/**
 * @brief Flash region structure
 */
typedef struct {
    uint32_t start_address;     /**< Region start address */
    uint32_t size;              /**< Region size in bytes */
    uint32_t sector_size;       /**< Sector size in bytes */
    uint32_t page_size;         /**< Page size in bytes */
    flash_type_t type;          /**< Flash type */
} flash_region_t;

/**
 * @brief Flash configuration
 */
typedef struct {
    flash_mode_t mode;          /**< Operation mode */
    uint32_t clock_frequency_hz; /**< Clock frequency for flash operations */
    bool enable_prefetch;       /**< Enable prefetch buffer */
    bool enable_cache;          /**< Enable instruction cache */
    bool enable_data_cache;     /**< Enable data cache */
    uint32_t latency;           /**< Flash latency (wait states) */
} flash_config_t;

/**
 * @brief Flash statistics
 */
typedef struct {
    uint32_t read_operations;   /**< Number of read operations */
    uint32_t write_operations;  /**< Number of write operations */
    uint32_t erase_operations;  /**< Number of erase operations */
    uint32_t total_read_bytes;  /**< Total bytes read */
    uint32_t total_written_bytes; /**< Total bytes written */
    uint32_t total_erased_bytes; /**< Total bytes erased */
    uint32_t error_count;       /**< Number of errors */
    uint32_t wear_level;        /**< Wear level indicator (0-100%) */
} flash_statistics_t;

/**
 * @brief Flash error codes
 */
typedef enum {
    FLASH_OK = 0,                       /**< Operation successful */
    FLASH_ERROR_NOT_INITIALIZED = -1,   /**< Flash not initialized */
    FLASH_ERROR_INVALID_ADDRESS = -2,   /**< Invalid address */
    FLASH_ERROR_INVALID_SIZE = -3,      /**< Invalid size */
    FLASH_ERROR_WRITE_PROTECTED = -4,   /**< Write protected */
    FLASH_ERROR_READ_PROTECTED = -5,    /**< Read protected */
    FLASH_ERROR_VERIFY_FAILED = -6,     /**< Verification failed */
    FLASH_ERROR_ERASE_FAILED = -7,      /**< Erase failed */
    FLASH_ERROR_WRITE_FAILED = -8,      /**< Write failed */
    FLASH_ERROR_TIMEOUT = -9,           /**< Operation timeout */
    FLASH_ERROR_BUSY = -10,             /**< Flash is busy */
    FLASH_ERROR_HARDWARE = -11,         /**< Hardware error */
    FLASH_ERROR_NO_MEMORY = -12,        /**< Memory allocation failed */
    FLASH_ERROR_INVALID_PARAM = -13     /**< Invalid parameter */
} flash_error_t;

/**
 * @brief Initialize flash driver
 * 
 * @param config Flash configuration (can be NULL for defaults)
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_init(const flash_config_t *config);

/**
 * @brief Deinitialize flash driver
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_deinit(void);

/**
 * @brief Get flash regions
 * 
 * @param regions Array to store region information
 * @param max_regions Maximum number of regions to retrieve
 * @param count Pointer to store actual region count
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_get_regions(flash_region_t *regions, uint8_t max_regions,
                                uint8_t *count);

/**
 * @brief Read data from flash
 * 
 * @param address Starting address
 * @param data Buffer to store read data
 * @param size Number of bytes to read
 * @return Number of bytes read, or negative error code
 */
int flash_read(uint32_t address, void *data, size_t size);

/**
 * @brief Write data to flash
 * 
 * @param address Starting address
 * @param data Data to write
 * @param size Number of bytes to write
 * @return Number of bytes written, or negative error code
 */
int flash_write(uint32_t address, const void *data, size_t size);

/**
 * @brief Erase flash sector
 * 
 * @param sector_address Address within sector to erase
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_erase_sector(uint32_t sector_address);

/**
 * @brief Erase flash page
 * 
 * @param page_address Address within page to erase
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_erase_page(uint32_t page_address);

/**
 * @brief Erase entire flash chip
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_erase_chip(void);

/**
 * @brief Mass erase (unlock and erase all)
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_mass_erase(void);

/**
 * @brief Verify flash contents
 * 
 * @param address Starting address
 * @param data Expected data
 * @param size Number of bytes to verify
 * @return true if verification passed, false otherwise
 */
bool flash_verify(uint32_t address, const void *data, size_t size);

/**
 * @brief Calculate checksum of flash region
 * 
 * @param address Starting address
 * @param size Number of bytes to checksum
 * @param checksum Pointer to store checksum
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_calculate_checksum(uint32_t address, size_t size,
                                       uint32_t *checksum);

/**
 * @brief Set flash protection
 * 
 * @param level Protection level
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_set_protection(flash_protection_t level);

/**
 * @brief Get flash protection status
 * 
 * @param level Pointer to store protection level
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_get_protection(flash_protection_t *level);

/**
 * @brief Unlock flash for writing
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_unlock(void);

/**
 * @brief Lock flash (prevent writing)
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_lock(void);

/**
 * @brief Check if flash is locked
 * 
 * @return true if locked, false otherwise
 */
bool flash_is_locked(void);

/**
 * @brief Program flash word (32-bit)
 * 
 * @param address Address to program
 * @param data 32-bit data to program
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_program_word(uint32_t address, uint32_t data);

/**
 * @brief Program flash half-word (16-bit)
 * 
 * @param address Address to program
 * @param data 16-bit data to program
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_program_half_word(uint32_t address, uint16_t data);

/**
 * @brief Program flash byte (8-bit)
 * 
 * @param address Address to program
 * @param data 8-bit data to program
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_program_byte(uint32_t address, uint8_t data);

/**
 * @brief Check if flash is ready
 * 
 * @return true if ready, false if busy
 */
bool flash_is_ready(void);

/**
 * @brief Wait for flash to become ready
 * 
 * @param timeout_ms Timeout in milliseconds
 * @return FLASH_OK on success, FLASH_ERROR_TIMEOUT on timeout
 */
flash_error_t flash_wait_ready(uint32_t timeout_ms);

/**
 * @brief Get flash information
 * 
 * @param manufacturer_id Pointer to store manufacturer ID
 * @param device_id Pointer to store device ID
 * @param capacity Pointer to store capacity in bytes
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_get_info(uint16_t *manufacturer_id, uint16_t *device_id,
                             uint32_t *capacity);

/**
 * @brief Get flash status register
 * 
 * @param status Pointer to store status register value
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_get_status(uint32_t *status);

/**
 * @brief Clear flash status flags
 * 
 * @param flags Flags to clear
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_clear_status(uint32_t flags);

/**
 * @brief Suspend flash operation
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_suspend(void);

/**
 * @brief Resume flash operation
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_resume(void);

/**
 * @brief Deep power down flash
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_power_down(void);

/**
 * @brief Wake up flash from power down
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_power_up(void);

/**
 * @brief Enable write buffer
 * 
 * @param enable true to enable, false to disable
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_enable_write_buffer(bool enable);

/**
 * @brief Enable read buffer
 * 
 * @param enable true to enable, false to disable
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_enable_read_buffer(bool enable);

/**
 * @brief Set flash timing parameters
 * 
 * @param address_cycle_time_ns Address cycle time in nanoseconds
 * @param data_cycle_time_ns Data cycle time in nanoseconds
 * @param hold_time_ns Hold time in nanoseconds
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_set_timing(uint32_t address_cycle_time_ns,
                               uint32_t data_cycle_time_ns,
                               uint32_t hold_time_ns);

/**
 * @brief Get flash timing parameters
 * 
 * @param address_cycle_time_ns Pointer to store address cycle time
 * @param data_cycle_time_ns Pointer to store data cycle time
 * @param hold_time_ns Pointer to store hold time
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_get_timing(uint32_t *address_cycle_time_ns,
                               uint32_t *data_cycle_time_ns,
                               uint32_t *hold_time_ns);

/**
 * @brief Get flash statistics
 * 
 * @param stats Pointer to store statistics
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_get_statistics(flash_statistics_t *stats);

/**
 * @brief Reset flash statistics
 * 
 * @return FLASH_OK on success, error code on failure
 */
flash_error_t flash_reset_statistics(void);

/**
 * @brief Get flash capabilities
 * 
 * @return Bitmask of flash capabilities
 */
uint32_t flash_get_capabilities(void);

/**
 * @brief Flash capability flags
 */
#define FLASH_CAP_READ           (1 << 0)    /**< Can read */
#define FLASH_CAP_WRITE          (1 << 1)    /**< Can write */
#define FLASH_CAP_ERASE          (1 << 2)    /**< Can erase */
#define FLASH_CAP_PROTECTION     (1 << 3)    /**< Supports protection */
#define FLASH_CAP_SUSPEND        (1 << 4)    /**< Supports suspend/resume */
#define FLASH_CAP_POWER_DOWN     (1 << 5)    /**< Supports power down */
#define FLASH_CAP_BUFFER         (1 << 6)    /**< Has write buffer */
#define FLASH_CAP_CACHE          (1 << 7)    /**< Has cache */
#define FLASH_CAP_ECC            (1 << 8)    /**< Has error correction */
#define FLASH_CAP_WEAR_LEVELING  (1 << 9)    /**< Supports wear leveling */
#define FLASH_CAP_BAD_BLOCK_MGMT (1 << 10)   /**< Has bad block management */

/** @} */ // end of drv_flash group

#ifdef __cplusplus
}
#endif

#endif /* DRV_FLASH_H */