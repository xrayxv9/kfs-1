#include "multiboot.h"

display_ctx_t g_display;
multi_screen	g_all_windows[TOTAL_SCREEN];
multi_screen	*g_current_window = &g_all_windows[PRIMARY_SCREEN];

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

	PIC_remap(0x20, 0x28);
	IRQ_clear_mask(1);
	idt_init();


	uint32_t size_line = sizeof(g_all_windows[0].characters[0]);
	printf("size len : %d\n", size_line);
	for (uint32_t i = 0; i < 3; i++){
		for (uint32_t x = 0; x < HEIGHT / CHAR_HEIGHT; x++){
			bzero(g_all_windows[i].characters[x], size_line);
		}
	}


	uint32_t i = 42;
	uint32_t len = calc_len(i);
	char str[len];
	char *s = itoa(i, str, len, "0123456789");
	for (int i = 0; s[i]; i++){
		ft_putchar(s[i], WHITE);
	}

	printf("\nheight: %d \n", g_display.height);	
	printf("size: %d\n", g_display.char_size);	
	printf("width: %d\n", g_display.width);	
	printf("str test: %s\n", "coucou");	
	printf("char test: %c\n", 'c');	
	printf("addr test: %p\n", str);	
}
