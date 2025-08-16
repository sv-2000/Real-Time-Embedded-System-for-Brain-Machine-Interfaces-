/*
 * Copyright (c) 2024 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: Apache-2.0
 */
 
#include <zephyr/logging/log.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
 
/* STEP 7 - Include the header file for the ili_screen_controller module*/
#include "ili_screen_controller.h"
 
LOG_MODULE_REGISTER(Lesson5_Exercise2, LOG_LEVEL_INF);
 
#define BKGCOLOR    0x00U       // Greyscale value for background
#define HLINECOLOR  0xFF0000    // RGB value for line-color (0xRRGGBB)
#define DLINECOLOR  0x0000FF    // RGB value for pixelated diagonal line (0xRRGGBB)
#define BOXCOLOR    0xFFFF00    // RGB value for box-color (0xRRGGBB)
#define DELAY       20          // Delay in ms for visual effect
 
int set_background_color(const struct device *screen, struct display_capabilities cap)
{
    uint8_t *buf;
    size_t buf_size;  
    uint16_t h_step = 1;
    int err;
    struct display_buffer_descriptor buf_desc;
   
    /* Set buffer size for one row and allocate buffer (1 pixel = 3 bytes) */
    buf_size = cap.x_resolution;
    buf_size *= 3;
    buf = k_malloc(buf_size);
    if (buf == NULL) {
        LOG_ERR("set_background_color: Memory allocation error");
        return -1;
    }
 
    /* Fill the buffer with greyscale and set buffer descriptor */
    (void)memset(buf, BKGCOLOR, buf_size);
    buf_desc.buf_size = buf_size;
    buf_desc.width = cap.x_resolution;  
    buf_desc.height = h_step;
    buf_desc.pitch = cap.x_resolution;
   
    /* STEP 8 - Write background values to screen (row by row) and free buffer */
    for (int idx = 0; idx < cap.y_resolution; idx += h_step) {  
        err = screen_write(screen, 0, idx, &buf_desc, buf);
        if (err < 0){
            return err;
        }
    }
    k_free(buf);
    return 0;
}
 
int draw_diagonal_line(const struct device *screen, uint8_t x, uint8_t y, uint8_t nump)
{
    uint8_t *buf;
    uint8_t buf_size = 1;
    int err;
    struct display_buffer_descriptor buf_desc;
    buf_size *= 3;
 
    /* Set buffer and descriptor for a single pixel */
    buf = k_malloc(buf_size);
    if (buf == NULL) {
        LOG_ERR("draw_diagonal_line: Memory allocation error");
        return -1;
    }
 
    buf_desc.buf_size = buf_size;
    buf_desc.width = buf_size;
    buf_desc.height = 1;
    buf_desc.pitch = buf_size;
 
    /* Fill the color buffer */
    fill_buf_24bit(DLINECOLOR, buf, buf_size);
 
    LOG_INF("Displaying diagonal line, starting pixel (x, y) = %2d, %2d", x, y);
    /* STEP 9 - Display a diagonal line given a starting location (x,y) */
    for (int i = 0; i < nump; i++)      
    {          
        err = screen_write(screen, x++, y++, &buf_desc, buf);
        if (err < 0) {
            return err;
        }
        display_blanking_off(screen);
        k_msleep(DELAY);
    }
    k_free(buf);
    LOG_INF("Last pixel (x, y)= %2d, %2d", x, y);
    return 0;
}
 
int draw_lines(const struct device *screen, uint8_t x, uint8_t y, uint8_t dy, uint8_t w, uint8_t numl)
{
    uint8_t *buf;
    size_t buf_size;
    int err;
    struct display_buffer_descriptor buf_desc;
 
    buf_size = w;
    buf_size *= 3;
   
    /* Set buffer and descriptor for a single line */      
    buf = k_malloc(buf_size);
    if (buf == NULL) {
        LOG_ERR("draw_lines: Memory allocation error");
        return -1;
    }
    buf_desc.buf_size = buf_size;
    buf_desc.width = buf_size;
    buf_desc.height = 1;
    buf_desc.pitch = buf_size;
       
    /* Fill the color buffer */
    fill_buf_24bit(HLINECOLOR, buf, buf_size);  
   
    LOG_INF("Displaying series of lines (1 line at a time), starting line (x, y) = %2d, %2d", x, y);
    /* STEP 10 - Display multiple straight lines with screen_write() */
    for (int i = 0; i < numl; i++)
    {      
        err = screen_write(screen, x, y, &buf_desc, buf);
        if (err < 0) {
            return err;
        }
        y -= dy;                
        display_blanking_off(screen);
        k_msleep(DELAY);
    }
    k_free(buf);
    LOG_INF("Last line (x, y)= %2d, %2d", x, y);
    return 0;
}
 
 
int draw_box(const struct device *screen, uint8_t x, uint8_t y, uint8_t w, uint8_t h )
{
    uint8_t *buf;
    size_t buf_size;
    int err;
    struct display_buffer_descriptor buf_desc;
 
    /* Set buffer and descriptor for rectangular box */
    buf_size = w * h;
    buf_size *= 3;
    buf = k_malloc(buf_size);
    if (buf == NULL) {
        LOG_ERR("draw_box: Memory allocation Error");
        return -1;
    }
    buf_desc.buf_size = buf_size;
    buf_desc.width = w;
    buf_desc.height = h;
    buf_desc.pitch = w;
   
    /* Fill the color buffer */
    fill_buf_24bit(BOXCOLOR, buf, buf_size);
 
    LOG_INF("Displaying a rectangular box, top left corner (x,y) = %2d, %2d", x, y);
    /* STEP 11 - Draw a  rectangular box, given the top left hand corner (x,y) */
    err = screen_write(screen, x, y, &buf_desc, buf);
    if (err < 0) {
        return err;
    }
 
    k_free(buf);
    LOG_INF("Bottom right corner (x, y) of box = %2d, %2d", x+w, y+h);
    display_blanking_off(screen);
 
    return 0;
}
 
/* Function to fill buffer with a single character and color */
int draw_char(const struct device *screen, uint8_t x, uint8_t y, char c, uint32_t color)
{
    uint8_t *buf;
    size_t buf_size;
    int err;
    struct display_buffer_descriptor buf_desc;
 
    /* Set buffer size for one character (8x8 pixels, 3 bytes per pixel RGB) */
    buf_size = 8 * 8 * 3;
    buf = k_malloc(buf_size);
    if (buf == NULL) {
        LOG_ERR("draw_char: Memory allocation error");
        return -1;
    }
 
    /* Fill the color buffer with black background */
    memset(buf, 0, buf_size);
 
    /* Draw basic character pixels - simple 8x8 font */
    for (int i = 0; i < 8; i++) {
        uint8_t line = 0;
        /* Create basic character patterns */
        /* Inside draw_char() function, replace the switch(c) part with this complete set */
        switch(c) {
            // Uppercase letters
            case 'A':
                if (i == 0) line = 0x3C;      /* 00111100 */
                else if (i == 1) line = 0x66;  /* 01100110 */
                else if (i == 2) line = 0xC3;  /* 11000011 */
                else if (i == 3) line = 0xC3;  /* 11000011 */
                else if (i == 4) line = 0xFF;  /* 11111111 */
                else if (i == 5) line = 0xC3;  /* 11000011 */
                else line = 0xC3;              /* 11000011 */
                break;
            case 'B':
                if (i == 0 || i == 3 || i == 7) line = 0xFE; /* 11111110 */
                else line = 0xC3;                            /* 11000011 */
                break;
            case 'C':
                if (i == 0 || i == 7) line = 0x7E;  /* 01111110 */
                else line = 0xC0;                    /* 11000000 */
                break;
            case 'D':
                if (i == 0 || i == 7) line = 0xFC;  /* 11111100 */
                else line = 0xC3;                    /* 11000011 */
                break;
            case 'E':
                if (i == 0 || i == 3 || i == 7) line = 0xFF; /* 11111111 */
                else line = 0xC0;                            /* 11000000 */
                break;
            case 'F':
                if (i == 0) line = 0xFF;   /* 11111111 */
                else if (i == 3) line = 0xF0; /* 11110000 */
                else line = 0xC0;           /* 11000000 */
                break;
            case 'G':
                if (i == 0 || i == 7) line = 0x7E;      /* 01111110 */
                else if (i == 1 || i == 2) line = 0xC0;  /* 11000000 */
                else if (i == 3) line = 0xCF;           /* 11001111 */
                else line = 0xC3;                       /* 11000011 */
                break;
            case 'H':
                if (i == 3) line = 0xFF;   /* 11111111 */
                else line = 0xC3;          /* 11000011 */
                break;
            case 'I':
                if (i == 0 || i == 7) line = 0x3C;  /* 00111100 */
                else line = 0x18;                    /* 00011000 */
                break;
            case 'J':
                if (i == 7) line = 0x7E;            /* 01111110 */
                else if (i < 6) line = 0x0C;        /* 00001100 */
                else line = 0xCC;                    /* 11001100 */
                break;
            case 'K':
                if (i == 0 || i == 7) line = 0xC3;      /* 11000011 */
                else if (i == 1 || i == 6) line = 0xC6;  /* 11000110 */
                else if (i == 2 || i == 5) line = 0xCC;  /* 11001100 */
                else line = 0xF8;                        /* 11111000 */
                break;
            case 'L':
                if (i == 7) line = 0xFF;   /* 11111111 */
                else line = 0xC0;          /* 11000000 */
                break;
            case 'M':
                if (i == 0) line = 0xC3;      /* 11000011 */
                else if (i == 1) line = 0xE7;  /* 11100111 */
                else if (i == 2) line = 0xFF;  /* 11111111 */
                else if (i == 3) line = 0xDB;  /* 11011011 */
                else line = 0xC3;              /* 11000011 */
                break;
            case 'N':
                if (i == 0) line = 0xC3;      /* 11000011 */
                else if (i == 1) line = 0xE3;  /* 11100011 */
                else if (i == 2) line = 0xF3;  /* 11110011 */
                else if (i == 3) line = 0xDB;  /* 11011011 */
                else if (i == 4) line = 0xCF;  /* 11001111 */
                else if (i == 5) line = 0xC7;  /* 11000111 */
                else line = 0xC3;              /* 11000011 */
                break;
            case 'O':
                if (i == 0 || i == 7) line = 0x7E;  /* 01111110 */
                else line = 0xC3;                    /* 11000011 */
                break;
            case 'P':
                if (i == 0 || i == 3) line = 0xFE;  /* 11111110 */
                else if (i < 3) line = 0xC3;        /* 11000011 */
                else line = 0xC0;                    /* 11000000 */
                break;
            case 'Q':
                if (i == 0) line = 0x3C;      /* 00111100 */
                else if (i == 1) line = 0x66;  /* 01100110 */
                else if (i == 2) line = 0xC3;  /* 11000011 */
                else if (i == 3) line = 0xC3;  /* 11000011 */
                else if (i == 4) line = 0xCF;  /* 11001111 */
                else if (i == 5) line = 0xC6;  /* 11000110 */
                else if (i == 6) line = 0x66;  /* 01100110 */
                else line = 0x3F;              /* 00111111 */
                break;
            case 'R':
                if (i == 0 || i == 3) line = 0xFE;      /* 11111110 */
                else if (i < 3) line = 0xC3;            /* 11000011 */
                else if (i == 4) line = 0xC6;           /* 11000110 */
                else if (i == 5) line = 0xCC;           /* 11001100 */
                else line = 0xC3;                       /* 11000011 */
                break;
            case 'S':
                if (i == 0 || i == 7) line = 0x7E;      /* 01111110 */
                else if (i < 3) line = 0xC0;            /* 11000000 */
                else if (i == 3) line = 0x7C;           /* 01111100 */
                else line = 0x03;                       /* 00000011 */
                break;
            case 'T':
                if (i == 0) line = 0xFF;   /* 11111111 */
                else line = 0x18;          /* 00011000 */
                break;
            case 'U':
                if (i == 7) line = 0x7E;   /* 01111110 */
                else line = 0xC3;          /* 11000011 */
                break;
            case 'V':
                if (i < 5) line = 0xC3;           /* 11000011 */
                else if (i == 5) line = 0x66;      /* 01100110 */
                else if (i == 6) line = 0x3C;      /* 00111100 */
                else line = 0x18;                  /* 00011000 */
                break;
            case 'W':
                if (i < 5) line = 0xC3;           /* 11000011 */
                else if (i == 5) line = 0xDB;      /* 11011011 */
                else if (i == 6) line = 0xFF;      /* 11111111 */
                else line = 0x66;                  /* 01100110 */
                break;
            case 'X':
                if (i == 0 || i == 7) line = 0xC3;  /* 11000011 */
                else if (i == 1 || i == 6) line = 0x66; /* 01100110 */
                else if (i == 2 || i == 5) line = 0x3C; /* 00111100 */
                else line = 0x18;                       /* 00011000 */
                break;
            case 'Y':
                if (i < 2) line = 0xC3;           /* 11000011 */
                else if (i == 2) line = 0x66;      /* 01100110 */
                else if (i == 3) line = 0x3C;      /* 00111100 */
                else line = 0x18;                  /* 00011000 */
                break;
            case 'Z':
                if (i == 0 || i == 7) line = 0xFF;  /* 11111111 */
                else if (i == 1) line = 0x03;       /* 00000011 */
                else if (i == 2) line = 0x06;       /* 00000110 */
                else if (i == 3) line = 0x0C;       /* 00001100 */
                else if (i == 4) line = 0x18;       /* 00011000 */
                else if (i == 5) line = 0x30;       /* 00110000 */
                else line = 0x60;                   /* 01100000 */
                break;
 
            // Lowercase letters
            case 'a':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else if (i > 3) line = 0x63;        /* 01100011 */
                break;
            case 'b':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else line = 0x63;                    /* 01100011 */
                break;
            case 'c':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else if (i > 3) line = 0x60;        /* 01100000 */
                break;
            case 'd':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else line = 0x63;                    /* 01100011 */
                break;
            case 'e':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else if (i == 4) line = 0x7F;       /* 01111111 */
                else if (i > 4) line = 0x60;        /* 01100000 */
                break;
            case 'f':
                if (i == 1) line = 0x3E;            /* 00111110 */
                else if (i == 3) line = 0x3E;       /* 00111110 */
                else line = 0x18;                    /* 00011000 */
                break;
            case 'g':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else if (i > 3) line = 0x63;        /* 01100011 */
                else if (i == 8) line = 0x3E;       /* 00111110 */
                break;
            case 'h':
                if (i == 3) line = 0x7E;            /* 01111110 */
                else line = 0x63;                    /* 01100011 */
                break;
            case 'i':
                if (i == 1) line = 0x18;            /* 00011000 */
                else if (i > 2) line = 0x18;        /* 00011000 */
                break;
            case 'j':
                if (i == 1) line = 0x0C;            /* 00001100 */
                else if (i > 2) line = 0x0C;        /* 00001100 */
                else if (i == 7) line = 0x38;       /* 00111000 */
                break;
            case 'k':
                if (i == 0) line = 0x60;           /* 01100000 */
                else if (i == 1) line = 0x66;      /* 01100110 */
                else if (i == 2) line = 0x6C;      /* 01101100 */
                else if (i == 3) line = 0x78;      /* 01111000 */
                else if (i == 4) line = 0x7C;      /* 01111100 */
                else if (i == 5) line = 0x6E;      /* 01101110 */
                else line = 0x67;                  /* 01100111 */
                break;
            case 'l':
                if (i < 6) line = 0x18;            /* 00011000 */
                else line = 0x3E;                   /* 00111110 */
                break;
            case 'm':
                if (i == 3) line = 0x7F;           /* 01111111 */
                else if (i > 3) line = 0x6B;       /* 01101011 */
                break;
            case 'n':
                if (i == 3) line = 0x7E;           /* 01111110 */
                else if (i > 3) line = 0x63;       /* 01100011 */
                break;
            case 'o':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else if (i > 3) line = 0x63;        /* 01100011 */
                break;
            case 'p':
                if (i == 3 || i == 7) line = 0x7E;  /* 01111110 */
                else if (i > 3) line = 0x63;        /* 01100011 */
                else if (i > 7) line = 0x60;        /* 01100000 */
                break;
			case 'q':
    			if (i == 3 || i == 7) line = 0x7E;    /* 01111110 */
    			else if (i > 3) line = 0x63;          /* 01100011 */
    			else if (i == 8) line = 0x07;         /* 00000111 */
    			break;
			case 'r':
    			if (i == 3) line = 0x7E;              /* 01111110 */
    			else line = 0x60;                     /* 01100000 */
    			break;
			case 's':
				if (i == 3 || i == 7) line = 0x7E;    /* 01111110 */
				else if (i == 4) line = 0x60;         /* 01100000 */
				else if (i == 6) line = 0x1E;         /* 00011110 */
				break;
			case 't':
				if (i == 1) line = 0x7F;              /* 01111111 */
				else if (i > 2) line = 0x18;          /* 00011000 */
				break;
			case 'u':
				if (i > 3 && i < 7) line = 0x63;      /* 01100011 */
				else if (i == 7) line = 0x7E;         /* 01111110 */
				break;
			case 'v':
				if (i > 5) line = 0x63;               /* 01100011 */
				else if (i == 7) line = 0x1C;         /* 00011100 */
				break;
			case 'w':
				if (i > 3) line = 0x6B;               /* 01101011 */
				else if (i == 7) line = 0x3E;         /* 00111110 */
				break;
			case 'x':
				if (i == 1 || i == 7) line = 0x63;    /* 01100011 */
				else if (i == 3 || i == 5) line = 0x1C; /* 00011100 */
				break;
			case 'y':
				if (i > 4 && i < 7) line = 0x63;      /* 01100011 */
				else if (i == 7) line = 0x1E;         /* 00011110 */
				break;
			case 'z':
				if (i == 3 || i == 7) line = 0x7F;    /* 01111111 */
				else if (i == 5) line = 0x0E;         /* 00001110 */
				break;
			case '!':
				if (i < 6) line = 0x18;               /* 00011000 */
				else if (i == 7) line = 0x00;         /* 00000000 */
				else if (i == 8) line = 0x18;         /* 00011000 */
				break;
			case '?':
				if (i == 1) line = 0x3C;              /* 00111100 */
				else if (i == 2) line = 0x06;         /* 00000110 */
				else if (i == 3) line = 0x18;         /* 00011000 */
				else if (i == 5) line = 0x18;         /* 00011000 */
				break;
			case '.':
				if (i == 7) line = 0x00;              /* 00000000 */
				else if (i == 8) line = 0x18;         /* 00011000 */
				break;
			case ',':
				if (i == 7) line = 0x00;              /* 00000000 */
				else if (i == 8) line = 0x18;         /* 00011000 */
				else if (i == 9) line = 0x10;         /* 00010000 */
				break;
			case ':':
				if (i == 3) line = 0x18;              /* 00011000 */
				else if (i == 5) line = 0x18;         /* 00011000 */
				break;
			case '-':
				if (i == 4) line = 0x3E;              /* 00111110 */
				break;
			case '+':
				if (i == 3) line = 0x18;              /* 00011000 */
				else if (i == 4) line = 0x7E;         /* 01111110 */
				break;
			case '(':
				if (i == 1) line = 0x0C;              /* 00001100 */
				else if (i == 2) line = 0x18;         /* 00011000 */
				else if (i == 7) line = 0x18;         /* 00011000 */
				else if (i == 8) line = 0x0C;         /* 00001100 */
				break;
			case ')':
				if (i == 1) line = 0x18;              /* 00011000 */
				else if (i == 2) line = 0x0C;         /* 00001100 */
				else if (i == 7) line = 0x0C;         /* 00001100 */
				else if (i == 8) line = 0x18;         /* 00011000 */
				break;


        }
 
        /* Convert the line pattern to RGB pixels */
        for (int j = 0; j < 8; j++) {
            if (line & (0x80 >> j)) {
                int idx = (i * 8 + j) * 3;
                buf[idx] = (color >> 16) & 0xFF;     // R
                buf[idx + 1] = (color >> 8) & 0xFF;  // G
                buf[idx + 2] = color & 0xFF;         // B
            }
        }
    }
 
    buf_desc.buf_size = buf_size;
    buf_desc.width = 8;  // Character width
    buf_desc.height = 8; // Character height
    buf_desc.pitch = 8;
 
    err = screen_write(screen, x, y, &buf_desc, buf);
    k_free(buf);
 
    if (err < 0) {
        LOG_ERR("Error writing character to screen");
        return err;
    }
 
    return 0;
}
 
 
/* Function to display a string of characters */
int draw_text(const struct device *screen, uint8_t x, uint8_t y,
              const char* text, uint32_t color)
{
    int err;
    uint8_t curr_x = x;
 
    while (*text) {
        err = draw_char(screen, curr_x, y, *text, color);
        if (err < 0) {
            return err;
        }
        curr_x += 10;  // Character width (8) + spacing (2)
        text++;
    }
    return 0;
}





 
int main(void)
{
    int err;
 
    /* Initialize variables to suitable values (as per screen size) */
    size_t x = 0, y = 0, dy = 0;                        
    size_t w = 80, h = 40;                              
    const struct device *screen;                        
    struct display_capabilities cap;                    
    uint8_t num_pixels = 100;  
    uint8_t num_lines = 25;                                                                            
 
    /* STEP 12 - Obtain the screen node from device tree */
    screen = DEVICE_DT_GET(DT_NODELABEL(ili9340));
    if (!device_is_ready(screen)) {
        LOG_ERR("Device %s not found; Aborting", screen->name);
        return 0;
    }
 
    /* Setting orientation 1 (W=320 H=240) */
    err = display_set_orientation(screen, 1);
    if (err < 0) {
        LOG_ERR("Error %d",err);
        return 0;
    }
   
    /* Setting pixel format 1 (24 bit) */
    err = display_set_pixel_format(screen, 1);
    if (err < 0) {
        LOG_ERR("Error %d",err);
        return 0;
    }
 
    /* Obtain and display screen capabilities */
    display_get_capabilities(screen, &cap);
 
    LOG_INF("Display Sample on %s: Orientation=%d,  Pixel-format=%d,   X-res=%d,   Y-res=%d", \
                            screen->name, cap.current_orientation, cap.current_pixel_format,  \
                            cap.x_resolution, cap.y_resolution);
 
    /* STEP 13 - Observe that we call the previously define functions one-by-one */
    /* Set the background color */
    err = set_background_color(screen, cap);
    if (err < 0) {
        LOG_ERR("Error %d",err);
        return 0;
    }
 
    /* Display some text */
    err = draw_text(screen, 50, 50, "HOW IS YOUR HEADACHE?", 0xFFFFFF);
	err = draw_text(screen, 50, 100, "GOOD", 0xFFFFFF); 
	err = draw_text(screen, 150, 100, "BAD", 0xFFFFFF); // White text
    if (err < 0) {
        LOG_ERR("Error %d", err);
        return 0;
    }
 
    // /* Display a diagonal line (pixel by pixel) */
    // x = 150;
    // y = 0;
    // err = draw_diagonal_line(screen, x, y, num_pixels);
    // if (err < 0) {
    //     LOG_ERR("Error %d",err);
    //     return 0;
    // }
   
    // x = 0;
    // y = 0;
    // err = draw_diagonal_line(screen, x, y, num_pixels);
    // if (err < 0) {
    //     LOG_ERR("Error %d",err);
    //     return 0;
    // }
   
    /* Display a series of lines (1 line at a time) */
    x = 0;
    y = 0;
    dy = 0;
    err = draw_lines(screen, x, y, dy, w, num_lines);
    if (err < 0) {
        LOG_ERR("Error %d",err);
        return 0;
    }
 
    // /* Display a rectangular box */
    // x = 30;
    // y = 130;
    // err = draw_box(screen, x, y, w, h);
    // if (err < 0) {
    //     LOG_ERR("Error %d",err);
    //     return 0;
    // }
 
    return 0;
}