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

public class MainActivity extends AppCompatActivity {

    private int READ_STORAGE_PERMISSION = 1;
    private int WRITE_STORAGE_PERMISSION = 2;
    private int PICK_IMAGE_REQUEST = 3;
    private Bitmap currentlyVisibleBitmap;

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

        Button loadImage = findViewById(R.id.loadImageButton);
        loadImage.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                loadImage();
            }
        });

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

                currentlyVisibleBitmap = bitmap;
                ImageView imageView = findViewById(R.id.loadedImage);
                imageView.setImageBitmap(bitmap);
            } catch (IOException e) {
                e.printStackTrace();
            }
        }
    }

    private void processImage() {
        Toast.makeText(getApplicationContext(),"Not yet implemeted!",Toast.LENGTH_SHORT).show();
    }

    private void saveImage() {
        MediaStore.Images.Media.insertImage(getContentResolver(),currentlyVisibleBitmap,"asd","asd");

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

    public native String stringFromJNI();
}
