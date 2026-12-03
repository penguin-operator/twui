#include <twui.h>

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <stdarg.h>
#include <malloc.h>
#include <unistd.h>
#include <string.h>

struct termios orig;
twin *focused, *root;

typedef struct tcolor {
	enum: uint8_t {
		STD = 0,
		RGB = 1,
	} type;
	union {
		struct {
			enum: uint8_t {
				BLACK = 0,
				RED = 1,
				GREEN = 2,
				YELLOW = 3,
				BLUE = 4,
				MAGENTA = 5,
				CYAN = 6,
				WHITE = 7,
			} c;
			bool b;
		} std;
		struct { uint8_t r, g, b; } rgb;
	};
} tcolor;

typedef struct tstyle {
	enum: uint8_t {
		NONE = 0,
		BOLD = 1,
		DIM = 2,
	} w;
	bool italic, underline, strikethrough, blink, inverse, hidden;
	struct tcolor bg, fg;
} tstyle;

typedef struct tc {
	uint32_t c;
	struct tstyle s;
} tc;

typedef struct twin {
	struct twin *parent, **children;
	struct { uint16_t y, x; } pos;
	struct { uint16_t h, w; } size;
	struct {
		uint16_t y, x;
		enum: uint8_t {
			BLOCK = 1,
			UNDERLINE = 2,
			BEAM = 3,
		} s;
	} cursor;
	struct tc *newbuf, *oldbuf;
} twin;

void twinit() {
	struct termios term;
	struct winsize size;
	ioctl(0, TIOCGWINSZ, &size);
	ioctl(0, TCGETS, &orig);
	term = orig;
	term.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
	term.c_oflag &= ~(OPOST);
	term.c_cflag |= (CS8);
	term.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
	term.c_cc[VMIN] = 0;
	term.c_cc[VTIME] = 0;
	ioctl(0, TCSETSF, &term);
	write(1, "\e[?1049h\e[J\e[H", 14);
}

void twexit() {
	ioctl(0, TCSETS, &orig);
	write(1, "\e[?1049l", 8);
}

twin *twnew() {
	twin* w = malloc(sizeof(twin));
	if (!focused) focused = w;
	if (!root) root = w;
	return w;
}

void twdel(twin* w) {
	free(w);
}

void twsetparent(twin* w, twin* p) {
	
}

size_t twchildren(twin* w) {
	size_t n;
	while (w->children[n]) n++;
	return n;
}

size_t twparents(twin* w, twin*** a) {
	size_t n, i;
	for (twin* p = w; p; n++) p = w->parent;
	if (*a) *a = realloc(*a, sizeof(twin**)*(n+1));
	else *a = malloc(sizeof(twin**)*(n+1));
	for (twin* p = w; p; i++) *a[i] = p->parent;
	return n;
}

twin *twfocus(twin* w) {
	if (w) focused = w;
	return focused;
}

void twrefresh(twin* w) {
	
}

void twresize(twin* w, uint16_t y, uint16_t x) {
	
}

void twstyle(twin* w, uint16_t y, uint16_t x, tstyle s) {
	
}

void twprint(twin* w, uint16_t y, uint16_t x, char* f, ...) {
	
}

uint32_t twgetch(twin* w) {
	if (w != focused) return 0;
	uint32_t c;
	read(0, &c, 4);
	return c;
}

void twscan(twin* w, char* f, ...) {
	
}
