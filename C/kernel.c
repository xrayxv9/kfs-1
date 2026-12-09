#include "multiboot.h"

display_ctx_t	g_display;
multi_screen	g_all_windows[TOTAL_SCREEN];
multi_screen	*g_current_window = &g_all_windows[PRIMARY_SCREEN];
uint32_t	g_pitch = 0;


void kernel_main(uint32_t magic, struct multiboot_info *mbi) {
    uint8_t *glyphs;

    if (magic != 0x2BADB002) return;            /* not start with multiboot launcher */
    if (!CHECK_FLAG(mbi->flags, 12)) return;    /* no framebuffer */
    if (mbi->framebuffer_bpp != 32) return;     /* this code write only 32bits pixels */

    glyphs = init_font(&(g_display.char_size));
    if (glyphs == 0x0){
		return;
	}

	g_display.fb = (uint32_t *)(uintptr_t)mbi->framebuffer_addr;
    g_display.pitch = mbi->framebuffer_pitch;
    g_display.width = mbi->framebuffer_width;
    g_display.height = mbi->framebuffer_height;
    g_display.glyphs = glyphs;
    g_display.cursor_x = 0;
    g_display.cursor_y = 0;
	g_display.writting_x = 0;
    g_display.writting_y = 0;


	PIC_remap(0x20, 0x28);
	IRQ_clear_mask(1);
	IRQ_clear_mask(0);
	idt_init();

	g_pitch = g_display.pitch / 4;
	uint32_t size_line = sizeof(g_all_windows[0].characters[0]);
	for (uint32_t i = 0; i < 3; i++){
		for (uint32_t x = 0; x < HEIGHT_CHAR_SCREEN; x++){
			bzero(g_all_windows[i].characters[x], size_line);
		}
		g_all_windows[i].writting_y = 0;
		g_all_windows[i].writting_x = 0;
	}


	printf("size: %d\n", size_line);
	printf("height: %d\n", HEIGHT_CHAR_SCREEN);
}
