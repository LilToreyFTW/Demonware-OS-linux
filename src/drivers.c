/* Demonware-OS Device Driver Controller */
#include "kernel.h"

// Driver storage
static driver_t drivers[DRV_END];
static char drivers_loaded = 0;

// Driver function prototypes
static driver_t* get_timer_driver(void);
static driver_t* get_graphics_driver(void);
static driver_t* get_keyboard_driver(void);
static driver_t* get_console_driver(void);

// Driver initialization vector
static get_driver_func_t drv_init_vect[DRV_END] = {
    get_timer_driver,
    get_graphics_driver,
    get_keyboard_driver,
    get_console_driver
};

// Initialize device driver controller
char driver_controller_init(void) {
    drivers_loaded = 0;
    return SUCCESS;
}

// Load a driver
char driver_load(char drv_id) {
    if (drivers_loaded < DRV_END) {
        int drv_idx = (int)drv_id;
        drivers[drv_idx] = *drv_init_vect[drv_idx]();
        driver_func_t init_func = drivers[drv_idx].drv_init;
        if (init_func != NULL) {
            init_func(NULL);  // Call with NULL parameter as expected
        }
        drivers_loaded++;
        return SUCCESS;
    }
    return FAIL;
}

// Call driver function
char driver_call(char drv_id, char func_id, void* parameters) {
    for (char i = 0; i < drivers_loaded; i++) {
        if ((int)drv_id == drivers[(int)i].drv_id) {
            return drivers[(int)i].functions[(int)func_id](parameters);
        }
    }
    return FAIL;
}

// Get driver by ID
driver_t* driver_get(char drv_id) {
    for (char i = 0; i < drivers_loaded; i++) {
        if ((int)drv_id == drivers[(int)i].drv_id) {
            return &drivers[(int)i];
        }
    }
    return NULL;
}

// Placeholder driver implementations
static driver_t* get_timer_driver(void) {
    static driver_t timer_driver = {
        .drv_id = DRV_TIMER,
        .functions = {0, 0, 0, 0}, // Initialize with NULL function pointers
        .drv_init = NULL
    };
    return &timer_driver;
}

static driver_t* get_graphics_driver(void) {
    static driver_t graphics_driver = {
        .drv_id = DRV_GRAPHICS,
        .functions = {0, 0, 0, 0}, // Initialize with NULL function pointers
        .drv_init = NULL
    };
    return &graphics_driver;
}

static driver_t* get_keyboard_driver(void) {
    static driver_t keyboard_driver = {
        .drv_id = DRV_KEYBOARD,
        .functions = {0, 0, 0, 0}, // Initialize with NULL function pointers
        .drv_init = NULL
    };
    return &keyboard_driver;
}

static driver_t* get_console_driver(void) {
    static driver_t console_driver = {
        .drv_id = DRV_CONSOLE,
        .functions = {0, 0, 0, 0}, // Initialize with NULL function pointers
        .drv_init = NULL
    };
    return &console_driver;
}
