//
// Created by Sandy on 4/5/2020.
//
#include "bitmap.h"
#include <android/log.h>
#include <thread>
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

static void invert_colors_split_work(native_bitmap* bitmap, int start, int end)
{
    for(int i = start; i<end; ++i)
    {
        int offset = bitmap->width * i;
        int cap = offset + bitmap->width;
        for(int j = offset; j<cap; ++j)
        {
            bitmap->red[j] = 255 - bitmap->red[j];
            bitmap->green[j] = 255 - bitmap->green[j];
            bitmap->blue[j] = 255 - bitmap->blue[j];
        }
    }
}

void invert_colors(native_bitmap* bitmap, int number_of_cores)
{
    
    std::thread threads[number_of_cores];

    int startAt = 0;
    int endAt = (int)(bitmap->height / number_of_cores);
    for(int i=0; i<number_of_cores - 1; ++i)
    {
        threads[i] = std::thread(invert_colors_split_work,bitmap, startAt, endAt);
        startAt = endAt;
        endAt += (int)(bitmap->height / number_of_cores);
    }
    if(number_of_cores > 1)
        threads[number_of_cores - 1] = std::thread(invert_colors_split_work,bitmap, startAt, bitmap->height);

    for(int i=0;i<number_of_cores;++i)
        threads[i].join();
}
