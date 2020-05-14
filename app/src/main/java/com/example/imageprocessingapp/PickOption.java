package com.example.imageprocessingapp;

import androidx.appcompat.app.AppCompatActivity;

import android.app.ProgressDialog;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.ListView;
import android.widget.TextView;

import java.util.ArrayList;
import java.util.Arrays;

public class PickOption extends AppCompatActivity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_pick_option);

        setTitle("Choose an option");

        ListView listView1 = findViewById(R.id.optionsListView);
        String[] someOptions = new String[] { "+ Contrast", "- Contrast", "Invert colors", "Greyscale", "Black or white", "Enlighten", "Sharpen", "Gaussian Blur", "Edge detection"};
        ArrayList<String> optionArrayList = new ArrayList<String>();
        optionArrayList.addAll( Arrays.asList(someOptions) );
        
        ArrayAdapter<String> listAdapter1 = new ArrayAdapter<String>(this, R.layout.simple_list_row,
                optionArrayList);

        listView1.setAdapter(listAdapter1);

        listView1.setOnItemClickListener(new AdapterView.OnItemClickListener() {
            @Override
            public void onItemClick(AdapterView<?> parent, View view, int position
                    , long id) {
                ProgressDialog progressDialog = new ProgressDialog(PickOption.this);
                progressDialog.show();
                progressDialog.setContentView(R.layout.progress_dialog);
                progressDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);

                Intent intent = new Intent();
                intent.putExtra("optionChosen", position);
                setResult(RESULT_OK, intent);
                finish();
            }
        });
    }
}
