// ============================================
// The Items class file
//
// Copyright 2025 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================



#include "items.h"
#include "snake.h"
#include "globals.h"
#include "graphics.h"
#include "doubly_linked_list.h"

Items* items;

// 2035TODO
// This function should initialize the Items struct and populate its linked list with 10 Item.
void items_init(void)
{
    // locations should be RANDOMLY GENERATED
    // locations should NOT overlap with other items or the snake
    items = (Items*)malloc(sizeof(Items));
    DLinkedList* ItemsDLL = NULL;
    ItemsDLL = (DLinkedList*)malloc(sizeof(DLinkedList));
    items->items_list = ItemsDLL;
    ItemsDLL->head = NULL;
    ItemsDLL->tail = NULL;
    ItemsDLL->size = 0;
    int randomX;
    int randomY;
    Snake* snake = get_snake();
    for (int i = 0; i < NUM_ITEMS; i++) {
        Item* item = (Item*)malloc(sizeof(Item));
        bool match = false;
        randomX = rand() % 16;
        randomY = rand() % 15 + 1;
        LLNode* current = snake->snake_list->head;
        // for (int i = 0; i < snake->length; i++) {
        //     if (((SnakeItem*)current->data)->position.x == randomX && ((SnakeItem*)current->data)->position.y == randomY) {
        //         match = true;
        //     }
        //     current = current->next;
        // }
        // current = snake->snake_list-> head;
        // while (match) {
        //     randomX = rand() % 16;
        //     randomY = rand() % 15 + 1;
        //     for (int i = 0; i < snake->length; i++) {
        //         if (((SnakeItem*)current->data)->position.x == randomX && ((SnakeItem*)current->data)->position.y == randomY) {
        //             match = true;
        //         }
        //         current = current->next;
        //     }
        // }
        while (check_item2item_collision(randomX, randomY) == 1 || check_itemSnake_collision(randomX, randomY) == 1) {
            randomX = rand() % 16;
            randomY = rand() % 15 + 1;
        }
        item->position.x = randomX;
        item->position.y = randomY;
        if (i < 5) {
            item->type = 0;
        } else if (i < 6) {
            item->type = 2;
        } else if (i < 7) {
            item->type = 5;
        } else if (i < 8) {
            item->type = 1;
        } else if (i < 9) {
            item->type = 4;
        } else {
            item->type = 3;
        }
        insertHead(ItemsDLL, item);
    }
}

bool check_item2item_collision(int x, int y) {
    LLNode* current = items->items_list->head;
    for (int i = 0; i < items->items_list->size; i++) {
        if (((Item*)current->data)->position.x == x && ((Item*)current->data)->position.y == y) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

bool check_itemSnake_collision(int x, int y) {
    Snake* snake = get_snake();
    LLNode* current = snake->snake_list-> head;
    for (int i = 0; i < snake->length; i++) {
        if (((SnakeItem*)current->data)->position.x == x && ((SnakeItem*)current->data)->position.y == y) {
            return 1;
        }
        current = current->next;
    }
    return 0;

}


// 2035TODO
// This function should check if the snake's head collides with any items and handle each possible collision accordingly
// Should return 1 for a GAME-ENDING collision, 0 otherwise
bool check_item_collision() {
    // If an item is eaten, it should be replaced at a new location
    LLNode* current = items->items_list->head;
    Snake* snake = get_snake();
    LLNode* head = snake->snake_list->head;
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (((Item*)(current->data))->position.x == ((SnakeItem*)head->data)->position.x && ((Item*)(current->data))->position.y == ((SnakeItem*)head->data)->position.y) {
            if (((Item*)(current->data))->type == 0) {
                if (snake->boosted == 0) {
                    snake->score = snake->score + 1;
                    // snake->length = snake->length + 1;
                    grow_snake();
                } else {
                    snake->score = snake->score + 2;
                    // snake->length = snake->length + 2;
                    grow_snake();
                    grow_snake();
                }
                replace_item(current);
                
            } else if (((Item*)(current->data))->type == 1) {
                snake->boosted = 7;
                replace_item(current);
            } else if (((Item*)(current->data))->type == 3) {
                return 1;
            } else if (((Item*)(current->data))->type == 5) {
                if (snake->speed > 1)  {
                    snake->speed --;
                }
                replace_item(current);
            } else if (((Item*)(current->data))->type == 4) {
                LLNode* node = items->items_list->head;
                uLCD.cls();
                for (int i = 0; i < NUM_ITEMS; i++) {
                    replace_item(node);
                    node = node->next;
                }
            } else {
                if (snake->score > 0) {
                    if (snake->boosted == 0) {
                        snake->score--;
                    } else {
                        snake->score = snake->score -= 2;
                    }
                }
                replace_item(current);
            }
        }
        current = current->next;
    }
    return 0;
}

// 2035TODO
// This function should delete and replace an item that was eaten by the snake
void replace_item(LLNode* current_item) {
    Item* item = (Item*)(current_item->data);
    int x = item->position.x;
    int y = item->position.y;
    Snake* snake = get_snake();
    bool match = false;
    int randomX = rand() % 16;
    int randomY = rand() % 15 + 1;
    while (check_item2item_collision(randomX, randomY) == 1 || check_itemSnake_collision(randomX, randomY) == 1) {
        randomX = rand() % 16;
        randomY = rand() % 15 + 1;
    }
    item->position.x = randomX;
    item->position.y = randomY;
}

//2035TODO
// This function should draw all of the items in the Items linked list
// This should be VERY similar to the draw_snake() function
void draw_items(void) {
    LLNode* current = items->items_list->head;
    while (current != NULL) {
        Item* item = (Item*)(current->data);
        int x = item->position.x;
        int y = item->position.y;
        if (item->type == 0) {
            draw_fruit(x, y);
        } else if (item->type == 1) {
            draw_boost(x, y);
        } else if (item->type == 2) {
            draw_poison(x, y);
        } else if (item->type == 3) {
            draw_end(x, y);
        } else if (item->type == 4) {
            draw_clear(x, y);
        } else {
            draw_speed_up(x, y);
        }
        current = current->next;
    }
}

Items* get_items(void) {
    return items;
}