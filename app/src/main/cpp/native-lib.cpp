#include <jni.h>
#include "bitmap.h"
#include "bitmap.cpp"
#include <string>

static native_bitmap bitmap;
static unsigned int number_of_cores;

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1init_1bitmap(JNIEnv *env, jobject thiz, jint width, jint height, jint numberOfCores)
{
    init_bitmap_memory(&bitmap,width,height);
    number_of_cores = numberOfCores;
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1set_1bitmap_1row(JNIEnv *env, jobject thiz, jint index, jintArray pixels)
{
    int c_pixels[bitmap.width];
    env->GetIntArrayRegion(pixels, 0, bitmap.width, c_pixels);
    set_bitmap_row_from_integers(&bitmap, index , c_pixels);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1get_1bitmap_1row(JNIEnv *env, jobject thiz, jint index, jintArray pixels)
{
    int c_pixels[bitmap.width];
    get_bitmap_row_as_integers(&bitmap, index, c_pixels);
    env->SetIntArrayRegion(pixels, 0, bitmap.width, c_pixels);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1destroy_1bitmap(JNIEnv *env, jobject thiz)
{
    delete_bitmap(&bitmap);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1invert_1colors(JNIEnv *env, jobject thiz)
{
    invert_colors(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1greyscale(JNIEnv *env, jobject thiz)
{
    greyscale(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1black_1or_1white(JNIEnv *env, jobject thiz)
{
    black_or_white(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1edge_1detection(JNIEnv *env, jobject thiz)
{
    edge_detection(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1sharpen_1filter(JNIEnv *env, jobject thiz)
{
    sharpen_filter(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1gaussian_1blur(JNIEnv *env, jobject thiz)
{
    gaussian_blur(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1enlighten_1filter(JNIEnv *env, jobject thiz)
{
    enlighten_filter(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1increase_1contrast(JNIEnv *env, jobject thiz)
{
    increase_contrast(&bitmap, number_of_cores);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_imageprocessingapp_MainActivity_native_1decrease_1contrast(JNIEnv *env,  jobject thiz)
{
    decrease_contrast(&bitmap, number_of_cores);
}