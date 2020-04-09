//
// Created by Sandy on 4/5/2020.
//
#include "bitmap.h"
#include <android/log.h>
#define LOG __android_log_print(ANDROID_LOG_VERBOSE, "ImageProcessingApp",

void init_bitmap_memory(native_bitmap* bitmap, int width, int height)
{
    bitmap->width = width;
    bitmap->height = height;
    unsigned int total_size = width*height;

    bitmap->red = new unsigned char[total_size];
    bitmap->green = new unsigned char[total_size];
    bitmap->blue = new unsigned char[total_size];
}

void set_bitmap_row_from_integers(native_bitmap* bitmap, int index, int* pixels)
{
    unsigned int i = (bitmap->width * index) + bitmap->width - 1;
    unsigned int x;
    for(x = bitmap->width; x--; --i)
    {
        bitmap->red[i] = red(pixels[x]);
        bitmap->green[i] = green(pixels[x]);
        bitmap->blue[i] = blue(pixels[x]);
    }
}
void get_bitmap_row_as_integers(native_bitmap* bitmap, int index, int* pixels)
{
    unsigned int i = (bitmap->width * index) + bitmap->width - 1;
    unsigned int x;
    for(x = bitmap->width; x--; --i)
    {
        pixels[x] = rgb( (int)(*bitmap).red[i], (int)(*bitmap).green[i], (int)(*bitmap).blue[i] );
    }
}

void delete_bitmap(native_bitmap* bitmap)
{
    delete[] bitmap->red;
    delete[] bitmap->green;
    delete[] bitmap->blue;
}

void invert_colors(native_bitmap* bitmap)
{
    for(int i=0; i<bitmap->height; ++i)
        for(int j=0; j<bitmap->width; ++j)
        {
            bitmap->red[(bitmap->width * i)+j] = 255 - bitmap->red[(bitmap->width * i)+j];
            bitmap->green[(bitmap->width * i)+j] = 255 - bitmap->green[(bitmap->width * i)+j];
            bitmap->blue[(bitmap->width * i)+j] = 255 - bitmap->blue[(bitmap->width * i)+j];
        }
}
