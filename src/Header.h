#pragma once
#include <iostream>
#include <fstream>

using namespace std;

//screen size
const int scr_x =40; //(was supposed to be 170x170 but wasn't working on my terminal)
const int scr_y = 40;

const float camera_dis = 3.0f;
const float angle = 30.0f;
const float speed = 0.08f;
const int FRAME_DELAY = 50000;
const char dep_char[] = "@#.";
const int dchar_len = 4; 

//implementing sin and cos using Taylor series expansion
//sin(x) = x - x^3/6 + x^5/120 - x^7/5040 + x^9/362880
//cos(x) = 1 - x^2/2 + x^4/24 - x^6/720 + x^8/40320
const float PI = 3.14159265358979f;


//normalize angle toa smaller range for Taylor series accuracy cuz taylor series is most accurate near zero
inline float normalize_angle(float x) {
    while (x > PI) x -= 2.0f * PI;
    while (x < -PI) x += 2.0f * PI;
    return x;
}


inline float get_sin(float x) {
    x = normalize_angle(x);
    float x2 = x * x;
    float x3 = x2 * x;
    float x5 = x3 * x2;
    float x7 = x5 * x2;
    float x9 = x7 * x2;
    return x - x3 / 6.0f + x5 / 120.0f - x7 / 5040.0f + x9 / 362880.0f;      //taylor seriess for sin
}

inline float get_cos(float x) {
    x = normalize_angle(x);
    float x2 = x * x;
    float x4 = x2 * x2;
    float x6 = x4 * x2;
    float x8 = x6 * x2;
    return 1.0f - x2 / 2.0f + x4 / 24.0f - x6 / 720.0f + x8 / 40320.0f;     //taylor series for cos
}

//skipping characters in the file until we find the target
inline void skip_until_char(std::ifstream& f, char target) {
    char c;
    while (f.get(c) && c != target);
}


//3D point 
struct Ver3 {
    float x;
    float y;
    float z;
};

//2D screen point (integer pixel coords
struct Ver2 {
    int x;
    int y;
};


//reading file
inline bool read_file(const char* filename, Ver3*& anchors, int& anchor_count, int(*&link_pairs)[2], int& link_count) {
    ifstream f(filename);
    if (!f.is_open()) {
        cout << "ERROR: Cannot open file: " << filename << "\n";
        return false;
    }

    //finding anchor count
    anchor_count = 0;
    link_count = 0;

    //scaning file for keywords
    char buf[32];
    int buf_i = 0;
    char c;
    f.seekg(0); //back to start

    while (f.get(c)) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
            if (buf_i < 31) {
                buf[buf_i] = c;
                buf_i++;
            }
        }
        else {
            buf[buf_i] = '\0';
            buf_i = 0;

            //checking if buffer matches anchor_count

            const char* target = "anchor_count";
            int match = 1;
            for (int i = 0; target[i] != '\0'; i++) {
                if (buf[i] != target[i]) {
                    match = 0;
                    break;
                }
            }

            if (match && buf[12] == '\0') {
                //location for the buffer count found
                skip_until_char(f, '=');
                f >> anchor_count;
                break;
            }

             
        }
    }

    //finding linkcount
    if (link_count == 0) {
        f.clear();
        f.seekg(0);
        char buf[32];
        int buf_i = 0;
        char c;
        while (f.get(c)) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
                if (buf_i < 31) {
                    buf[buf_i++] = c;
                }
            }
            else {
                buf[buf_i] = '\0';
                buf_i = 0;
                const char* target2 = "link_count";
                int match2 = 1;
                for (int i = 0; target2[i] != '\0'; i++) {
                    if (buf[i] != target2[i]) { match2 = 0; break; }
                }
                if (match2 && buf[10] == '\0') {
                    skip_until_char(f, '=');
                    f >> link_count;
                    break;
                }
            }
        }
    }

    if (anchor_count <= 0 || link_count <= 0) {
        std::cout << "ERROR: Could not read anchor_count or link_count from file." << endl;
        std::cout << "       anchor_count=" << anchor_count << " link_count=" << link_count << endl;
        f.close();
        return false;
    }

    //saving anchors and linkpairs
    anchors = new Ver3[anchor_count];
    link_pairs = new int[link_count][2];

    //reading anchor positions
    {
        f.clear();
        f.seekg(0);
        char buf[32];
        int buf_i = 0;
        char c;
        bool found = false;
        while (f.get(c)) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
                if (buf_i < 31) {
                    buf[buf_i++] = c;
                }
            }
            else {
                buf[buf_i] = '\0';
                buf_i = 0;
                const char* target = "anchor_positions";
                int match = 1;
                for (int i = 0; target[i] != '\0'; i++) {
                    if (buf[i] != target[i]) {
                        match = 0;
                        break;
                    }
                }
                if (match && buf[16] == '\0') {
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            std::cout << "ERROR: anchor_positions not found in file\n";
            delete[] anchors;
            delete[] link_pairs;
            f.close();
            return false;
        }

        skip_until_char(f, '{');

        // 
        //reading the coordinates
        for (int i = 0; i < anchor_count; i++) {
            skip_until_char(f, '{');
            float x, y, z;
            char comma;
            f >> x >> comma >> y >> comma >> z;
            anchors[i].x = x;
            anchors[i].y = y;
            anchors[i].z = z;
            skip_until_char(f, '}');
        }
    }
    //reading linked pairs
    {
        f.clear();
        f.seekg(0);
        char buf[32];
        int buf_i = 0;
        char c;
        bool found = false;

        while (f.get(c)) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
                if (buf_i < 31) {
                    buf[buf_i++] = c;
                }
            }
            else {
                buf[buf_i] = '\0';
                buf_i = 0;
                const char* target = "link_pairs";
                int match = 1;
                for (int i = 0; target[i] != '\0'; i++) {
                    if (buf[i] != target[i]) {
                        match = 0;
                        break;
                    }
                }
                if (match && buf[10] == '\0') {
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            std::cout << "ERROR: link_pairs not found in file" << endl;
            delete[] anchors;
            delete[] link_pairs;
            f.close();
            return false;

        }

        skip_until_char(f, '{');

        for (int i = 0; i < link_count; i++) {
            skip_until_char(f, '{');
            int a, b;
            char comma;
            f >> a >> comma >> b;
            link_pairs[i][0] = a;
            link_pairs[i][1] = b;
            skip_until_char(f, '}');
        }
    }
    f.close();
    return true;
}

//3D ROTATION 
//rotate first a rround y and then x to give dancing motion
inline Ver3 rotate_y(Ver3 p, float angle) {
    float c = get_cos(angle);
    float s = get_sin(angle);
    Ver3 res = { p.x * c - p.z * s, p.y, p.x * s + p.z * c };
    return res;
}

inline Ver3 rotate_x(Ver3 p, float angle) {
    float c = get_cos(angle);
    float s =get_sin(angle);
    Ver3 res = { p.x, p.y * c - p.z * s, p.y * s + p.z * c };
    return res;
}


//PERSPECTIVE PROJECTION(3d on 2d)
// Formula: screen_x = x / (z + dist) * scale + center
//          screen_y = y / (z + dist) * scale + center

// The division by (z + dist) creates perspective:
// points farther away (larger z) appear closer together on screen

inline bool project(Ver3 p, int& sx, int& sy, float& depth) {
    float denom = p.z + camera_dis;
    if (denom < 0.001f) return false; // behind camera, skip

    float proj_x = p.x / denom * angle;
    float proj_y = p.y / denom * angle;

    //converting to screen space origin at centre
    sx = (int)(proj_x + scr_x / 2.0f);
    sy = (int)(proj_y + scr_y / 2.0f);

    //depth: the z after rotation (used for character selection)
    depth = p.z;
    return (sx >= 0 && sx < scr_x && sy >= 0 && sy < scr_y);
}


inline char get_char(float depth) {

    float normalized = (depth + 2.5f) / 5.0f; //maps [-2.5, 2.5] -> [0, 1]
    if (normalized < 0.0f)
        normalized = 0.0f;
    if (normalized > 1.0f)
        normalized = 1.0f;

    float inverted = 1.0f - normalized;

    int idx = (int)(inverted * (dchar_len - 1));
    if (idx < 0)
        idx = 0;
    if (idx >= dchar_len)
        idx = dchar_len - 1;

    return dep_char[idx];
}


//BRESENHAM'S LINE ALGORITHM

inline void bresenham_line(char screen[scr_y][scr_x + 1], int x0, int y0, float d0, int x1, int y1, float d1) {

    if (x0 < 0 && x1 < 0)
        return;
    if (x0 >= scr_x && x1 >= scr_y)
        return;
    if (y0 < 0 && y1 < 0)
        return;
    if (y0 >= scr_y && y1 >= scr_y) return;

    int dx = x1 - x0;
    int dy = y1 - y0;


    int sx = (dx >= 0) ? 1 : -1;
    int sy = (dy >= 0) ? 1 : -1;

    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;

    int err = dx - dy;

    int steps;
    if (dx > dy) {
        steps = dx;
    }
    else {
        steps = dy;
    }

    if (steps == 0)
        steps = 1;

    int x = x0, y = y0;

    for (int step = 0; step <= steps; step++) {

        float t = (steps > 0) ? (float)step / (float)steps : 0.0f;
        float depth = d0 + t * (d1 - d0);
        char ch = get_char(depth);


        if (x >= 0 && x < scr_x && y >= 0 && y < scr_y) {
            if (screen[y][x] == ' ' || ch > screen[y][x]) {
                screen[y][x] = ch;
            }
        }

        //error update
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}


// SCREEN BUFFER
//rendering into a 2D character array then printing it all

inline void clear_screen_buffer(char screen[scr_y][scr_x + 1]) {
    for (int row = 0; row < scr_y; row++) {
        for (int col = 0; col < scr_x; col++) {
            screen[row][col] = ' ';
        }
        screen[row][scr_x] = '\0';
    }
}

inline void print_screen_buffer(char screen[scr_y][scr_x + 1]) {

    // ANSI escape code: \033[H moves cursor to home position
    // \033[2J clears screen - we use just \033[H for less flicker
    cout << "\033[H";

    for (int row = 0; row < scr_y; row++) {
        cout << screen[row] << endl;
    }
    cout.flush();
}

inline void wait(int iterations) {
    int x = 0;
    for (int i = 0; i < iterations; i++) {
        x++;
    }
}

inline int getlen(const char* str) {
    if (*str == '\0')
        return 0;
    else
        return 1 + getlen((str + 1));
}


inline void copystr(const char* str1, char* str2, int size) {
    if (size == 0)	return;
    else {
        *(str2 + size - 1) = *(str1 + size - 1);
        copystr(str1, str2, size - 1);
    }
}
