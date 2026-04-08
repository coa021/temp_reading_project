/*
 * my_display.c
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#include "display/my_display.h"
#include <stdio.h>

void draw(float temp, float threshold) {
	char temp_buff[32];
	char thr_buff[16];

	snprintf(temp_buff, sizeof(temp_buff), "Temp: %.2f C", temp);
	snprintf(thr_buff, sizeof(thr_buff), "Thr: %d", (int) threshold);

	ssd1306_Fill(Black);

	ssd1306_SetCursor(2, 0);
	ssd1306_WriteString("Temp Sensor", Font_7x10, White);

	ssd1306_SetCursor(2, 12);
	ssd1306_WriteString(thr_buff, Font_7x10, White);

	ssd1306_SetCursor(2, 28);
	ssd1306_WriteString(temp_buff, Font_11x18, White);

	ssd1306_UpdateScreen();
}
