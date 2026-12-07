#include "multiboot.h"

typedef int (*callfn)(void *);

typedef struct {
	const char	key;
	callfn		fn;
} dict;

int	_putchar(void *x) {
	ft_putchar(*(uint8_t *)x, WHITE);
	return 1;
}

int	_putstr(void *x) {
	return ft_putstr(*(char **)x, WHITE);
}

int	_base10_itoa(void *x) {
	int32_t n = *(int32_t *)x;
	int32_t nlen = calc_len(n);
	char	s[nlen];

	char *str = itoa(n, s, nlen, "0123456789");
	_putstr(&str);
	return nlen;
}

int	_xbase16_itoa(void *x) {
	uintptr_t n = (uint32_t)*(void **)x;
	int32_t nlen = calc_len(n);
	char	s[nlen];

	char *str = itoa(n, s, nlen, "0123456789abcdef");
	_putstr(&str);
	return nlen;
}

int	_Xbase16_itoa(void *x) {
	int32_t n = *(uint32_t *)x;
	int32_t nlen = calc_len(n);
	char	s[nlen];

	char *str = itoa(n, s, nlen, "0123456789ABCDEF");
	_putstr(&str);
	return nlen;
}

static dict fn_mapping[] = {
	{'c', _putchar},
	{'s', _putstr},
	{'i', _base10_itoa},
	{'d', _base10_itoa},
	{'p', _Xbase16_itoa},
	{'x', _xbase16_itoa},
	{'X', _Xbase16_itoa},
	{0, 0x0},
};


callfn	find(char c) {
	uint32_t i = 0;

	while(fn_mapping[i].key != 0) {
		if (fn_mapping[i].key == c) {
			return fn_mapping[i].fn;
		}
		i++;	
	}
	return 0x0;
}


int	printf(const char *str, ...) {
	va_list		args;
	uint32_t	retlen = 0;

	va_start(args, str);
	while(*str != 0) {
		if (*str == '%') {
			if (*(str + 1) == '%') {
				retlen += _putchar("%");
			} else {
				callfn fn = find(*(str + 1));
				void *iarg = va_arg(args, void *);
				retlen += fn(&iarg);
			}
			str++;
		} else {
			retlen += _putchar((char *)str);
		}
		str++;
	}
	
	return (retlen);
}
