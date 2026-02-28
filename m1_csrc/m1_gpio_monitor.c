#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "stm32h5xx_hal.h"
#include "main.h"
#include "m1_tasks.h"
#include "m1_lcd.h"
#include "m1_display.h"
#include "m1_system.h"
#include "m1_gpio.h"
#include "m1_gpio_monitor.h"

// External definitions from m1_gpio.c
extern S_GPIO_IO_t m1_ext_gpio[M1_EXT_GPIO_LIST_N];
extern const char *m1_ext_gpio_label[M1_EXT_GPIO_LIST_N];

void gpio_monitor_run(void) {
    S_M1_Buttons_Status this_button_status;
    S_M1_Main_Q_t q_item;
    BaseType_t ret;
    bool running = true;

    while(running) {
        m1_u8g2_firstpage();
        do {
            u8g2_SetDrawColor(&m1_u8g2, M1_DISP_DRAW_COLOR_TXT);
            u8g2_SetFont(&m1_u8g2, M1_DISP_MAIN_MENU_FONT_B);
            u8g2_DrawStr(&m1_u8g2, 2, 10, "GPIO Status Monitor");
            
            u8g2_SetFont(&m1_u8g2, M1_DISP_SUB_MENU_FONT_N);
            
            int y = 22;
            // Display first 5 pins (for space)
            for(int i = 3; i < 8; i++) {
                GPIO_PinState state = HAL_GPIO_ReadPin(m1_ext_gpio[i].gpio_port, m1_ext_gpio[i].gpio_pin);
                char line[32];
                sprintf(line, "%s: %s", m1_ext_gpio_label[i], (state == GPIO_PIN_SET) ? "HIGH" : "LOW");
                u8g2_DrawStr(&m1_u8g2, 5, y, line);
                y += 9;
            }
            
            u8g2_SetFont(&m1_u8g2, u8g2_font_finderskeepers_tf);
            u8g2_DrawStr(&m1_u8g2, 2, 63, "Watching real-time | BACK to exit");
            
        } while (m1_u8g2_nextpage());

        // Use a small timeout to refresh the screen even without button presses
        ret = xQueueReceive(main_q_hdl, &q_item, pdMS_TO_TICKS(100)); 
        
        if (ret == pdTRUE && q_item.q_evt_type == Q_EVENT_KEYPAD) {
            ret = xQueueReceive(button_events_q_hdl, &this_button_status, 0);
            if (ret == pdTRUE && this_button_status.event[BUTTON_BACK_KP_ID] == BUTTON_EVENT_CLICK) {
                running = false;
            }
        }
    }
}
