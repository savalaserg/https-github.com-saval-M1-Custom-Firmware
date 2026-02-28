#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "stm32h5xx_hal.h"
#include "main.h"
#include "m1_tasks.h"
#include "m1_lcd.h"
#include "m1_display.h"
#include "m1_system.h"
#include "m1_ascii_art.h"

// Define some ASCII arts (Simplified to fit 8px height font)
const char* skull_art[] = {
    "    .edXHHXXXXbe.",
    "  .XXXXXXXXXXXXXXbe.",
    " XXXXXXXXXXXXXXXXXXX",
    " XXXXXXXXXXXXXXXXXXX",
    " XX   XX   XX   XX",
    " XX X XX X XX X XX",
    NULL
};

const char* ghost_art[] = {
    "     .-'  ''-.",
    "    /   _   _  \\",
    "   |   (o) (o)  |",
    "   |     <      |",
    "   |    ___     |",
    "    \\          /",
    "     '._    _.'",
    NULL
};

const char* robot_art[] = {
    "      [  o  o  ]",
    "      [   --   ]",
    "    __[________]__",
    "   /  |  M 1   |  \\",
    "      |________|",
    "      /        \\",
    NULL
};

const char** arts[] = { skull_art, ghost_art, robot_art };
const char* art_names[] = { "Skull", "Ghost", "Robot" };
#define NUM_ARTS (sizeof(arts) / sizeof(arts[0]))

void ascii_art_run(void) {
    S_M1_Buttons_Status this_button_status;
    S_M1_Main_Q_t q_item;
    BaseType_t ret;
    bool running = true;
    uint8_t current_art_idx = 0;

    while(running) {
        m1_u8g2_firstpage();
        do {
            u8g2_SetDrawColor(&m1_u8g2, M1_DISP_DRAW_COLOR_TXT);
            
            // Draw Art Name
            u8g2_SetFont(&m1_u8g2, M1_DISP_MAIN_MENU_FONT_B);
            u8g2_DrawStr(&m1_u8g2, 2, 10, art_names[current_art_idx]);
            
            // Use standard small font
            u8g2_SetFont(&m1_u8g2, M1_DISP_SUB_MENU_FONT_N);
            const char** current_art = arts[current_art_idx];
            int y = 22;
            for(int i = 0; current_art[i] != NULL; i++) {
                u8g2_DrawStr(&m1_u8g2, 2, y, current_art[i]);
                y += 8; // standard 8px height
            }
            
            // Draw Footer
            u8g2_SetFont(&m1_u8g2, u8g2_font_finderskeepers_tf); // Tiny footer
            u8g2_DrawStr(&m1_u8g2, 2, 63, "LEFT/RIGHT to cycle | BACK exit");
            
        } while (m1_u8g2_nextpage());

        ret = xQueueReceive(main_q_hdl, &q_item, portMAX_DELAY);
        if (ret != pdTRUE) continue;
        if (q_item.q_evt_type != Q_EVENT_KEYPAD) continue;
        ret = xQueueReceive(button_events_q_hdl, &this_button_status, 0);
        if (ret != pdTRUE) continue;

        if (this_button_status.event[BUTTON_BACK_KP_ID] == BUTTON_EVENT_CLICK) {
            running = false;
        } else if (this_button_status.event[BUTTON_RIGHT_KP_ID] == BUTTON_EVENT_CLICK) {
            current_art_idx = (current_art_idx + 1) % NUM_ARTS;
        } else if (this_button_status.event[BUTTON_LEFT_KP_ID] == BUTTON_EVENT_CLICK) {
            if (current_art_idx == 0) current_art_idx = NUM_ARTS - 1;
            else current_art_idx--;
        }
    }
}
