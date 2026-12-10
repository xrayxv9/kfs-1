#include "multiboot.h"


void	cls(uint32_t coo_x_begin, uint32_t coo_x_end, uint32_t coo_y_begin, uint32_t coo_y_end){
	for (uint32_t y = coo_y_begin; y < coo_y_end; y++){
		for (uint32_t x = coo_x_begin; x < coo_x_end; x++){
			g_display.fb[y * (g_display.pitch / 4) + x] = BLACK;
		}
	}
}

void	display_screen(){
	// for (uint32_t y = 0; y <= g_current_window->writting_y; y++){
	// 	printf("%s", g_current_window->characters[y]);
	// }
	for (uint32_t y = 0; y <= g_current_window->writting_y; y++){
		for (uint32_t x = 0; g_current_window->characters[y][x]; x++){
			ft_putchar(g_current_window->characters[y][x], g_current_window->colors[y][x]);
		}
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

void print_prompt(){
	uint32_t	colors[6];

	if (g_current_window->index == PRIMARY_SCREEN){
		colors[0] = 0x00FF8000;
		colors[1] = 0x00ff7700;
		colors[2] = 0x00FF6F00;
		colors[3] = 0x00FF6700;
		colors[4] = 0x00FF5E00;
		colors[5] = 0x00FF5600;
	} else if (g_current_window->index == SECONDARY_SCREEN){
		colors[0] = 0x0055FF00;
		colors[1] = 0x0066FF00;
		colors[3] = 0x0077FF00;
		colors[2] = 0x0088FF00;
		colors[4] = 0x0099FF00;
		colors[5] = 0x00BBFF00;
	} else{
		colors[0] = 0x001B07E1;
		colors[1] = 0x00240AD7;
		colors[3] = 0x002D0CCD;
		colors[2] = 0x00360FC3;
		colors[4] = 0x003F12B9;
		colors[5] = 0x005117A5;
	}
	ft_putchar('K', colors[0]);
	ft_putchar('F', colors[1]);
	ft_putchar('S', colors[2]);
	ft_putchar('-', colors[3]);
	ft_putchar('1', colors[4]);
	ft_putchar(' ', WHITE);
	ft_putchar('>', colors[5]);
	ft_putchar(' ', WHITE);

}
