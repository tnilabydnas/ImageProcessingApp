//
// Created by Sandy on 4/5/2020.
//

#ifndef IMAGEPROCESSINGAPP_BITMAP_H
#define IMAGEPROCESSINGAPP_BITMAP_H

#include <cstdint>

struct native_bitmap
{
    int width;
    int height;

    uint8_t* red;
    uint8_t* green;
    uint8_t* blue;
};

void init_bitmap_memory(native_bitmap*, int, int);
void set_bitmap_row_from_integers(native_bitmap*, int, int*);
void get_bitmap_row_as_integers(native_bitmap*, int, int*);
void delete_bitmap(native_bitmap*);

void invert_colors(native_bitmap*, int);
void greyscale(native_bitmap*, int);
void black_or_white(native_bitmap*, int);
void edge_detection(native_bitmap*, int);
void sharpen_filter(native_bitmap*, int);
void gaussian_blur(native_bitmap*, int);
void enlighten_filter(native_bitmap*, int);
void increase_brightness(native_bitmap*, int);
void decrease_brightness(native_bitmap*, int);
void emboss_filter(native_bitmap*, int);
void sobel_filter(native_bitmap*, int);

inline uint8_t red(int pixel) { return (pixel >> 16) & 0xFF; }
inline uint8_t green(int pixel) { return (pixel >> 8) & 0xFF; }
inline uint8_t blue(int pixel) { return pixel & 0xFF; }
inline int rgb(int red, int green, int blue) { return (0xFF << 24) | (red << 16) | (green << 8) | blue; }


#endif //IMAGEPROCESSINGAPP_BITMAP_H
