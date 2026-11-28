// vectors learnt from "https://www.geeksforgeeks.org/cpp/vector-in-cpp-stl/"

// learned file and word parser from "https://www.geeksforgeeks.org/dsa/cpp-program-read-file-word-word/" 
// and then edited it with adding my custom if else statements

// // https://jeromem.dev/Notes/Raylib+3D+rendering
// // learned to draw a cube

#include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include "raylib.h"
using namespace std;

int main(){
    fstream file;
    string word, t, q, filename;

    filename = "Demogorgon.obj"; // filename = "Demogorgon.obj";
    // https://prod-cdn.artec3d.com/content-hub-3dmodels/demogorgon.zip?VersionId=OwM.2TqG2b9XllhxxMLMY56Eh.OoTShH
    file.open(filename.c_str());

    vector<float> v; // vector stores double as the numbers are in decimals
    vector<int> f; // for this int works because it doesnt have decimals
    int mode = 0;

    while (file >> word){

        if (word.empty() || word[0] == '#' || word == "vt" || word == "mtllib" || word == "o" || word == "usemtl") {
            string line;
            getline(file, line);
            continue;
        }

        else if (word == "v"){
            // cout << "I found a vertex" << "\n";
            mode = 0;
        }
        
        else if (word != "v" && word != "f" && mode == 0){
            // v.push_back(std::stof(word)*10);

            float magnification = 10.0f;
            if (filename == "Demogorgon.obj") magnification = 0.01f;

            try {
                v.push_back(std::stof(word)*magnification); // change here to magnify
            } 
            catch (const std::invalid_argument&) {
                cerr << "Bad float word: " << word << "\n";
                return 1;
            }
        }

        else if (word == "f"){
            // cout << "I found a face" << "\n";
            mode = 1;
        }

        else{
            // read the string, keep only the string part before the /
            f.push_back(std::stoi(word)-1);
        }

        // cout << word << "\n";
    }

    // Just for displaying all word by word in spearate lines!!!
    // cout << "vertex_coords: ";
    // for (int x=0; x<v.size(); x++){
    //     cout << v[x] << ",";
    // }

    // cout << "face_coords: ";
    // for (int x=0; x<f.size(); x++){
    // cout << f[x] << ",";
    // }

    // only for printing formatedly

    // cout << "\n";
    // for (int x=0; x<(v.size()/3); x++){
    //     cout << "v" << x << " : " << "x = " << v[(x*3)+0] << "," << "y = " << v[(x*3)+1] << "," << "z = " << v[(x*3)+2] << "\n";
    // }

    // cout << "\n";
    // for (int x=0; x<(f.size()/3); x++){
    //     cout << "f" << x << " : " << "Connect vertex " << f[(x*3)+0] << " to " << f[(x*3)+1] << " to " << f[(x*3)+2] << "\n";
    // }


    InitWindow(1280, 720, "My Object");
    SetTargetFPS(60);

    Camera3D camera = {
        .position   = { 3.0f, 3.0f, 3.0f },
        .target     = { 0.0f, 0.25f, 0.0f },
        .up         = { 0.0f, 1.0f, 0.0f },
        .fovy       = 45.0f,
        .projection = CAMERA_PERSPECTIVE,
    };

    while (!WindowShouldClose()) {
        UpdateCamera(&camera, CAMERA_ORBITAL);

        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera);

                DrawGrid(10, 1.0f);
                

                // simply plot points to form a point cloud !!
                for (size_t i = 0; i < v.size() / 3; i++) {
                    Vector3 pt = { v[i * 3 + 0],  v[i * 3 + 1],  v[i * 3 + 2] }; // extracting from 1D array
                    // DrawCube(pt, 0.0001f, 0.0001f, 0.0001f, RED);
                    // DrawSphere(pt, 0.1f, RED);
                }

                // simply draw lines using the info from the faces !!
                for (size_t i = 0; i < f.size() / 3; i++) {

                    int idx0 = f[i * 3 + 0]; 
                    int idx1 = f[i * 3 + 1];
                    int idx2 = f[i * 3 + 2];

                    Vector3 p0 = { v[idx0 * 3 + 0],  v[idx0 * 3 + 1],  v[idx0 * 3 + 2]};
                    Vector3 p1 = { v[idx1 * 3 + 0],  v[idx1 * 3 + 1],  v[idx1 * 3 + 2]};  // extracting from 1D array
                    Vector3 p2 = { v[idx2 * 3 + 0],  v[idx2 * 3 + 1],  v[idx2 * 3 + 2]};

                    DrawLine3D(p0, p1, RED);
                    DrawLine3D(p1, p2, RED);
                    DrawLine3D(p2, p0, RED);
                }

            EndMode3D();
            DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
