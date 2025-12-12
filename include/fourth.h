#ifndef FOURTH_H
#define FOURTH_H

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define true 1
#define false 0
int FOURTHLAB();
struct Node {     
    int key;            
    struct Node* left;  
    struct Node* right; 
};

struct Trunk {
    struct Trunk* prev;
    char* str;
};

struct Node* createNode(int key);
int countBalancedNodes(struct Node* root, int* totalCount);
int countBalancedNodesWrapper(struct Node* root);
void showTrunks(struct Trunk* p);
void printTree(struct Node* root, struct Trunk* prev, int isLeft);
void freeTree(struct Node** root);
struct Node* generateRandomBST(int maxNodes, int maxValue);
void insertBST(struct Node** root, int key);

#endif
