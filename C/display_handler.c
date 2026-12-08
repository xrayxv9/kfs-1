#include "multiboot.h"

void	cls(uint32_t coo_x_begin, uint32_t coo_x_end, uint32_t coo_y_begin, uint32_t coo_y_end){
	for (uint32_t y = coo_y_begin; y < coo_y_end; y++){
		for (uint32_t x = coo_x_begin; x < coo_x_end; x++){
			g_display.fb[y * (g_display.pitch / 4) + x] = BLACK;
		}
	}
}

void	display_screen(){
	for (int y = 0; y < HEIGHT / CHAR_HEIGHT - 1; y++){
		printf("%s", g_current_window->characters[0]);
		for (int x = 0; x < WIDTH / CHAR_WIDTH - 1; x++){
			ft_putchar(g_current_window->characters[y][x], WHITE);
			if (g_current_window->characters[y][x] == '\n'){
				y++;
				break ;
			}
			else if (g_current_window->characters[y][x] == '\0'){
				return;
			}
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
