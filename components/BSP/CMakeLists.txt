set(src_dirs
            IIC
            LED
            ui
            XL9555
            MYSPI
            SPILCD
            LVGL_PORT
            USER_WIFI)

set(include_dirs
            IIC
            LED
            ui
            XL9555
            MYSPI
            SPILCD
            LVGL_PORT
            USER_WIFI)

set(requires
            driver
            espressif__esp_lvgl_port
            lvgl__lvgl
            esp_lcd
            esp_wifi
            esp_event
            nvs_flash)

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires})

component_compile_options(-ffast-math -O3 -Wno-error=format=-Wno-format)