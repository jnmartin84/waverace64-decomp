#ifndef FONT_H
#define FONT_H

/* The first argument of Font_SetStyle: how the characters that follow are coloured. A pulse changes its
 * colour all the time, by way of the colours named and back. */
typedef enum FontStyle {
    /*  0 */ FONT_STYLE_PLAIN,        /* the colours of the font itself */
    /*  1 */ FONT_STYLE_FLAT,         /* one colour, the first of the four given */
    /*  2 */ FONT_STYLE_CORNERS,      /* a colour for each corner of a character; can be scaled */
    /*  3 */ FONT_STYLE_PULSE_RED,    /* red, yellow, white */
    /*  4 */ FONT_STYLE_PULSE_ORANGE, /* black, red, yellow; the menus use it for a value that is not the default */
    /*  5 */ FONT_STYLE_PULSE_LIME,   /* green, yellow, white */
    /*  6 */ FONT_STYLE_PULSE_GREEN,  /* black, green, yellow; the menus use it for the marked line */
    /*  7 */ FONT_STYLE_TINT,         /* tinted with the first colour; the menus use grey for a line that is closed */
    /*  8 */ FONT_STYLE_PULSE_PINK,   /* pink, magenta, red */
    /*  9 */ FONT_STYLE_PULSE_PALE,   /* pale green, white */
    /* 10 */ FONT_STYLE_ALPHA         /* white; the first colour value is the opacity */
} FontStyle;

/* What Font_GetGlyph gives for a space. */
#define FONT_GLYPH_SPACE 0xFF

#endif
