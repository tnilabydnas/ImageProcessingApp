//
// Created by Sandy on 4/5/2020.
//

#ifndef IMAGEPROCESSINGAPP_BITMAP_H
#define IMAGEPROCESSINGAPP_BITMAP_H

struct native_bitmap
{
    unsigned int width;
    unsigned int height;
    unsigned int red_width;
    unsigned int red_height;
    unsigned int green_width;
    unsigned int green_height;
    unsigned int blue_width;
    unsigned int blue_height;
    unsigned char* red;
    unsigned char* green;
    unsigned char* blue;
};

void init_bitmap_memory(native_bitmap*, int, int);
void set_bitmap_row_from_integers(native_bitmap*, int, int*);
void get_bitmap_row_as_integers(native_bitmap*, int, int*);
void delete_bitmap(native_bitmap*);

inline unsigned char red(int pixel) { return (unsigned char)((pixel >> 16) & 0xFF); }
inline unsigned char green(int pixel) { return (unsigned char)((pixel >> 8) & 0xFF); }
inline unsigned char blue(int pixel) { return (unsigned char)(pixel & 0xFF); }
inline int rgb(int red, int green, int blue) { return (0xFF << 24) | (red << 16) | (green << 8) | blue; }


#endif //IMAGEPROCESSINGAPP_BITMAP_H
