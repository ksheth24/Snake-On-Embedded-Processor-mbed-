//=================================================================
// Implementation for DLL module.
//
// Copyright 2025 Georgia Tech.  All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must not be made publicly available anywhere.
//=================================================================
#include <stdlib.h>
#include <stdio.h>
#include "doubly_linked_list.h"

LLNode* create_llnode(void* data) {
    LLNode* newNode = (LLNode*)malloc(sizeof(LLNode));
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    
    return newNode;
}

DLinkedList* create_dlinkedlist(void) {
    DLinkedList* newList = (DLinkedList*)malloc(sizeof(DLinkedList));
    newList->head = NULL;
    newList->tail = NULL;
    newList->size = 0;
    return newList;
}

int getSize(DLinkedList* dLinkedList){
  return dLinkedList->size;
}

LLNode* getHead(DLinkedList* dLinkedList){
  return dLinkedList->head;
}

LLNode* getTail(DLinkedList* dLinkedList){
  return dLinkedList->tail;
}

LLNode* getNext(LLNode* node){
  return node->next;
}

LLNode* getPrev(LLNode* node){
  return node->prev;
}

void* getData(LLNode* node){
  return node->data;
}

void insertAfter(DLinkedList* dLinkedList, LLNode* prev_node, void* data){
  if (prev_node == NULL) {
    printf("the given previous node cannot be NULL");
    return;
  }
  if (prev_node == dLinkedList->tail) {
    LLNode* nodeNew = create_llnode(data);
    nodeNew->prev = prev_node;
    prev_node->next = nodeNew;
    dLinkedList->tail = nodeNew;
    dLinkedList->size = dLinkedList->size + 1;
  } else {
    LLNode* nodeNew = create_llnode(data);
    (prev_node->next)->prev = nodeNew;
    nodeNew->prev = prev_node;
    nodeNew->next = prev_node->next;
    prev_node->next = nodeNew;
    dLinkedList->size = dLinkedList->size + 1;
  }

  return;
}

void insertBefore(DLinkedList* dLinkedList, LLNode* next_node, void* data){
  if (next_node == NULL) {
    printf("the given next node cannot be NULL");
    return;
  }
  if (next_node == dLinkedList->head) {
    LLNode* nodeNew = create_llnode(data);
    nodeNew->next = next_node;
    next_node->prev = nodeNew;
    dLinkedList->head = nodeNew;
    dLinkedList->size = dLinkedList->size + 1;
  } else {
    LLNode* nodeNew = create_llnode(data);
    (next_node->prev)->next = nodeNew;
    nodeNew->next = next_node;
    nodeNew->prev = next_node->prev;
    next_node->prev = nodeNew;
    dLinkedList->size = dLinkedList->size + 1;
  }
}

void insertHead(DLinkedList* dLinkedList, void* data){
  if(dLinkedList->head == NULL){
    LLNode* newNode = create_llnode(data);
    dLinkedList->head = newNode;
    dLinkedList->tail = newNode;
    dLinkedList->size++; 
  } else {
    insertBefore(dLinkedList, dLinkedList->head, data);
    //return; // can you call a different method here instead? Do you need a return statement here?
  }
}

void insertTail(DLinkedList* dLinkedList, void* data){
  if(dLinkedList->tail == NULL){
    LLNode* newNode = create_llnode(data);
    dLinkedList->head = newNode;
    dLinkedList->tail = newNode;
    dLinkedList->size++; 
  } else {
    insertAfter(dLinkedList, dLinkedList->tail, data);
    //return; // can you call a different method here instead? Do you need a return statement here?
  }
}

void deleteNode(DLinkedList* dLinkedList, LLNode* Node){
  // Your code here
  if (dLinkedList->size == 1) {
    free(Node);
    dLinkedList->head = NULL;
    dLinkedList->tail = NULL;
    dLinkedList->size = dLinkedList->size - 1;
  } else if (Node == dLinkedList->head) {
    dLinkedList->head = Node->next;
    free(Node);
    (dLinkedList->head)->prev = NULL;
    dLinkedList->size = dLinkedList->size - 1;
  } else if (Node == dLinkedList->tail) {
    dLinkedList->tail = Node->prev;
    free(Node);
    (dLinkedList->tail)->next = NULL;
    dLinkedList->size = dLinkedList->size - 1;
  } else {
    LLNode* previous = Node->prev;
    LLNode* next = Node->next;
    free(Node);
    previous->next = next;
    next->prev = previous;
    dLinkedList->size = dLinkedList->size - 1;
  }

}

void destroyList(DLinkedList* dLinkedList){
  if (dLinkedList != NULL) {
    LLNode* node = dLinkedList->head;
    while (node != NULL) {
      LLNode* temp = node->next;
      free(node);
      node = temp;
    }
    free(dLinkedList);
  }
} 

DLinkedList* split(DLinkedList* dLinkedList, LLNode* Node)
{
  if (dLinkedList->tail == Node) {
    return NULL;
  } else {
    DLinkedList* second = create_dlinkedlist();
    int originalLength = dLinkedList->size;
    LLNode* current = Node->next;
    second->head = current;
    (second->head)->prev = NULL;
    if (second->head == dLinkedList->tail) {
      second->tail = second->head;
      second->size = 1;
      dLinkedList->size = originalLength - 1;
      dLinkedList->tail = Node;
      (dLinkedList->tail)->next = NULL;
      return second;
    } else {
      dLinkedList->tail = Node;
      (dLinkedList->tail)->next = NULL;
      current = current->next;
      int count = 1;
      while (current != NULL) {
        count++;
        if (current->next == NULL) {
          second->tail = current;
        }
        current = current->next;
      }
      second->size = count;
      dLinkedList->size = originalLength - count;
      return second;
    }
  }
}
