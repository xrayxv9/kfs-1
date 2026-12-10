#include "multiboot.h"

bool	check_color(uint32_t color){
	switch (color) {
		case 0x00FF8000: 
		case 0x0055FF00:
		case 0x001B07E1:
			return true;
		default:
			return false;

	}
}

uint32_t	last_validated_line(){
	int32_t y = g_current_window->validated_y - 1;

	while (y > 0){
		if (g_current_window->characters[y][0] == 'K' && check_color(g_current_window->colors[y][0])){
			return y;
		}
		y--;
	}
	return y;
}

uint32_t	strlen_multiline(uint32_t y, uint8_t *line_number){
	uint32_t	i = 0;
	uint32_t	row = 0;
	uint8_t		*line = g_current_window->characters[y] + 8;

	while (line[row] != '\n'){
		if (!line[row]){
			line = g_current_window->characters[++y];
			row = 0;
			*line_number += 1;
		}else {
			i++;
		}
	}
	return (i);
}


void	up_arrow(){
	static	uint32_t	saved_writting_y;
	static	uint8_t		line_number = 0;

	if (g_virtual_y == -1){
		g_virtual_y = g_current_window->validated_y - 1;
		saved_writting_y = g_display.writting_y;
		line_number = saved_writting_y - g_current_window->validated_y;
	}
	bzero(g_current_window->characters[g_current_window->validated_y] + 8, WIDTH_CHAR_SCREEN - 8);
	for (uint8_t i = 0; i < line_number; i++){
		bzero(g_current_window->characters[g_current_window->validated_y + i], WIDTH_CHAR_SCREEN);
	}
	// if (g_virtual_y != 0){
	// 	bzero(g_current_window->characters[] + 8, WIDTH_CHAR_SCREEN - 8);
	// 	g_display.writting_x = 8;
	// 	g_virtual_y == 0 ? g_virtual_y : g_virtual_y --;
	// 	cls(64, WIDTH_CHAR_SCREEN, g_display.cursor_y, g_display.cursor_y + 16);
	// 	printf("%s", g_current_window->characters[g_virtual_y] + 8);
	// }
	printf("%d\n", g_virtual_y);
	// TODO make it so that it removes the used buffer.

}

void	down_arrow(){

}
