#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <termios.h>

typedef struct tcolor tcolor;
typedef struct tstyle tstyle;
typedef struct tc tc;
typedef struct twin twin;

void twinit();
void twexit();
twin *twnew();
void twdel(twin*);
void twsetparent(twin*, twin*);
size_t twchildren(twin*);
size_t twparents(twin*, twin***);
twin *twfocus(twin*);
void twrefresh(twin*);
void twresize(twin*, uint16_t, uint16_t);
void twstyle(twin*, uint16_t, uint16_t, tstyle);
void twprint(twin*, uint16_t, uint16_t, char*, ...);
uint32_t twgetch(twin*);
void twscan(twin*, char*, ...);
