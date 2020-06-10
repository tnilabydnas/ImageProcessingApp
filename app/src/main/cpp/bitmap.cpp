//
// Created by Sandy on 4/5/2020.
//
#include "bitmap.h"
#include <android/log.h>
#include <thread>

#define LOG __android_log_print(ANDROID_LOG_DEBUG, "ImageProcessingApp",
static const float kernel_edge_detection_matrix[] = {-1.f,-1.f,-1.f,-1.f,8.f,-1.f,-1.f,-1.f,-1.f};
static const float kernel_sharpen_filter[] ={0.f,-1.f,0.f,-1.f,5.f,-1.f,0.f,-1.f,0.f};
static const float kernel_gaussian_blur_matrix[] = {0.0625f,0.125f,0.0625f,0.125f,0.25f,0.125f,0.0625f,0.125f,0.0625f};
static const float enlightening_filter[]={0.412453f,0.35758f,0.180423f,0.212671f,0.71516f,0.072169f,0.019334f,0.119193f,0.950227f};
static const float emboss_kernel[] = {-2.f,-1.f,0.f,-1.f,1.f,1.f,0.f,1.f,2.f};
static const float top_sobel_kernel[] = {1.f,2.f,1.f,0.f,0.f,0.f,-1.f,-2.f,-1.f};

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
    int i = (bitmap->width * index) + bitmap->width - 1;
    int x;
    for(x = bitmap->width; x--; --i)
    {
        bitmap->red[i] = red(pixels[x]);
        bitmap->green[i] = green(pixels[x]);
        bitmap->blue[i] = blue(pixels[x]);
    }
}
void get_bitmap_row_as_integers(native_bitmap* bitmap, int index, int* pixels)
{
    int i = (bitmap->width * index) + bitmap->width - 1;
    int x;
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

static void increase_brightness_split_work(native_bitmap* bitmap, int start, int end)
{
    for(int i=start; i<end; ++i)
    {
        int offset = bitmap->width * i;
        int cap = offset + bitmap->width;
        for(int j = offset; j<cap; ++j)
        {
            bitmap->red[j] = bitmap->red[j] >= 222 ? 255 : bitmap->red[j] * 1.15;
            bitmap->green[j] = bitmap->green[j] >= 222 ? 255 : bitmap->green[j] * 1.15;
            bitmap->blue[j] = bitmap->blue[j] >= 222 ? 255 : bitmap->blue[j] * 1.15;
        }
    }
}

static void decrease_brightness_split_work(native_bitmap* bitmap, int start, int end)
{
    for(int i=start; i<end; ++i)
    {
        int offset = bitmap->width * i;
        int cap = offset + bitmap->width;
        for(int j = offset; j<cap; ++j)
        {
            bitmap->red[j] *= 0.85;
            bitmap->green[j] *= 0.85;
            bitmap->blue[j] *= 0.85;
        }
    }
}

static void kernel_3x3_split_work(native_bitmap* bitmap, native_bitmap* result_bitmap, int Start, int End, const float* filter_values)
{
    const float min_value = 0.f;
    const float max_value = 255.f;
    int offset = Start * bitmap->width;
    for(int i=Start; i<End; ++i)
    {
        int cap = offset + bitmap->width - 1;
        for(int j = offset + 1; j<cap; ++j)
        {
            float red_value = min_value;
            float green_value = min_value;
            float blue_value = min_value;
            int start = j - bitmap->width - 1;

            for(int ii = 0; ii<9; ii+=3)
            {
                red_value +=
                    filter_values[ii] * bitmap->red[start] +
                    filter_values[ii + 1] * bitmap->red[start + 1] +
                    filter_values[ii + 2] * bitmap->red[start + 2];

                green_value +=
                        filter_values[ii] * bitmap->green[start] +
                        filter_values[ii + 1] * bitmap->green[start + 1] +
                        filter_values[ii + 2] * bitmap->green[start + 2];

                blue_value +=
                        filter_values[ii] * bitmap->blue[start] +
                        filter_values[ii + 1] * bitmap->blue[start + 1] +
                        filter_values[ii + 2] * bitmap->blue[start + 2];

                start += bitmap->width;
            }

            result_bitmap->red[j] = red_value <= min_value ? 0 : red_value >= max_value ? 255 : static_cast<int>(red_value);
            result_bitmap->green[j] = green_value <= min_value ? 0 : green_value >= max_value ? 255 : static_cast<int>(green_value);
            result_bitmap->blue[j] = blue_value <= min_value ? 0 : blue_value >= max_value ? 255 : static_cast<int>(blue_value);
        }
        offset += bitmap->width;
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

void increase_brightness(native_bitmap* bitmap, int num_of_cores)
{
    split_work_between_threads(bitmap, num_of_cores * 4, increase_brightness_split_work);
}

void decrease_brightness(native_bitmap* bitmap, int num_of_cores)
{
    split_work_between_threads(bitmap, num_of_cores * 4, decrease_brightness_split_work);
}

void apply_3x3_kernel(native_bitmap* bitmap, int number_of_threads, const float* filter_values)
{
    native_bitmap* result_bitmap = new native_bitmap;
    init_bitmap_memory(result_bitmap,bitmap->width, bitmap->height);

//Set the edges
    int last_row = (bitmap->height - 1) * bitmap->width;
    for(int i=0;i<bitmap->width; ++i)
    {
        result_bitmap->red[i] = result_bitmap->red[last_row + i] = 0;
        result_bitmap->green[i] = result_bitmap->green[last_row + i] = 0;
        result_bitmap->blue[i] = result_bitmap->blue[last_row + i] = 0;
    }

    for(int i=0;i<bitmap->height;++i)
    {
        int offset = i*bitmap->width;
        result_bitmap->red[offset] = result_bitmap->red[offset + bitmap->width - 1] = 0;
        result_bitmap->green[offset] = result_bitmap->green[offset + bitmap->width - 1] = 0;
        result_bitmap->blue[offset] = result_bitmap->blue[offset + bitmap->width - 1] = 0;
    }
//----------------

    std::thread threads[number_of_threads];
    int incrementer = bitmap->height/number_of_threads;
    int workStart = 1;
    int workEnd = incrementer;
    for(int i=0; i<number_of_threads - 1; ++i)
    {
        threads[i] = std::thread(kernel_3x3_split_work, bitmap, result_bitmap, workStart, workEnd, filter_values);
        workStart = workEnd;
        workEnd += incrementer;
    }
    threads[number_of_threads - 1] = std::thread(kernel_3x3_split_work, bitmap, result_bitmap, workStart, bitmap->height - 1, filter_values);

    for(int i=0;i<number_of_threads;++i)
        threads[i].join();

    memcpy(bitmap->red, result_bitmap->red, bitmap->width * bitmap->height);
    memcpy(bitmap->green, result_bitmap->green, bitmap->width * bitmap->height);
    memcpy(bitmap->blue, result_bitmap->blue, bitmap->width * bitmap->height);
    delete_bitmap(result_bitmap);
    delete result_bitmap;
}

void edge_detection(native_bitmap* bitmap, int number_of_cores)
{
    apply_3x3_kernel(bitmap,number_of_cores * 8, kernel_edge_detection_matrix);
}

void sharpen_filter(native_bitmap* bitmap, int number_of_cores)
{
    apply_3x3_kernel(bitmap, number_of_cores * 8, kernel_sharpen_filter);
}

void gaussian_blur(native_bitmap* bitmap, int number_of_cores)
{
    apply_3x3_kernel(bitmap, number_of_cores * 8, kernel_gaussian_blur_matrix);
}

void enlighten_filter(native_bitmap* bitmap, int number_of_cores)
{
    apply_3x3_kernel(bitmap, number_of_cores * 8, enlightening_filter);
}

void emboss_filter(native_bitmap* bitmap, int number_of_cores)
{
    apply_3x3_kernel(bitmap, number_of_cores * 8, emboss_kernel);
}

void sobel_filter(native_bitmap* bitmap, int num_of_cores)
{
    apply_3x3_kernel(bitmap, num_of_cores * 8, top_sobel_kernel);
}