#include "multiboot.h"


void	up_arrow(){
	if (g_virtual_y == -1){
		g_virtual_y = g_display.writting_y;
	} else if (g_virtual_y != 0){
		bzero(g_current_window->characters[--g_display.writting_y] + 8, WIDTH_CHAR_SCREEN - 8);
		g_display.writting_x = 8;
	}
	g_virtual_y == 0 ? g_virtual_y : g_virtual_y --;
	cls(64, WIDTH_CHAR_SCREEN, g_display.cursor_y, g_display.cursor_y + 16);
	printf("%s", g_current_window->characters[g_virtual_y] + 8);
	// TODO make it so that it removes the used buffer.

}

void	down_arrow(){

}
