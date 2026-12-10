#include "multiboot.h"

void	cls(uint32_t coo_x_begin, uint32_t coo_x_end, uint32_t coo_y_begin, uint32_t coo_y_end){
	for (uint32_t y = coo_y_begin; y < coo_y_end; y++){
		for (uint32_t x = coo_x_begin; x < coo_x_end; x++){
			g_display.fb[y * (g_display.pitch / 4) + x] = BLACK;
		}
	}
}

void display_screen(void)
{
    uint32_t saved_x = g_display.cursor_x;
    uint32_t saved_y = g_display.cursor_y;
	uint8_t c;

    for (uint32_t y = 0; y < HEIGHT_CHAR_SCREEN; y++) {
        for (uint32_t x = 0; x < WIDTH_CHAR_SCREEN - 1; x++) {
            c = g_current_window->characters[y][x];
            if (c == 0 || c == '\n')
                break;

            g_display.cursor_x = x * CHAR_WIDTH;
            g_display.cursor_y = y * g_display.char_size;
            display_char(c, g_current_window->colors[y][x]);
        }
    }
	
    g_display.cursor_x = saved_x;
    g_display.cursor_y = saved_y;
}

void	refresh(){
	cls(0, WIDTH, 0, HEIGHT);
	display_screen();
}

void scroll() {
	for (uint32_t y = 1; y <= HEIGHT_CHAR_SCREEN - 1; y++) {
		for (uint32_t x = 0; x < WIDTH_CHAR_SCREEN; x++) {
			g_current_window->characters[y - 1][x] = g_current_window->characters[y][x];
			
			//Clear the last screen row
			if (y == HEIGHT_CHAR_SCREEN - 1) {
				g_current_window->characters[y][x] = 0x0;
			}
		}
	}
	
	refresh();
}

void put_pixel(uint32_t x, uint32_t y, uint32_t color){
	g_display.fb[y * g_pitch + x] = color;
}
