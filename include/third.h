#ifndef THIRD_H
#define THIRD_H

#include <stdio.h>
#include <stdlib.h>

typedef struct NodeList
{
    int value;
    struct NodeList* next;
} NodeList;

NodeList* createListNode(int value);
void addLast(NodeList** head, int data);
void printList(NodeList* head);
void freeList(NodeList* head);
void delete_after(NodeList* q); 

int THIRDLAB();
#endif
