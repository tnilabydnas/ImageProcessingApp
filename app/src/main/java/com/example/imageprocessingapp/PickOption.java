package com.example.imageprocessingapp;

import androidx.appcompat.app.AppCompatActivity;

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
        String[] someColors = new String[] { "Invert colors", "Do nothing"};
        ArrayList<String> colorArrayList = new ArrayList<String>();
        colorArrayList.addAll( Arrays.asList(someColors) );
        
        ArrayAdapter<String> listAdapter1 = new ArrayAdapter<String>(this, R.layout.simple_list_row,
                colorArrayList);

        listView1.setAdapter(listAdapter1);

        listView1.setOnItemClickListener(new AdapterView.OnItemClickListener() {
            @Override
            public void onItemClick(AdapterView<?> parent, View view, int position
                    , long id) {

                Intent intent = new Intent();
                intent.putExtra("optionChosen", position);
                setResult(RESULT_OK, intent);
                finish();
            }
        });
    }
}
