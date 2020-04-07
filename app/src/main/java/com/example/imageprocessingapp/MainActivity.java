package com.example.imageprocessingapp;

import androidx.annotation.Nullable;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.app.ActivityCompat;
import androidx.core.content.ContextCompat;

import android.Manifest;
import android.annotation.SuppressLint;
import android.content.ContentResolver;
import android.content.Context;
import android.content.ContextWrapper;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageManager;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.drawable.Drawable;
import android.net.Uri;
import android.os.Bundle;
import android.os.Environment;
import android.provider.MediaStore;
import android.view.View;
import android.widget.Button;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.Toast;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.concurrent.Executors;
import java.util.concurrent.ThreadPoolExecutor;

public class MainActivity extends AppCompatActivity {

    private int READ_STORAGE_PERMISSION = 1;
    private int WRITE_STORAGE_PERMISSION = 2;
    private int PICK_IMAGE_REQUEST = 3;
    private Bitmap currentlyVisibleBitmap;
    private Bitmap undoBitmap = null;
    private Drawable initialLoadButton;

    static {
        System.loadLibrary("native-lib");
    }

    @SuppressLint("SourceLockedOrientationActivity")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        setRequestedOrientation (ActivityInfo.SCREEN_ORIENTATION_PORTRAIT);
        askForPermissions();

        ImageView imageView = findViewById(R.id.loadedImage);
        imageView.setImageResource(R.drawable.startup);

        Button loadImage = findViewById(R.id.loadImageButton);
        initialLoadButton = loadImage.getBackground();
        loadImage.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                loadImage();
            }
        });
        int orange = Color.rgb(255, 165, 0);
        loadImage.setBackgroundColor(orange);


        Button processImage = findViewById(R.id.processImageButton);
        processImage.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                processImage();
            }
        });

        Button saveImage = findViewById(R.id.saveImageButton);
        saveImage.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                saveImage();
            }
        });

        Button undoButton = findViewById(R.id.undoButton);
        undoButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                undoProcessing();
            }
        });
    }

    private void askForPermissions() {
        if(ContextCompat.checkSelfPermission(this, Manifest.permission.READ_EXTERNAL_STORAGE) != PackageManager.PERMISSION_GRANTED) {
            ActivityCompat.requestPermissions(this, new String[] {Manifest.permission.READ_EXTERNAL_STORAGE}, READ_STORAGE_PERMISSION);
        }
        if(ContextCompat.checkSelfPermission(this, Manifest.permission.WRITE_EXTERNAL_STORAGE) != PackageManager.PERMISSION_GRANTED) {
            ActivityCompat.requestPermissions(this, new String[] {Manifest.permission.WRITE_EXTERNAL_STORAGE}, WRITE_STORAGE_PERMISSION);
        }
    }

    private void loadImage() {
        Intent intent = new Intent();
        intent.setType("image/*");
        intent.setAction(Intent.ACTION_GET_CONTENT);
        startActivityForResult(Intent.createChooser(intent, "Select Picture"), PICK_IMAGE_REQUEST);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, @Nullable Intent data) {
        super.onActivityResult(requestCode, resultCode, data);

        if (requestCode == PICK_IMAGE_REQUEST && resultCode == RESULT_OK && data != null && data.getData() != null) {

            Uri uri = data.getData();

            try {
                Bitmap bitmap = MediaStore.Images.Media.getBitmap(getContentResolver(), uri);

                currentlyVisibleBitmap = bitmap.copy(bitmap.getConfig(),false);
                ImageView imageView = findViewById(R.id.loadedImage);
                imageView.setImageBitmap(bitmap);
                if(initialLoadButton != null) {
                    Button button = findViewById(R.id.loadImageButton);
                    button.setBackground(initialLoadButton);
                    initialLoadButton = null;
                }
            } catch (IOException e) {
                e.printStackTrace();
            }
        }
    }

    private void processImage() {
        if(currentlyVisibleBitmap != null) {
            undoBitmap = currentlyVisibleBitmap.copy(currentlyVisibleBitmap.getConfig(), true);
            native_init_bitmap(currentlyVisibleBitmap.getWidth(), currentlyVisibleBitmap.getHeight());

            long startTime = System.nanoTime();
            sendBitmapToNative();
            getBitmapFromNative();
            long endTime = System.nanoTime();
            long totalTime = endTime - startTime;
            System.out.print("TIME:");
            System.out.println(totalTime / 1000000);

            native_destroy_bitmap();

            ImageView imageView = findViewById(R.id.loadedImage);
            imageView.setImageBitmap(currentlyVisibleBitmap);
        }
        else
            Toast.makeText(getApplicationContext(),"Load an image!",Toast.LENGTH_SHORT).show();
    }

    private void saveImage() {
        if(currentlyVisibleBitmap != null) {
            Bitmap imageToSave = currentlyVisibleBitmap.copy(currentlyVisibleBitmap.getConfig(), true);
            MediaStore.Images.Media.insertImage(getContentResolver(), imageToSave, "", "Created by ImageProcessingApp");
            imageToSave.recycle();
            Toast.makeText(getApplicationContext(), "Saved to Pictures!", Toast.LENGTH_SHORT).show();
        }
        else
            Toast.makeText(getApplicationContext(),"Save failed for some reason!",Toast.LENGTH_SHORT).show();
        //OR?
//        ContextWrapper wrapper = new ContextWrapper(getApplicationContext());
//        File file = wrapper.getDir("imageDir", Context.MODE_PRIVATE);
//        file = new File(file, "UniqueFileName"+".jpg");
//        try {
//            OutputStream stream = new FileOutputStream(file);
//            currentlyVisibleBitmap.compress(Bitmap.CompressFormat.JPEG,100,stream);
//            stream.flush();
//            stream.close();
//            Uri savedImageURI = Uri.parse(file.getAbsolutePath());
//            Toast.makeText(getApplicationContext(),"SAVED to "+savedImageURI.toString(),Toast.LENGTH_LONG).show();
//        } catch (IOException e)
//        {
//            e.printStackTrace();
//            Toast.makeText(getApplicationContext(),"Not SAVED",Toast.LENGTH_SHORT).show();
//        }
    }

    private void undoProcessing() {
        if(undoBitmap != null) {
            currentlyVisibleBitmap = undoBitmap;
            undoBitmap = null;

            ImageView imageView = findViewById(R.id.loadedImage);
            imageView.setImageBitmap(currentlyVisibleBitmap);
        }
        else {
            Toast.makeText(getApplicationContext(),"Can't UNDO",Toast.LENGTH_SHORT).show();
        }
    }

    private class SendRowToNative implements Runnable {
        private int index;

        public SendRowToNative(int i) {
            index = i;
        }

        public void run() {
            int width = currentlyVisibleBitmap.getWidth();
            int[] pixels = new int[width];
            currentlyVisibleBitmap.getPixels(pixels, 0, width, 0, index, width, 1);
            native_set_bitmap_row(index, pixels);
        }
    }
    private void sendBitmapToNative() {
        int height = currentlyVisibleBitmap.getHeight();
        ThreadPoolExecutor executor = (ThreadPoolExecutor) Executors.newCachedThreadPool();
        for (int i = 0; i < height; ++i) {
            SendRowToNative sendRowToNative = new SendRowToNative(i);
            executor.execute(sendRowToNative);
        }
        executor.shutdown();
    }
    private class GetRowFromNative implements Runnable {
        private int index;
        public int[] pixels;

        public GetRowFromNative(int i) {
            index = i;
        }

        public void run() {
            int width = currentlyVisibleBitmap.getWidth();
            pixels = new int[width];
            native_get_bitmap_row(index, pixels);
        }
    }

    private void getBitmapFromNative() {
        int width = currentlyVisibleBitmap.getWidth();
        int height = currentlyVisibleBitmap.getHeight();
        Bitmap bitmap = Bitmap.createBitmap(width,height, currentlyVisibleBitmap.getConfig());
        ThreadPoolExecutor executor = (ThreadPoolExecutor) Executors.newCachedThreadPool();
        ArrayList<GetRowFromNative> array = new ArrayList<>();
        for (int i=0; i<height; ++i) {
            GetRowFromNative getRowFromNative = new GetRowFromNative(i);
            array.add(getRowFromNative);
            executor.execute(getRowFromNative);
        }
        executor.shutdown();
        for (int i=0; i<height; ++i) {
            bitmap.setPixels(array.get(i).pixels,0,width,0,i,width,1);
        }
        currentlyVisibleBitmap = bitmap;
    }

    private native void native_init_bitmap(int width, int height);
    private native void native_set_bitmap_row(int i, int[] pixels);
    private native void native_get_bitmap_row(int i, int[] pixels);
    private native void native_destroy_bitmap();
}
