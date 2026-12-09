#include "multiboot.h"


void	cls(uint32_t coo_x_begin, uint32_t coo_x_end, uint32_t coo_y_begin, uint32_t coo_y_end){
	for (uint32_t y = coo_y_begin; y < coo_y_end; y++){
		for (uint32_t x = coo_x_begin; x < coo_x_end; x++){
			g_display.fb[y * (g_display.pitch / 4) + x] = BLACK;
		}
	}
}

void	display_screen(){
	for (uint32_t y = 0; y <= g_current_window->writting_y; y++){
		printf("%s", g_current_window->characters[y]);
	}
}

void	refresh(){
	cls(0, WIDTH, 0, HEIGHT);
	display_screen();
}

void scroll(){
	memmove(g_current_window->characters[0], g_current_window->characters[1], (HEIGHT / CHAR_HEIGHT - 1) * sizeof g_current_window->characters[0]);
	bzero(g_current_window->characters[HEIGHT / CHAR_HEIGHT - 1], WIDTH / CHAR_WIDTH);
	refresh();
}

void put_pixel(uint32_t x, uint32_t y, uint32_t color){
	g_display.fb[y * g_pitch + x] = color;
}
