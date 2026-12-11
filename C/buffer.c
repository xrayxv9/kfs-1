#include "multiboot.h"

void clear()
{
	cls(PROMPT_SIZE, WIDTH - PROMPT_SIZE, g_display.cursor_y, g_display.cursor_y + 16);
	bzero(g_current_window->characters[g_display.writting_y] + PROMPT_SIZE_CHAR, WIDTH_CHAR_SCREEN - PROMPT_SIZE_CHAR);

}

void	common_part(){
	clear();
	g_display.writting_x = PROMPT_SIZE_CHAR - 1;
	g_display.cursor_x = PROMPT_SIZE;
	if (g_current_window->virtual_y == g_display.writting_y){
		return ;
	}
	uint8_t *str = g_current_window->characters[g_current_window->virtual_y];
	for (int i = PROMPT_SIZE_CHAR - 1; str[i] && str[i] != '\n'; i++){
		handle_char(str[i], WHITE);
	}
}

void	up_arrow(){
	if (g_current_window->virtual_y == 900){
		g_current_window->virtual_y = g_display.writting_y - 1;
	} else if (g_current_window->virtual_y != 0){
		g_current_window->virtual_y--;
	}	
	common_part();
}

void	down_arrow(){
	if (g_current_window->virtual_y != 900 && g_current_window->virtual_y != g_display.writting_y){
		g_current_window->virtual_y++;
		common_part();
	}
}
