#include "multiboot.h"

static t_mouse mouse = {0};

void	save_color(){
	for (uint8_t virtual_y = 0; virtual_y < CHAR_HEIGHT; virtual_y++){
		for (uint8_t virtual_x = 0; virtual_x  < CHAR_WIDTH; virtual_x++){
			mouse.colors[virtual_y][virtual_x] = g_display.fb[ (virtual_y + mouse.y ) * g_pitch + (virtual_x + mouse.x)];
		}
	}
}

/**
 *	MOUSE DOCUMENTATION
 *
 * packet[0] -> flags of the mouse state
 * bit 0 : left click
 * bit 1 : right click
 * bit 2 : middle click
 * bit 3 : check alignment with first byte
 * bit 4 : horizontal movement 1 = negative 0 = positive
 * bit 5 : vertical movement 1 = negative 0 = positive
 * bit 6 : overflow on X (if you move the mouse too fast)
 * bit 7 : overflow on Y
 *
 * packet[1] -> horizontal deplacement
 * packet[2] -> vertical deplacement
 *
 * CYCLE
 * We do not receive all three packet at once, we have to get them one by one
 * therefore, it is needed to increment the cycle var to know which value we are currently getting
 * */
void	mouse_apply_info(){
	uint8_t		flags;
	int32_t	dx;
	int32_t	dy;
	int32_t	next_x;
	int32_t	next_y;

	flags = mouse.packet[0];
	dx = (int32_t)mouse.packet[1];
	dy = (int32_t)mouse.packet[2];
	if (flags & 0x10) /* 0x10 - 0001 0000 (bit 4) */ 
		dx |= ~0xFF; /* the movement is only on 8 bits so we get only the 8 lower bits */
	if (flags & 0x20) /* 0x20 - 0010 0000 (bit 5) */
		dy |= ~0xFF;
	mouse.left_click = (flags & 0x01);
	mouse.right_click = (flags & 0x02) >> 1;
	next_x = (int32_t)mouse.x + dx;
	next_y = (int32_t)mouse.y - dy;
	if (next_x < 0){
		next_x = 0;
	} else if (next_x >= WIDTH - CHAR_WIDTH){
		next_x = WIDTH - CHAR_WIDTH;
	}
	if (next_y < 0){
		next_y = 0;
	} else if (next_y >= HEIGHT- CHAR_HEIGHT){
		next_y = HEIGHT - CHAR_HEIGHT;
	}
	display_back(mouse.x, mouse.y, mouse.colors);
	mouse.x = next_x;
	mouse.y = next_y;
	save_color();
	display_mouse(mouse.x, mouse.y);
}

void	mouse_handler(){
	uint8_t	byte;

	byte = inb(MOUSE_DATA_PORT);
	if (mouse.cycle == 0){
		if (byte & 0x08){
			mouse.packet[0] = byte;
			mouse.cycle++;
		}
	}else if (mouse.cycle == 1){
		mouse.packet[1] = byte;
		mouse.cycle++;
	} else{
		mouse.packet[2] = byte;
		mouse.cycle = 0;
		mouse_apply_info();
	}
	PIC_sendEOI(12);
}
