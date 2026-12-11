#include "multiboot.h"

typedef struct {
	const char	*input;
	uint32_t	index;
	uint8_t		decoded[3];
	uint8_t		decoded_index;
	uint8_t		decoded_count;
	bool		ended;
	bool		invalid;
} base64_reader_t;

static int	next_base64_char(base64_reader_t *reader)
{
	uint8_t	c;

	while ((c = (uint8_t)reader->input[reader->index]) != 0) {
		reader->index++;
		if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
			continue;
		return c;
	}
	return 0;
}

static int	base64_value(int c)
{
	if (c >= 'A' && c <= 'Z')
		return c - 'A';
	if (c >= 'a' && c <= 'z')
		return c - 'a' + 26;
	if (c >= '0' && c <= '9')
		return c - '0' + 52;
	if (c == '+')
		return 62;
	if (c == '/')
		return 63;
	return -1;
}

static bool	base64_trailing_whitespace(base64_reader_t *reader)
{
	uint8_t	c;

	while ((c = (uint8_t)reader->input[reader->index]) != 0) {
		reader->index++;
		if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
			return false;
	}
	return true;
}

static bool	base64_next_byte(base64_reader_t *reader, uint8_t *byte)
{
	int		c[4];
	int		v[4];
	uint8_t	count;

	if (reader->invalid)
		return false;
	if (reader->decoded_index < reader->decoded_count) {
		*byte = reader->decoded[reader->decoded_index++];
		return true;
	}
	if (reader->ended)
		return false;

	c[0] = next_base64_char(reader);
	if (c[0] == 0) {
		reader->ended = true;
		return false;
	}
	c[1] = next_base64_char(reader);
	c[2] = next_base64_char(reader);
	c[3] = next_base64_char(reader);
	if (c[1] == 0) {
		reader->invalid = true;
		return false;
	}
	v[0] = base64_value(c[0]);
	v[1] = base64_value(c[1]);
	if (v[0] < 0 || v[1] < 0) {
		reader->invalid = true;
		return false;
	}

	count = 3;
	if (c[2] == 0) {
		if ((v[1] & 0x0F) != 0) {
			reader->invalid = true;
			return false;
		}
		count = 1;
		reader->ended = true;
	} else if (c[2] == '=') {
		if (c[3] != '=' || (v[1] & 0x0F) != 0) {
			reader->invalid = true;
			return false;
		}
		count = 1;
		reader->ended = true;
		if (!base64_trailing_whitespace(reader)) {
			reader->invalid = true;
			return false;
		}
	} else {
		v[2] = base64_value(c[2]);
		if (v[2] < 0) {
			reader->invalid = true;
			return false;
		}
		if (c[3] == 0) {
			if ((v[2] & 0x03) != 0) {
				reader->invalid = true;
				return false;
			}
			count = 2;
			reader->ended = true;
		} else if (c[3] == '=') {
			if ((v[2] & 0x03) != 0) {
				reader->invalid = true;
				return false;
			}
			count = 2;
			reader->ended = true;
			if (!base64_trailing_whitespace(reader)) {
				reader->invalid = true;
				return false;
			}
		} else {
			v[3] = base64_value(c[3]);
			if (v[3] < 0) {
				reader->invalid = true;
				return false;
			}
		}
	}

	reader->decoded[0] = (uint8_t)((v[0] << 2) | (v[1] >> 4));
	reader->decoded[1] = count > 1
		? (uint8_t)((v[1] << 4) | (v[2] >> 2)) : 0;
	reader->decoded[2] = count > 2
		? (uint8_t)((v[2] << 6) | v[3]) : 0;
	reader->decoded_count = count;
	reader->decoded_index = 1;
	*byte = reader->decoded[0];
	return true;
}

static bool	base64_reader_init(base64_reader_t *reader, const char *input)
{
	uint32_t	i;

	if (input == 0)
		return false;
	reader->input = input;
	reader->index = 0;
	reader->decoded_index = 0;
	reader->decoded_count = 0;
	reader->ended = false;
	reader->invalid = false;
	if (input[0] != 'd' || input[1] != 'a' || input[2] != 't'
		|| input[3] != 'a' || input[4] != ':')
		return true;
	i = 5;
	while (input[i] != 0 && input[i] != ',')
		i++;
	if (input[i] != ',' || i < 7 || input[i - 7] != ';'
		|| input[i - 6] != 'b' || input[i - 5] != 'a'
		|| input[i - 4] != 's' || input[i - 3] != 'e'
		|| input[i - 2] != '6' || input[i - 1] != '4')
		return false;
	reader->index = i + 1;
	return true;
}

static bool	read_bmp_bytes(base64_reader_t *reader, uint8_t *bytes,
	uint32_t count)
{
	for (uint32_t i = 0; i < count; i++) {
		if (!base64_next_byte(reader, &bytes[i]))
			return false;
	}
	return true;
}

static uint16_t	read_u16(const uint8_t *bytes)
{
	return (uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8);
}

static uint32_t	read_u32(const uint8_t *bytes)
{
	return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8)
		| ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

bool	image_decode_base64_bmp(const char *base64, uint32_t *pixels,
	uint32_t max_pixels, uint32_t *width, uint32_t *height)
{
	base64_reader_t	reader;
	uint8_t			header[54];
	uint8_t			pixel[4];
	uint32_t		image_width;
	uint32_t		image_height;
	uint32_t		bits_per_pixel;
	uint32_t		bytes_per_pixel;
	uint32_t		row_size;
	uint32_t		image_size;
	uint32_t		pixel_offset;
	uint32_t		file_size;
	uint32_t		dib_size;
	uint32_t		padding;
	bool			top_down;

	if (width != 0)
		*width = 0;
	if (height != 0)
		*height = 0;
	if (pixels == 0 || width == 0 || height == 0 || max_pixels == 0
		|| !base64_reader_init(&reader, base64)
		|| !read_bmp_bytes(&reader, header, sizeof(header)))
		return false;
	if (header[0] != 'B' || header[1] != 'M')
		return false;

	file_size = read_u32(header + 2);
	pixel_offset = read_u32(header + 10);
	dib_size = read_u32(header + 14);
	image_width = read_u32(header + 18);
	image_height = read_u32(header + 22);
	top_down = (image_height & 0x80000000u) != 0;
	if (top_down)
		image_height = 0u - image_height;
	bits_per_pixel = read_u16(header + 28);
	if (dib_size < 40 || dib_size > 0xFFFFFFFFu - 14
		|| pixel_offset < 14 + dib_size || image_width == 0
		|| image_height == 0 || read_u16(header + 26) != 1
		|| (bits_per_pixel != 24 && bits_per_pixel != 32)
		|| read_u32(header + 30) != 0
		|| image_width > max_pixels / image_height)
		return false;
	bytes_per_pixel = bits_per_pixel / 8;
	if (image_width > (0xFFFFFFFFu - 31) / bits_per_pixel)
		return false;
	row_size = ((image_width * bits_per_pixel + 31) / 32) * 4;
	if (image_height > 0xFFFFFFFFu / row_size)
		return false;
	image_size = row_size * image_height;
	if (pixel_offset > 0xFFFFFFFFu - image_size
		|| (file_size != 0 && file_size < pixel_offset + image_size))
		return false;
	padding = row_size - image_width * bytes_per_pixel;

	for (uint32_t i = sizeof(header); i < pixel_offset; i++) {
		uint8_t ignored;

		if (!base64_next_byte(&reader, &ignored))
			return false;
	}
	for (uint32_t file_y = 0; file_y < image_height; file_y++) {
		uint32_t	destination_y;

		destination_y = top_down ? file_y : image_height - 1 - file_y;
		for (uint32_t x = 0; x < image_width; x++) {
			if (!read_bmp_bytes(&reader, pixel, bytes_per_pixel))
				return false;
			pixels[destination_y * image_width + x] =
				((uint32_t)pixel[2] << 16) | ((uint32_t)pixel[1] << 8)
				| pixel[0];
		}
		for (uint32_t i = 0; i < padding; i++) {
			uint8_t ignored;

			if (!base64_next_byte(&reader, &ignored))
				return false;
		}
	}
	while (base64_next_byte(&reader, &pixel[0]))
		;
	if (reader.invalid)
		return false;
	*width = image_width;
	*height = image_height;
	return true;
}

bool	image_display_base64_bmp(const char *base64, uint32_t *pixels,
	uint32_t max_pixels)
{
	uint32_t	image_width;
	uint32_t	image_height;
	uint32_t	source_x;
	uint32_t	source_y;
	uint32_t	draw_width;
	uint32_t	draw_height;
	uint32_t	screen_x;
	uint32_t	screen_y;

	if (g_display.fb == 0 || g_display.width == 0 || g_display.height == 0
		|| !image_decode_base64_bmp(base64, pixels, max_pixels,
			&image_width, &image_height))
		return false;
	source_x = image_width > g_display.width
		? (image_width - g_display.width) / 2 : 0;
	source_y = image_height > g_display.height
		? (image_height - g_display.height) / 2 : 0;
	draw_width = image_width < g_display.width ? image_width : g_display.width;
	draw_height = image_height < g_display.height
		? image_height : g_display.height;
	screen_x = image_width < g_display.width
		? (g_display.width - image_width) / 2 : 0;
	screen_y = image_height < g_display.height
		? (g_display.height - image_height) / 2 : 0;
	for (uint32_t y = 0; y < draw_height; y++) {
		for (uint32_t x = 0; x < draw_width; x++) {
			put_pixel(screen_x + x, screen_y + y,
				pixels[(source_y + y) * image_width + source_x + x]);
		}
	}
	return true;
}
