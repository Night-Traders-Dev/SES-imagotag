/**
 * @file kernel.h
 * @brief Simple Kernel for SES-imagotag E300
 * 
 * This module provides basic kernel functionality for task management,
 * timing, and system services. Designed for resource-constrained devices.
 */

#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup kernel Kernel
 * @{
 */

/**
 * @brief Task priority levels
 */
typedef enum {
    TASK_PRIORITY_IDLE = 0,      /**< Idle task (lowest priority) */
    TASK_PRIORITY_LOW,           /**< Low priority tasks */
    TASK_PRIORITY_NORMAL,        /**< Normal priority tasks */
    TASK_PRIORITY_HIGH,          /**< High priority tasks */
    TASK_PRIORITY_CRITICAL,      /**< Critical tasks (highest priority) */
    TASK_PRIORITY_MAX
} task_priority_t;

/**
 * @brief Task states
 */
typedef enum {
    TASK_STATE_CREATED = 0,      /**< Task created but not started */
    TASK_STATE_READY,            /**< Task ready to run */
    TASK_STATE_RUNNING,          /**< Task currently running */
    TASK_STATE_BLOCKED,          /**< Task blocked (waiting) */
    TASK_STATE_SUSPENDED,        /**< Task suspended */
    TASK_STATE_TERMINATED        /**< Task terminated */
} task_state_t;

/**
 * @brief Task control block
 */
typedef struct task_control_block {
    /* Task identification */
    uint32_t id;                 /**< Unique task ID */
    const char *name;            /**< Task name for debugging */
    
    /* Task state */
    task_state_t state;          /**< Current task state */
    task_priority_t priority;    /**< Task priority */
    
    /* Execution context */
    void *stack_pointer;         /**< Current stack pointer */
    void *stack_base;            /**< Stack base address */
    uint32_t stack_size;         /**< Stack size in bytes */
    
    /* Timing information */
    uint32_t wakeup_time;        /**< Time when task should wake up */
    uint32_t execution_time;     /**< Total execution time */
    uint32_t last_run_time;      /**< Last time task was scheduled */
    
    /* Task function */
    void (*entry_point)(void *); /**< Task entry point function */
    void *arg;                   /**< Argument passed to task function */
    
    /* Linked list pointers */
    struct task_control_block *next;
    struct task_control_block *prev;
} task_control_block_t;

/**
 * @brief Kernel statistics
 */
typedef struct {
    uint32_t tick_count;         /**< Number of system ticks */
    uint32_t task_switches;      /**< Number of task switches */
    uint32_t interrupts;         /**< Number of interrupts */
    uint32_t idle_time;          /**< Time spent in idle task */
    uint32_t total_tasks;        /**< Total tasks created */
    uint32_t active_tasks;       /**< Currently active tasks */
    uint32_t max_stack_usage;    /**< Maximum stack usage detected */
} kernel_statistics_t;

/**
 * @brief Kernel configuration
 */
typedef struct {
    uint32_t tick_rate_hz;       /**< System tick rate in Hz */
    uint32_t idle_stack_size;    /**< Idle task stack size */
    uint32_t default_stack_size; /**< Default task stack size */
    bool enable_stats;           /**< Enable kernel statistics */
    bool enable_debug;           /**< Enable kernel debugging */
} kernel_config_t;

/**
 * @brief Kernel error codes
 */
typedef enum {
    KERNEL_OK = 0,               /**< Operation successful */
    KERNEL_ERROR_NOT_INITIALIZED = -1, /**< Kernel not initialized */
    KERNEL_ERROR_NO_MEMORY = -2, /**< Memory allocation failed */
    KERNEL_ERROR_INVALID_PARAM = -3, /**< Invalid parameter */
    KERNEL_ERROR_TASK_LIMIT = -4, /**< Too many tasks */
    KERNEL_ERROR_TASK_NOT_FOUND = -5, /**< Task not found */
    KERNEL_ERROR_INVALID_STATE = -6, /**< Invalid task state */
    KERNEL_ERROR_TIMEOUT = -7,   /**< Operation timeout */
    KERNEL_ERROR_BUSY = -8       /**< Kernel busy */
} kernel_error_t;

/**
 * @brief Initialize kernel
 * 
 * @param config Kernel configuration (can be NULL for defaults)
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_init(const kernel_config_t *config);

/**
 * @brief Start kernel scheduler
 * 
 * This function starts the kernel scheduler and never returns.
 * It should be called after all initial tasks are created.
 */
void kernel_start(void);

/**
 * @brief Create a new task
 * 
 * @param name Task name (for debugging)
 * @param entry_point Task function
 * @param arg Argument passed to task function
 * @param priority Task priority
 * @param stack_size Stack size in bytes (0 for default)
 * @return Task ID, or negative error code
 */
int32_t kernel_task_create(const char *name,
                           void (*entry_point)(void *),
                           void *arg,
                           task_priority_t priority,
                           uint32_t stack_size);

/**
 * @brief Delete a task
 * 
 * @param task_id Task ID to delete
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_task_delete(uint32_t task_id);

/**
 * @brief Suspend a task
 * 
 * @param task_id Task ID to suspend
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_task_suspend(uint32_t task_id);

/**
 * @brief Resume a suspended task
 * 
 * @param task_id Task ID to resume
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_task_resume(uint32_t task_id);

/**
 * @brief Get current task ID
 * 
 * @return Current task ID
 */
uint32_t kernel_task_get_current(void);

/**
 * @brief Get task information
 * 
 * @param task_id Task ID
 * @param info Pointer to store task information
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_task_get_info(uint32_t task_id, task_control_block_t *info);

/**
 * @brief Delay current task
 * 
 * @param delay_ms Delay time in milliseconds
 */
void kernel_delay(uint32_t delay_ms);

/**
 * @brief Yield CPU to other tasks
 */
void kernel_yield(void);

/**
 * @brief Enter critical section
 * 
 * Disables interrupts and returns previous interrupt state.
 * 
 * @return Previous interrupt state
 */
uint32_t kernel_enter_critical(void);

/**
 * @brief Exit critical section
 * 
 * Restores interrupt state.
 * 
 * @param state Previous interrupt state from kernel_enter_critical
 */
void kernel_exit_critical(uint32_t state);

/**
 * @brief Get system tick count
 * 
 * @return Current tick count
 */
uint32_t kernel_get_tick_count(void);

/**
 * @brief Get system time in milliseconds
 * 
 * @return System time in milliseconds
 */
uint32_t kernel_get_system_time(void);

/**
 * @brief Get kernel statistics
 * 
 * @param stats Pointer to store statistics
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_get_statistics(kernel_statistics_t *stats);

/**
 * @brief Reset kernel statistics
 * 
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_reset_statistics(void);

/**
 * @brief Check stack usage for current task
 * 
 * @param used_bytes Pointer to store used stack bytes
 * @param total_bytes Pointer to store total stack bytes
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_check_stack_usage(uint32_t *used_bytes, uint32_t *total_bytes);

/**
 * @brief Set task priority
 * 
 * @param task_id Task ID
 * @param priority New priority
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_task_set_priority(uint32_t task_id, task_priority_t priority);

/**
 * @brief Get task priority
 * 
 * @param task_id Task ID
 * @param priority Pointer to store priority
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_task_get_priority(uint32_t task_id, task_priority_t *priority);

/**
 * @brief Create a mutex
 * 
 * @return Mutex ID, or negative error code
 */
int32_t kernel_mutex_create(void);

/**
 * @brief Lock mutex
 * 
 * @param mutex_id Mutex ID
 * @param timeout_ms Timeout in milliseconds (0 for no wait, UINT32_MAX for infinite)
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_mutex_lock(uint32_t mutex_id, uint32_t timeout_ms);

/**
 * @brief Unlock mutex
 * 
 * @param mutex_id Mutex ID
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_mutex_unlock(uint32_t mutex_id);

/**
 * @brief Delete mutex
 * 
 * @param mutex_id Mutex ID
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_mutex_delete(uint32_t mutex_id);

/**
 * @brief Create a semaphore
 * 
 * @param initial_count Initial semaphore count
 * @param max_count Maximum semaphore count
 * @return Semaphore ID, or negative error code
 */
int32_t kernel_semaphore_create(uint32_t initial_count, uint32_t max_count);

/**
 * @brief Take semaphore
 * 
 * @param sem_id Semaphore ID
 * @param timeout_ms Timeout in milliseconds
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_semaphore_take(uint32_t sem_id, uint32_t timeout_ms);

/**
 * @brief Give semaphore
 * 
 * @param sem_id Semaphore ID
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_semaphore_give(uint32_t sem_id);

/**
 * @brief Delete semaphore
 * 
 * @param sem_id Semaphore ID
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_semaphore_delete(uint32_t sem_id);

/**
 * @brief Create a message queue
 * 
 * @param item_size Size of each queue item in bytes
 * @param queue_size Maximum number of items in queue
 * @return Queue ID, or negative error code
 */
int32_t kernel_queue_create(size_t item_size, uint32_t queue_size);

/**
 * @brief Send message to queue
 * 
 * @param queue_id Queue ID
 * @param item Pointer to item to send
 * @param timeout_ms Timeout in milliseconds
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_queue_send(uint32_t queue_id, const void *item, uint32_t timeout_ms);

/**
 * @brief Receive message from queue
 * 
 * @param queue_id Queue ID
 * @param item Pointer to store received item
 * @param timeout_ms Timeout in milliseconds
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_queue_receive(uint32_t queue_id, void *item, uint32_t timeout_ms);

/**
 * @brief Delete message queue
 * 
 * @param queue_id Queue ID
 * @return KERNEL_OK on success, error code on failure
 */
kernel_error_t kernel_queue_delete(uint32_t queue_id);

/**
 * @brief Kernel debugging functions
 */

/**
 * @brief Dump task list to debug output
 */
void kernel_debug_dump_tasks(void);

/**
 * @brief Dump kernel statistics to debug output
 */
void kernel_debug_dump_statistics(void);

/**
 * @brief Set kernel debug output level
 * 
 * @param level Debug level (0=off, 1=errors, 2=warnings, 3=info, 4=debug)
 */
void kernel_debug_set_level(uint32_t level);

/**
 * @brief Default kernel configuration
 */
#define KERNEL_CONFIG_DEFAULT { \
    .tick_rate_hz = 1000,       \
    .idle_stack_size = 256,     \
    .default_stack_size = 512,  \
    .enable_stats = true,       \
    .enable_debug = false       \
}

/** @} */ // end of kernel group

#ifdef __cplusplus
}
#endif

#endif /* KERNEL_H */