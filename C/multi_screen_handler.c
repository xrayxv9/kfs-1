#include "multiboot.h"

static uint8_t g_current_screen = PRIMARY_SCREEN;

void common_parts(){
	g_current_window = &g_all_windows[g_current_screen];
	g_display.cursor_x = 0;
	g_display.cursor_y = 0;
	refresh();
}

void switch_right_screen(){
	printf("switch right %d\n", g_current_screen);
	if (g_current_screen != TERTIARY_SCREEN){
		g_current_screen++;
		common_parts();
	}
}

void switch_left_screen(){
	printf("switch left %d", g_current_screen);
	if (g_current_screen != PRIMARY_SCREEN){
		g_current_screen--;
		common_parts();
	}
}

