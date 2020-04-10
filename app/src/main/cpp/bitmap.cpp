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

    bitmap->red = new uint8_t[total_size];
    bitmap->green = new uint8_t[total_size];
    bitmap->blue = new uint8_t[total_size];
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

static void split_work_between_threads(native_bitmap* bitmap, int number_of_threads, void (*function_to_apply)(native_bitmap*,int,int))
{
    std::thread threads[number_of_threads];

    int startAt = 0;
    int endAt = (int)(bitmap->height / number_of_threads);
    for(int i=0; i<number_of_threads - 1; ++i)
    {
        threads[i] = std::thread(function_to_apply,bitmap, startAt, endAt);
        startAt = endAt;
        endAt += (int)(bitmap->height / number_of_threads);
    }
    threads[number_of_threads - 1] = std::thread(function_to_apply,bitmap, startAt, bitmap->height);

    for(int i=0;i<number_of_threads;++i)
        threads[i].join();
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

static void black_or_white_split_work(native_bitmap* bitmap, int start, int end)
{
    for(int i = start; i<end; ++i)
    {
        int offset = bitmap->width * i;
        int cap = offset + bitmap->width;
        for(int j = offset; j<cap; ++j)
        {
            int brightness = (int)(0.2126*bitmap->red[j] + 0.7152*bitmap->green[j] + 0.0722*bitmap->blue[j]);
            bitmap->red[j] = bitmap->green[j] = bitmap->blue[j] = brightness > 100 ? 255 : 0;
        }
    }
}

static void greyscale_split_work(native_bitmap* bitmap, int start, int end)
{
    for(int i=start; i<end; ++i)
    {
        int offset = bitmap->width * i;
        int cap = offset + bitmap->width;
        for(int j = offset; j<cap; ++j)
        {
            int value_of_grey = (int)( (bitmap->red[j] + bitmap->green[j] + bitmap->blue[j])/3 );
            bitmap->red[j] = value_of_grey;
            bitmap->green[j] = value_of_grey;
            bitmap->blue[j] = value_of_grey;
        }
    }
}

void invert_colors(native_bitmap* bitmap, int number_of_cores)
{
    split_work_between_threads(bitmap, number_of_cores*2, invert_colors_split_work);
}

void greyscale(native_bitmap* bitmap, int number_of_cores)
{
    split_work_between_threads(bitmap, number_of_cores*2, greyscale_split_work);
}

void black_or_white(native_bitmap* bitmap, int number_of_cores)
{
    split_work_between_threads(bitmap, number_of_cores*2, black_or_white_split_work);
}
