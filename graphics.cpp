// ============================================
// The Graphics file
//
// Copyright 2025 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================


#include "graphics.h"
#include "globals.h"


#define WHITE 0xFFFFFF
#define BLACK 0x000000
#define RED   0xFF0000
#define GREEN 0x00FF00
#define BLUE  0x0000FF
#define LGREY 0xBFBFBF
#define DGREY 0x5F5F5F
#define YELLOW 0xFFFF00
#define BROWN  0xD2691E
#define ORANGE 0xFFA500
#define PURPLE 0xA020F0

#include <stdint.h>


// 2035TODO
// You should create your own sprite, but feel free to use this one while setting up your game!
const char* fruit_img =
    "000BG000"
    "000B0000"
    "0RRRRRR0"
    "RRRRRRRR"
    "RRRRRRRR"
    "RRRRRRRR"
    "0RRRRRR0"
    "00RRRR00";

const char* snake_head =
    "GGGGGGGG"
    "GGGGGGGG"
    "GGFGGFGG"
    "GGGGGGGG"
    "GGGGGGGG"
    "GGFGGFGG"
    "GGFFFFGG"
    "GGGGGGGG";

const char* snake_head_alternate =
    "RRRRRRRR"
    "RRRRRRRR"
    "RRFRRFRR"
    "RRRRRRRR"
    "RRRRRRRR"
    "RRFRRFRR"
    "RRFFFFRR"
    "RRRRRRRR";

const char* snake_body =
    "FGGGGGGG"
    "FFGGGGGG"
    "GFFGGGGG"
    "GGFFGGGG"
    "GGGFFGGG"
    "GGGGFFGG"
    "GGGGGFFG"
    "GGGGGGFF";

const char* snake_body_alternate = 
    "FRRRRRRR"
    "FFRRRRRR"
    "RFFRRRRR"
    "RRFFRRRR"
    "RRRFFRRR"
    "RRRRFFRR"
    "RRRRRFFR"
    "RRRRRRFF";

const char* poison =
    "FFFFFFFF"
    "FFFGGFFF"
    "FFFGGFFF"
    "FFFGGFFF"
    "FFFGGFFF"
    "FFFFFFFF"
    "FFFGGFFF"
    "FFFFFFFF";

const char* boost =
    "F00FF00F"
    "F0R00R0F"
    "0RRRRRR0"
    "0RRRRRR0"
    "0RRRRRR0"
    "F0RRRR0F"
    "FF0RR0FF"
    "FFF00FFF";

const char* gameOver =
    "RRRRRRRR"
    "RRRRRRRR"
    "RRFRRFRR"
    "RRRRRRRR"
    "RRFFFFRR"
    "RRFRRFRR"
    "RRRRRRRR"
    "RRRRRRRR";

const char* clear =
    "FFFFFFFF"
    "FFGGGGFF"
    "FFGFFFFF"
    "FFGFFFFF"
    "FFGFFFFF"
    "FFGFFFFF"
    "FFGGGGFF"
    "FFFFFFFF";

const char* speed_up =
    "FFFGGFFF"
    "FFGGGGFF"
    "FGGGGGGF"
    "FFFGGFFF"
    "FFFGGFFF"
    "FFFGGFFF"
    "FFFGGFFF"
    "FFFGGFFF";


// This takes a location (x,y) and const char* as input, and prints a sprite onto the screen
void draw_img(int x, int y, const char* img) {
    int colors[CELL_SIZE*CELL_SIZE];
    for (int i = 0; i < CELL_SIZE*CELL_SIZE; i++)
    {
        switch(img[i]) {
            case 'R':
                colors[i] = RED;
                break;
            case 'Y':
                colors[i] = YELLOW;
                break;
            case 'B':
                colors[i] = BROWN;
                break;
            case 'G':
                colors[i] = GREEN;
                break;
            case '0':
                colors[i] = BLACK;
                break;
            default:
                colors[i] = BLACK;
        }
    }
    uLCD.BLIT(x*CELL_SIZE, y*CELL_SIZE, CELL_SIZE, CELL_SIZE, colors);
    wait_us(250); // Recovery time!
}

// 2035TODO
void draw_fruit(int x, int y)
{
    // 1. call draw_img OR uLCD.BLIT() to draw a custom sprite that you create
    // draw_img(x, y, fruit_img);
    // 2. OR implement functionality that draws a CELL_SIZExCELL_SIZE square using the uLCD.filled_rectangle function
    // Recall the grid structure of the uLCD screen.
    // CELL_SIZE is 8 in the provided code, and the real size of the uLCD screen is 128x128
    // filled_rectangle takes x1, y1, x2, y2 that define the bounding points (top left, bottom right) of a filled rectangle IN uLCD COORDINATES
    // you must convert the passed in x,y coordinates (which correspond to a 16x16 grid of cells) to uLCD coordinates before drawing the rectangle
    draw_img(x, y, fruit_img);
}

// 2035TODO
// the remainder of these functions should be handled the same way as draw_fruit
void draw_poison(int x, int y)
{
    draw_img(x, y, poison);
}

void draw_boost(int x, int y)
{
    draw_img(x, y, boost);
}


void draw_snake_body(int x, int y)
{
    draw_img(x, y, snake_body);
}

void draw_snake_head(int x, int y)
{
    draw_img(x, y, snake_head);
}

void draw_snake_body_alternate(int x, int y)
{
    draw_img(x, y, snake_body_alternate);
}

void draw_snake_head_alternate(int x, int y)
{
    draw_img(x, y, snake_head_alternate);
}

void draw_end(int x, int y)
{
    draw_img(x, y, gameOver);
}

void draw_clear(int x, int y) 
{
    draw_img(x, y, clear);
}

void draw_speed_up(int x, int y) 
{
    draw_img(x, y, speed_up);
}

void draw_nothing(int x, int y)
{

}
