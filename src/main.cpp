#include "pch.h"
#include <iostream>
using namespace std;
#include "Header.h"


int main() {
    //filename
    char filename[500];
    cout << "Enter file name::: ";

    cin.getline(filename, 500);
    int s = getlen(filename) + 1;
    char* na = new char[s];
    copystr(filename, na, s);

    //const char* filename = "dancingsatelite.txt";


    cout << "Bhatti Satellite Visualization Terminal" << endl;
    cout << "SUPARCO Ground Ops - Reimplementation " << endl;
    cout << "Loading: " << filename << endl;

    //reading the data file
    Ver3* anchors = nullptr;
    int   anchor_count = 0;
    int (*link_pairs)[2] = nullptr;
    int   link_count = 0;

    if (!read_file(filename, anchors, anchor_count, link_pairs, link_count)) {
        return 1;
    }

    cout << "Loaded " << anchor_count << " anchors, " << link_count << " links" << endl;
    cout << "Starting visualization..." << endl;

    //small pause
    for (int i = 0; i < 100000000; i++) {
        int x = i;
        x++;
    }

    //allocating rotated points array
    Ver3* rotated = new Ver3[anchor_count];

    //Screen buffer
    static char screen[scr_y][scr_x + 1];

    //Clearing terminal
    cout << "\033[2J\033[H";

    //Rotation angles ──
    float angle_y = 0.0f; //horizontal spin
    float angle_x = 0.3f; //tilt

    // ── Main render loop
    while (true) {

        clear_screen_buffer(screen);
        //rotate all anchor points
        for (int i = 0; i < anchor_count; i++) {
            Ver3 p = anchors[i];
            p = rotate_y(p, angle_y);
            p = rotate_x(p, angle_x);
            rotated[i] = p;
        }

        //for each link projecting both endpoints and draw a line
        for (int i = 0; i < link_count; i++) {
            int a = link_pairs[i][0];
            int b = link_pairs[i][1];

            if (a < 0 || a >= anchor_count)
                continue;
            if (b < 0 || b >= anchor_count)
                continue;


            int ax, ay;
            float ad;
            bool a_ok = project(rotated[a], ax, ay, ad);


            int bx, by;
            float bd;
            bool b_ok = project(rotated[b], bx, by, bd);


            if (a_ok || b_ok) {
                bresenham_line(screen, ax, ay, ad, bx, by, bd);
            }
        }

        print_screen_buffer(screen);

        //updating angles
        angle_y += speed;
        angle_x += speed * 0.4f; // slower tilt creates the "dancing" wobble

        // Keep angles in range to prevent float precision loss over time
        if (angle_y > 2.0f * PI) angle_y -= 2.0f * PI;
        if (angle_x > 2.0f * PI) angle_x -= 2.0f * PI;


        wait(FRAME_DELAY);
    }
    delete[] anchors;
    delete[] rotated;
    delete[] link_pairs;

    return 0;
}
