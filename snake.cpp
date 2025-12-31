// ============================================
// The Snake class file
//
// Copyright 2025 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================


#include "snake.h"
#include "doubly_linked_list.h"
#include "hardware.h"
#include <string>
#include <typeinfo>
#include "graphics.h"

Snake* snake;
DLinkedList* SnakeDLL = NULL;


// 2035TODO
// This function should initialize the Snake struct and populate its linked list with 10 SnakeItems.
void snake_init()
{
    snake = (Snake*)malloc(sizeof(Snake));
    SnakeDLL = (DLinkedList*)malloc(sizeof(DLinkedList));
    snake->snake_list = SnakeDLL;
    snake->score = 0;
    snake->direction = 1;
    snake->length = 3;
    snake->previous_tail_position.x = 7;
    snake ->previous_tail_position.y = 8;
    snake->boosted = 0;
    snake->color_state = 0;
    snake->lives = 3;

    
    // Take a look at snake.h to see how the Snake and SnakeItem structs work!
    for (int i = 0; i < snake->length; i++) {
        SnakeItem* item = (SnakeItem*)malloc(sizeof(SnakeItem));
        item->position.x = 8 + i;
        item->position.y = 8;
        insertHead(snake->snake_list, item);
    }
}

// 2035TODO
// This function updates the location of the SnakeItems in the Snake's DLL
void move_snake() {
    // Hint: you'll want to use previous_tail_position for this function
    LLNode* head = SnakeDLL->head;
    SnakeItem* item = (SnakeItem*)malloc(sizeof(SnakeItem));

    int x = ((SnakeItem*)head->data)->position.x;
    int y = ((SnakeItem*)head->data)->position.y;
    
    switch(snake->direction) {
            case (1):
                item->position.x = x + 1;
                item->position.y = y;
                break;
            case (2):
                item->position.y = y + 1;
                item->position.x = x;
                break;
            case (3):
                item->position.x = x - 1;
                item->position.y = y;
                break;
            case (4):
                item->position.y = y - 1;
                item->position.x = x;
                break;

    }
    insertHead(SnakeDLL, item);
    LLNode* tail = SnakeDLL->tail;
    x = ((SnakeItem*)tail->data)->position.x;
    y = ((SnakeItem*)tail->data)->position.y;
    snake->previous_tail_position.x = x;
    snake->previous_tail_position.y = y;
    deleteNode(SnakeDLL, tail);
}

// 2035TODO
// This function should check if the Snake has collided with a wall, returns 1 on collision
// Note that the left and top of the uLCD are x=0 and y=0, respectively
// The right and bottom of the screen are SIZE_X/CELL_SIZE and SIZE_Y/CELL_SIZE, respectively
bool check_wall_collision() {
    LLNode* head = SnakeDLL->head;
    int x = ((SnakeItem*)head->data)->position.x;
    int y = ((SnakeItem*)head->data)->position.y;
    if (x < 0 || x >= SIZE_X/CELL_SIZE || y < 0 || y >= SIZE_Y/CELL_SIZE) {
        return 1;
    } else {
        return 0;
    }
}


// 2035TODO
// This function should check if the Snake has collided with itself, returns 1 on collision
bool check_self_collision() {
    LLNode* current = SnakeDLL->head;
    LLNode* toCompare = current->next;
    while (toCompare != NULL) {
        if (((SnakeItem*)current->data)->position.x == ((SnakeItem*)toCompare->data)->position.x) {
            if (((SnakeItem*)current->data)->position.y == ((SnakeItem*)toCompare->data)->position.y) {
                return 1;
            }
        }
        toCompare = toCompare ->next;
    }
    return 0;
}


// 2035TODO
// This function should increase the physical length of the Snake.
void grow_snake()
{
    snake->length = snake->length + 1;
    // LLNode* new_node = (LLNode*)malloc(sizeof(LLNode));
    SnakeItem* item = (SnakeItem*)malloc(sizeof(SnakeItem));
    LLNode* tail = SnakeDLL->tail;
    int tailx = ((SnakeItem*)tail->data)->position.x;
    int taily = ((SnakeItem*)tail->data)->position.y;
    // switch(snake->direction) {
    //         case '1':
    //             item->position.x = tailx - 1;
    //             item->position.y = taily;
    //             break;
    //         case '2':
    //             item->position.y = taily - 1;
    //             item->position.x = tailx;
    //             break;
    //         case '3':
    //             item->position.x = tailx + 1;
    //             item->position.y = taily;
    //             break;
    //         case '4':
    //             item->position.y = taily + 1;
    //             item->position.x = tailx;
    //             break;
    // }
    item->position.x = tailx;
    item->position.y = taily;
    insertTail(SnakeDLL, item);
    // new_node->data = item;
    // item->draw = draw_snake_body;
    // new_node->next = NULL;
    // new_node->prev = NULL;
    // SnakeDLL->tail->next = new_node;
    // new_node->prev = SnakeDLL->tail;
    // SnakeDLL->tail = new_node;
}

void switch_direction() {
    LLNode* head = SnakeDLL->head;
    LLNode* tail = getTail(SnakeDLL);
    LLNode* current = tail;
    while (current != NULL) {
        LLNode* temp = current->next;
        current->next = current->prev;
        current->prev = temp;
        current = current->next;
    }
    SnakeDLL->head = tail;
    SnakeDLL->tail = head;
    switch(snake->direction) {
            case (1):
                snake->direction = 3;
                break;
            case (2):
                snake->direction = 4;
                break;
            case (3):
                snake->direction = 1;
                break;
            case (4):
                snake->direction = 2;
                break;

    }
}

// 2035TODO
// This function should draw all the SnakeItems in the Snake linked list
void draw_snake(void) {
    LLNode* current = SnakeDLL->head;
    for (int i = 0; i < snake->length; i++) {
        int x = ((SnakeItem*)current->data)->position.x;
        int y = ((SnakeItem*)current->data)->position.y;
        if (i == 0) {
            if (snake->color_state == 0) {
                draw_snake_head(x, y);
            } else {
                draw_snake_head_alternate(x, y);
            }
        } else {
            if (snake->color_state == 0) {
                draw_snake_body(x, y);
            } else {
                draw_snake_body_alternate(x, y);
            }
        }
        current = current->next;
    }
    int colors[CELL_SIZE*CELL_SIZE];
    for (int i = 0; i < CELL_SIZE*CELL_SIZE; i++)
    {
        colors[i] = 0x000000;
    }
    uLCD.BLIT((snake->previous_tail_position.x)*CELL_SIZE, (snake->previous_tail_position.y)*CELL_SIZE, CELL_SIZE, CELL_SIZE, colors);
}

Snake* get_snake(void) {
    return snake;
}

point get_snake_head_location(void) {

    LLNode* head = SnakeDLL->head;
    return ((SnakeItem*)head->data)->position;
}


