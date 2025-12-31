//=================================================================
// The main program file.
//
// Copyright 2025 Georgia Tech.  All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must not be made publicly available anywhere.
//==================================================================

// External libs
#include <cstdio>
#include <stdlib.h>

// Project Includes
#include "globals.h"
#include "hardware.h"
#include "mbed_retarget.h"
#include "snake.h"
#include "items.h"
#include "doubly_linked_list.h"

#define TICK_RATE 2


int main()
{

    printf("Initialization starting\n");
    GameInputs inputs;
    ASSERT_P(hardware_init() == ERROR_NONE, -1);
    
    Timer t;
    t.start();
    int difficulty = 1;
    char name[10] = "";
    uLCD.locate(0,3);
    uLCD.printf("Game Start Page: Pick a Name\n Button 1: Bob\nButton 2: Josh\nButton 3: Henry\n");
    

    // This is the text that prints on the start screen
    
    // uLCD.printf("hint: implement read_inputs().\n");
    while(1){
        // 2035TODO
        // you need to implement read_inputs to get past the start screen!!
        inputs = read_inputs();
        // if (inputs.up || inputs.down || inputs.right || inputs.left || inputs.center || inputs.b1 || inputs.b2 || inputs.b3) {
        //     srand(t.elapsed_time().count()); // this line sets the random seed
        //     break;
        // }
         if (inputs.b1) {
            srand(t.elapsed_time().count()); // this line sets the random seed
            strcpy(name, "Bob");
            break;
        }
        if (inputs.b2) {
            srand(t.elapsed_time().count()); // this line sets the random seed
            strcpy(name, "Josh");
            break;
        }
        if (inputs.b3) {
            srand(t.elapsed_time().count()); // this line sets the random seed
            strcpy(name, "Henry");
            break;
        }
    }

    uLCD.cls();
    // This loop is for the start screen
    // While the user has not provided an input, the game should remain on the start screen
    uLCD.printf("Press any button to start.\nButton 1: easy\nButton 2: medium\nButton 3: hard\n");
    uLCD.locate(0,3);
    while(1){
        // 2035TODO
        // you need to implement read_inputs to get past the start screen!!
        inputs = read_inputs();
        // if (inputs.up || inputs.down || inputs.right || inputs.left || inputs.center || inputs.b1 || inputs.b2 || inputs.b3) {
        //     srand(t.elapsed_time().count()); // this line sets the random seed
        //     break;
        // }
         if (inputs.b1) {
            srand(t.elapsed_time().count()); // this line sets the random seed
            difficulty = 5;
            break;
        }
        if (inputs.b2) {
            srand(t.elapsed_time().count()); // this line sets the random seed
            difficulty = 3;
            break;
        }
        if (inputs.b3) {
            srand(t.elapsed_time().count()); // this line sets the random seed
            difficulty = 1;
            break;
        }
    }

    uLCD.cls();

    // 2035TODO
    // initialize the Snake and the Items
    snake_init();
    Snake* snake = get_snake();
    items_init();
    Items* items = get_items();
    snake->speed = difficulty;


    uLCD.baudrate(115200);
    
    int tick = 0;
    // 2035TODO
    // Implement the main game loop
    int x = 0;
    int y = 0;

    while(1)
    {
        wait_us(40000); // Recovery time

        

        // 1. draw the items and the snake
        draw_items();
        draw_snake();

        // 2. print the score and the snake's 'boosted' value at the top of the screen
            // check out uLCD.locate() and uLCD.printf()
            uLCD.locate(1, 0);
            int score = snake->score;
            int boosted = snake->boosted;
            uLCD.printf("S:%d", score);
            uLCD.locate(5, 0);
            uLCD.printf("B:%d", boosted);
            uLCD.locate(9, 0);
            uLCD.printf("N:%s", name);
        

        // 3. check for collision -> if a GAME-ENDING collision occurs, end the game with a game over screen
            int collide;
            bool changed = false;
            // self collision
            collide = check_self_collision();
            if (collide == 1) {
                uLCD.cls();
                uLCD.locate(1, 1);
                uLCD.printf("Game Over!");
                break;
                // snake->lives--;
                // changed = true;
            }
            
            // item collision
            collide = check_item_collision();
            if (collide == 1) {
                uLCD.cls();
                uLCD.locate(1, 1);
                uLCD.printf("Game Over!");
                break;
                // snake->lives--;
                // changed = true;
            }
            // wall colliison'
            collide = check_wall_collision();
            if (collide == 1) {
                uLCD.cls();
                uLCD.locate(1, 1);
                uLCD.printf("Game Over!");
                break;
                // snake->lives--;
                // changed = true;
            }

        // 4. check if the snake's score >= 10 -> if so end the game with a game win screen
            // for 3 and 4, check out uLCD.cls()
            if (snake->score >= 10) {
                uLCD.cls();
                uLCD.locate(1, 1);
                uLCD.printf("You Win!");
                break;
            }

        // 5. read the user inputs and update the snake direction if necessary
        inputs = read_inputs();
        if (inputs.up == 1) {
            snake->direction = 4;
        }
        if (inputs.down == 1) {
            snake->direction = 2;
        }
        if (inputs.right == 1) {
            snake->direction = 1;
        }
        if (inputs.left == 1) {
            snake->direction = 3;
        }
        if (inputs.b1 == 1) {
            if (snake->color_state == 0) {
                snake->color_state = 1;
            } else {
                snake->color_state = 0;
            }
        }
        if (inputs.b2 == 1) {
            switch_direction();
        }
        

        // 6. move the snake (you might not want the snake to move every loop)
        
        if (tick % snake->speed == 0 ) {
            move_snake();
        }

        if (tick % 3 == 0 && snake->boosted > 0) {
            snake->boosted--;
        }

        if (inputs.b3 == 1) {
            uLCD.cls();
            uLCD.locate(1, 1);
            uLCD.printf("Game paused: press any button to resume the game");
            while(1){
                inputs = read_inputs();
                if (inputs.up || inputs.down || inputs.right || inputs.left || inputs.center || inputs.b1 || inputs.b2 || inputs.b3) {
                    break;
                }
            }
            uLCD.cls();
        }
        tick++;
        t.reset();
    }

    printf("out of main loop\n");
    destroyList(get_snake()->snake_list);
    destroyList(get_items()->items_list);

    return 0;
}
//DIVIDE

// int main()
// {

//     printf("Initialization starting\n");
//     GameInputs inputs;
//     ASSERT_P(hardware_init() == ERROR_NONE, -1);
//     int restart = 1;
    
//     while (restart) {
//         Timer t;
//     t.start();
//     int difficulty = 1;
//     char name[10] = "";
//     uLCD.locate(0,3);
//     uLCD.printf("Game Start Page: Pick a Name\n Button 1: Bob\nButton 2: Josh\nButton 3: Henry\n");
    

//     // This is the text that prints on the start screen
    
//     // uLCD.printf("hint: implement read_inputs().\n");
//     while(1){
//         // 2035TODO
//         // you need to implement read_inputs to get past the start screen!!
//         inputs = read_inputs();
//         // if (inputs.up || inputs.down || inputs.right || inputs.left || inputs.center || inputs.b1 || inputs.b2 || inputs.b3) {
//         //     srand(t.elapsed_time().count()); // this line sets the random seed
//         //     break;
//         // }
//          if (inputs.b1) {
//             srand(t.elapsed_time().count()); // this line sets the random seed
//             strcpy(name, "Bob");
//             break;
//         }
//         if (inputs.b2) {
//             srand(t.elapsed_time().count()); // this line sets the random seed
//             strcpy(name, "Josh");
//             break;
//         }
//         if (inputs.b3) {
//             srand(t.elapsed_time().count()); // this line sets the random seed
//             strcpy(name, "Henry");
//             break;
//         }
//     }

//     uLCD.cls();
//     // This loop is for the start screen
//     // While the user has not provided an input, the game should remain on the start screen
//     uLCD.printf("Press any button to start.\nButton 1: easy\nButton 2: medium\nButton 3: hard\n");
//     uLCD.locate(0,3);
//     while(1){
//         // 2035TODO
//         // you need to implement read_inputs to get past the start screen!!
//         inputs = read_inputs();
//         // if (inputs.up || inputs.down || inputs.right || inputs.left || inputs.center || inputs.b1 || inputs.b2 || inputs.b3) {
//         //     srand(t.elapsed_time().count()); // this line sets the random seed
//         //     break;
//         // }
//          if (inputs.b1) {
//             srand(t.elapsed_time().count()); 
//             difficulty = 5;
//             break;
//         }
//         if (inputs.b2) {
//             srand(t.elapsed_time().count()); 
//             difficulty = 3;
//             break;
//         }
//         if (inputs.b3) {
//             srand(t.elapsed_time().count()); 
//             difficulty = 1;
//             break;
//         }
//     }

//     uLCD.cls();

//     // 2035TODO
//     // initialize the Snake and the Items
//     snake_init();
//     Snake* snake = get_snake();
//     items_init();
//     Items* items = get_items();
//     printf("Here");
//     snake->speed = difficulty;


//     uLCD.baudrate(115200);
    
//     int tick = 0;
//     // 2035TODO
//     // Implement the main game loop
//     int x = 0;
//     int y = 0;

//     while(1)
//     {
//         wait_us(40000); // Recovery time

        

//         // 1. draw the items and the snake
//         draw_items();
//         draw_snake();

//         // 2. print the score and the snake's 'boosted' value at the top of the screen
//             // check out uLCD.locate() and uLCD.printf()
//             uLCD.locate(1, 0);
//             int score = snake->score;
//             int boosted = snake->boosted;
//             uLCD.printf("S:%d", score);
//             uLCD.locate(5, 0);
//             uLCD.printf("B:%d", boosted);
//             uLCD.locate(9, 0);
//             uLCD.printf("N:%s", name);
        

//         // 3. check for collision -> if a GAME-ENDING collision occurs, end the game with a game over screen
//             int collide;
//             bool changed = false;
//             // self collision
//             collide = check_self_collision();
//             if (collide == 1) {
//                 uLCD.cls();
//                 uLCD.locate(1, 1);
//                 uLCD.printf("Game Over!");
//                 break;
//                 // snake->lives--;
//                 // changed = true;
//             }
            
//             // item collision
//             collide = check_item_collision();
//             if (collide == 1) {
//                 uLCD.cls();
//                 uLCD.locate(1, 1);
//                 uLCD.printf("Game Over!");
//                 break;
//                 // snake->lives--;
//                 // changed = true;
//             }
//             // wall colliison'
//             collide = check_wall_collision();
//             if (collide == 1) {
//                 uLCD.cls();
//                 uLCD.locate(1, 1);
//                 uLCD.printf("Game Over!");
//                 break;
//                 // snake->lives--;
//                 // changed = true;
//             }

//         // 4. check if the snake's score >= 10 -> if so end the game with a game win screen
//             // for 3 and 4, check out uLCD.cls()
//             if (snake->score >= 10) {
//                 uLCD.cls();
//                 uLCD.locate(1, 1);
//                 uLCD.printf("You Win!");
//                 break;
//             }

//         // 5. read the user inputs and update the snake direction if necessary
//         inputs = read_inputs();
//         if (inputs.up == 1) {
//             snake->direction = 4;
//         }
//         if (inputs.down == 1) {
//             snake->direction = 2;
//         }
//         if (inputs.right == 1) {
//             snake->direction = 1;
//         }
//         if (inputs.left == 1) {
//             snake->direction = 3;
//         }
//         if (inputs.b1 == 1) {
//             if (snake->color_state == 0) {
//                 snake->color_state = 1;
//             } else {
//                 snake->color_state = 0;
//             }
//         }
//         if (inputs.b2 == 1) {
//             switch_direction();
//         }
        

//         // 6. move the snake (you might not want the snake to move every loop)
        
//         if (tick % snake->speed == 0 ) {
//             move_snake();
//         }

//         if (tick % 3 == 0 && snake->boosted > 0) {
//             snake->boosted--;
//         }

//         if (inputs.b3 == 1) {
//             uLCD.cls();
//             uLCD.locate(1, 1);
//             uLCD.printf("Game paused: press any button to resume the game");
//             while(1){
//                 inputs = read_inputs();
//                 if (inputs.up || inputs.down || inputs.right || inputs.left || inputs.center || inputs.b1 || inputs.b2 || inputs.b3) {
//                     break;
//                 }
//             }
//             uLCD.cls();
//         }
//         tick++;
//         t.reset();
//     }

//     printf("out of main loop\n");
//     uLCD.locate(0, 5);
//     uLCD.printf("Button 1 to Restart:\nButton 2 to End");
//     while (1) {
//         inputs = read_inputs();
//         if (inputs.b1 == 1) {
//             restart = 1;
//             uLCD.cls();
//             break;
//         }
//         if (inputs.b2 == 1) {
//             restart = 0;
//             uLCD.cls();
//             break;
//         }
//     }
//     destroyList(get_snake()->snake_list);
//     destroyList(get_items()->items_list);

//     }
//     return 0;
// }