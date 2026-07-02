/**
 * @file drv_display.h
 * @brief E-Ink Display Driver
 * 
 * This module provides a hardware-independent interface for controlling
 * the 248×128 monochrome E-Ink display on the SES-imagotag E300 device.
 */

#ifndef DRV_DISPLAY_H
#define DRV_DISPLAY_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup drv_display Display Driver
 * @{
 */

/**
 * @brief Display color definitions
 */
typedef enum {
    DISPLAY_COLOR_WHITE = 0,    /**< White pixel (background) */
    DISPLAY_COLOR_BLACK = 1,    /**< Black pixel (foreground) */
    DISPLAY_COLOR_INVERSE = 2   /**< Inverse of current color */
} display_color_t;

/**
 * @brief Display rotation
 */
typedef enum {
    DISPLAY_ROTATION_0 = 0,     /**< No rotation */
    DISPLAY_ROTATION_90,        /**< 90 degrees clockwise */
    DISPLAY_ROTATION_180,       /**< 180 degrees */
    DISPLAY_ROTATION_270        /**< 270 degrees clockwise */
} display_rotation_t;

/**
 * @brief Display refresh mode
 */
typedef enum {
    DISPLAY_REFRESH_FULL = 0,   /**< Full refresh (slower, better quality) */
    DISPLAY_REFRESH_PARTIAL,    /**< Partial refresh (faster, may cause ghosting) */
    DISPLAY_REFRESH_FAST        /**< Fast refresh (fastest, lower quality) */
} display_refresh_mode_t;

/**
 * @brief Display power state
 */
typedef enum {
    DISPLAY_POWER_OFF = 0,      /**< Display powered off */
    DISPLAY_POWER_SLEEP,        /**< Display in sleep mode */
    DISPLAY_POWER_ACTIVE        /**< Display active */
} display_power_state_t;

/**
 * @brief Display error codes
 */
typedef enum {
    DISPLAY_OK = 0,                     /**< Operation successful */
    DISPLAY_ERROR_NOT_INITIALIZED = -1, /**< Display not initialized */
    DISPLAY_ERROR_BUSY = -2,            /**< Display is busy */
    DISPLAY_ERROR_TIMEOUT = -3,         /**< Operation timeout */
    DISPLAY_ERROR_INVALID_PARAM = -4,   /**< Invalid parameter */
    DISPLAY_ERROR_HARDWARE = -5,        /**< Hardware error */
    DISPLAY_ERROR_COMMUNICATION = -6,   /**< Communication error */
    DISPLAY_ERROR_MEMORY = -7,          /**< Memory allocation error */
    DISPLAY_ERROR_TEMPERATURE = -8      /**< Temperature out of range */
} display_error_t;

/**
 * @brief Font structure
 */
typedef struct {
    const uint8_t *data;        /**< Font bitmap data */
    uint8_t width;              /**< Character width in pixels */
    uint8_t height;             /**< Character height in pixels */
    uint8_t first_char;         /**< First character in font */
    uint8_t last_char;          /**< Last character in font */
    const uint8_t *widths;      /**< Character widths (variable width fonts) */
} display_font_t;

/**
 * @brief Display configuration
 */
typedef struct {
    uint16_t width;                     /**< Display width in pixels */
    uint16_t height;                    /**< Display height in pixels */
    display_rotation_t rotation;        /**< Display rotation */
    display_refresh_mode_t refresh_mode; /**< Default refresh mode */
    uint32_t spi_speed_hz;              /**< SPI speed in Hz */
    uint8_t spi_mode;                   /**< SPI mode (0-3) */
    bool use_hardware_reset;            /**< Use hardware reset pin */
    bool use_busy_pin;                  /**< Use busy status pin */
    uint32_t default_timeout_ms;        /**< Default operation timeout */
} display_config_t;

/**
 * @brief Rectangle structure
 */
typedef struct {
    uint16_t x;         /**< X coordinate of top-left corner */
    uint16_t y;         /**< Y coordinate of top-left corner */
    uint16_t width;     /**< Rectangle width */
    uint16_t height;    /**< Rectangle height */
} display_rect_t;

/**
 * @brief Display statistics
 */
typedef struct {
    uint32_t update_count;              /**< Total number of updates */
    uint32_t partial_update_count;      /**< Number of partial updates */
    uint32_t full_update_count;         /**< Number of full updates */
    uint32_t total_update_time_ms;      /**< Total time spent updating */
    uint32_t max_update_time_ms;        /**< Maximum update time */
    uint32_t min_update_time_ms;        /**< Minimum update time */
    uint32_t error_count;               /**< Number of errors */
    display_power_state_t power_state;  /**< Current power state */
} display_statistics_t;

/**
 * @brief Initialize display driver
 * 
 * Must be called before using any display functions.
 * 
 * @param config Display configuration (can be NULL for defaults)
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_init(const display_config_t *config);

/**
 * @brief Deinitialize display driver
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_deinit(void);

/**
 * @brief Clear entire display
 * 
 * @param color Color to clear to (WHITE or BLACK)
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_clear(display_color_t color);

/**
 * @brief Update display (refresh screen)
 * 
 * @param mode Refresh mode to use
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_update(display_refresh_mode_t mode);

/**
 * @brief Update partial region of display
 * 
 * @param rect Region to update
 * @param mode Refresh mode to use
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_update_partial(const display_rect_t *rect, 
                                       display_refresh_mode_t mode);

/**
 * @brief Set pixel at specified coordinates
 * 
 * @param x X coordinate (0 to width-1)
 * @param y Y coordinate (0 to height-1)
 * @param color Pixel color
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_set_pixel(uint16_t x, uint16_t y, display_color_t color);

/**
 * @brief Get pixel at specified coordinates
 * 
 * @param x X coordinate
 * @param y Y coordinate
 * @param color Pointer to store pixel color
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_get_pixel(uint16_t x, uint16_t y, display_color_t *color);

/**
 * @brief Draw a line
 * 
 * @param x1 Start X coordinate
 * @param y1 Start Y coordinate
 * @param x2 End X coordinate
 * @param y2 End Y coordinate
 * @param color Line color
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_line(uint16_t x1, uint16_t y1,
                                  uint16_t x2, uint16_t y2,
                                  display_color_t color);

/**
 * @brief Draw a rectangle
 * 
 * @param x X coordinate of top-left corner
 * @param y Y coordinate of top-left corner
 * @param width Rectangle width
 * @param height Rectangle height
 * @param color Rectangle color
 * @param fill true to fill rectangle, false for outline only
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_rect(uint16_t x, uint16_t y,
                                  uint16_t width, uint16_t height,
                                  display_color_t color, bool fill);

/**
 * @brief Draw a circle
 * 
 * @param x X coordinate of center
 * @param y Y coordinate of center
 * @param radius Circle radius
 * @param color Circle color
 * @param fill true to fill circle, false for outline only
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_circle(uint16_t x, uint16_t y,
                                    uint16_t radius,
                                    display_color_t color, bool fill);

/**
 * @brief Draw text string
 * 
 * @param x X coordinate of text baseline
 * @param y Y coordinate of text baseline
 * @param text Null-terminated text string
 * @param font Pointer to font structure
 * @param color Text color
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_string(uint16_t x, uint16_t y,
                                    const char *text,
                                    const display_font_t *font,
                                    display_color_t color);

/**
 * @brief Draw character
 * 
 * @param x X coordinate of character
 * @param y Y coordinate of character
 * @param ch Character to draw
 * @param font Pointer to font structure
 * @param color Character color
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_char(uint16_t x, uint16_t y,
                                  char ch,
                                  const display_font_t *font,
                                  display_color_t color);

/**
 * @brief Draw bitmap image
 * 
 * @param x X coordinate of top-left corner
 * @param y Y coordinate of top-left corner
 * @param width Image width
 * @param height Image height
 * @param bitmap Bitmap data (1 bit per pixel, packed horizontally)
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_bitmap(uint16_t x, uint16_t y,
                                    uint16_t width, uint16_t height,
                                    const uint8_t *bitmap);

/**
 * @brief Draw bitmap with transparency
 * 
 * @param x X coordinate of top-left corner
 * @param y Y coordinate of top-left corner
 * @param width Image width
 * @param height Image height
 * @param bitmap Bitmap data (1 bit per pixel)
 * @param mask Transparency mask (1=opaque, 0=transparent)
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_draw_bitmap_masked(uint16_t x, uint16_t y,
                                           uint16_t width, uint16_t height,
                                           const uint8_t *bitmap,
                                           const uint8_t *mask);

/**
 * @brief Invert display region
 * 
 * @param rect Region to invert
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_invert_region(const display_rect_t *rect);

/**
 * @brief Scroll display region
 * 
 * @param rect Region to scroll
 * @param dx Horizontal scroll amount (positive = right)
 * @param dy Vertical scroll amount (positive = down)
 * @param fill_color Color to fill newly exposed area
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_scroll_region(const display_rect_t *rect,
                                      int16_t dx, int16_t dy,
                                      display_color_t fill_color);

/**
 * @brief Copy display region
 * 
 * @param src_rect Source region
 * @param dst_x Destination X coordinate
 * @param dst_y Destination Y coordinate
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_copy_region(const display_rect_t *src_rect,
                                    uint16_t dst_x, uint16_t dst_y);

/**
 * @brief Get display dimensions
 * 
 * @param width Pointer to store width
 * @param height Pointer to store height
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_get_dimensions(uint16_t *width, uint16_t *height);

/**
 * @brief Get display rotation
 * 
 * @return Current display rotation
 */
display_rotation_t display_get_rotation(void);

/**
 * @brief Set display rotation
 * 
 * @param rotation New rotation
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_set_rotation(display_rotation_t rotation);

/**
 * @brief Get display power state
 * 
 * @return Current power state
 */
display_power_state_t display_get_power_state(void);

/**
 * @brief Set display power state
 * 
 * @param state New power state
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_set_power_state(display_power_state_t state);

/**
 * @brief Put display to sleep
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_sleep(void);

/**
 * @brief Wake display from sleep
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_wake(void);

/**
 * @brief Reset display hardware
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_reset(void);

/**
 * @brief Get display temperature
 * 
 * @param temperature_c Pointer to store temperature in Celsius
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_get_temperature(int8_t *temperature_c);

/**
 * @brief Set display temperature compensation
 * 
 * @param temperature_c Current temperature in Celsius
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_set_temperature_compensation(int8_t temperature_c);

/**
 * @brief Check if display is busy
 * 
 * @return true if display is busy, false otherwise
 */
bool display_is_busy(void);

/**
 * @brief Wait for display to become ready
 * 
 * @param timeout_ms Timeout in milliseconds (0 for default)
 * @return DISPLAY_OK on success, DISPLAY_ERROR_TIMEOUT on timeout
 */
display_error_t display_wait_ready(uint32_t timeout_ms);

/**
 * @brief Get display statistics
 * 
 * @param stats Pointer to store statistics
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_get_statistics(display_statistics_t *stats);

/**
 * @brief Reset display statistics
 * 
 * @return DISPLAY_OK on success, error code on failure
 */
display_error_t display_reset_statistics(void);

/**
 * @brief Get display capabilities
 * 
 * @return Bitmask of display capabilities
 */
uint32_t display_get_capabilities(void);

/**
 * @brief Display capability flags
 */
#define DISPLAY_CAP_PARTIAL_REFRESH     (1 << 0)    /**< Supports partial refresh */
#define DISPLAY_CAP_FAST_REFRESH        (1 << 1)    /**< Supports fast refresh */
#define DISPLAY_CAP_TEMP_COMPENSATION   (1 << 2)    /**< Supports temperature compensation */
#define DISPLAY_CAP_SLEEP_MODE          (1 << 3)    /**< Supports sleep mode */
#define DISPLAY_CAP_DEEP_SLEEP          (1 << 4)    /**< Supports deep sleep */
#define DISPLAY_CAP_BUSY_PIN            (1 << 5)    /**< Has busy status pin */
#define DISPLAY_CAP_TEMP_SENSOR         (1 << 6)    /**< Has temperature sensor */
#define DISPLAY_CAP_WAVEFORM_STORAGE    (1 << 7)    /**< Can store multiple waveforms */
#define DISPLAY_CAP_GRAYSCALE           (1 << 8)    /**< Supports grayscale */

/**
 * @brief Built-in fonts
 */
extern const display_font_t font_6x8;      /**< 6x8 pixel font */
extern const display_font_t font_8x12;     /**< 8x12 pixel font */
extern const display_font_t font_8x16;     /**< 8x16 pixel font */
extern const display_font_t font_12x16;    /**< 12x16 pixel font */
extern const display_font_t font_16x24;    /**< 16x24 pixel font */

/** @} */ // end of drv_display group

#ifdef __cplusplus
}
#endif

#endif /* DRV_DISPLAY_H */