#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "stm32h5xx_hal.h"
#include "main.h"
#include "m1_tasks.h"
#include "m1_lcd.h"
#include "m1_display.h"
#include "m1_system.h"
#include "m1_hello_world.h"

void hello_world_run(void) {
    S_M1_Buttons_Status this_button_status;
    S_M1_Main_Q_t q_item;
    BaseType_t ret;
    bool running = true;

    while(running) {
        // 1. Draw the screen
        m1_u8g2_firstpage();
        do {
            u8g2_SetDrawColor(&m1_u8g2, M1_DISP_DRAW_COLOR_TXT);
            u8g2_SetFont(&m1_u8g2, M1_DISP_MAIN_MENU_FONT_B);
            u8g2_DrawStr(&m1_u8g2, 10, 20, "Hello MonstaTek!");

            u8g2_SetFont(&m1_u8g2, M1_DISP_SUB_MENU_FONT_N);
            u8g2_DrawStr(&m1_u8g2, 5, 40, "Custom App is Running");
            u8g2_DrawStr(&m1_u8g2, 5, 55, "Press BACK to Exit");
        } while (m1_u8g2_nextpage());

        // 2. Wait for input
        ret = xQueueReceive(main_q_hdl, &q_item, portMAX_DELAY);
        if (ret != pdTRUE) continue;
        if (q_item.q_evt_type != Q_EVENT_KEYPAD) continue;

        ret = xQueueReceive(button_events_q_hdl, &this_button_status, 0);
        if (ret != pdTRUE) continue;

        if (this_button_status.event[BUTTON_BACK_KP_ID] == BUTTON_EVENT_CLICK) {
            running = false;
        }
    }
}
