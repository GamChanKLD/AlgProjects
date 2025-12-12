#ifndef SECOND_H
#define SECOND_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define RMAX 100
#define RMIN -100
int SECONDLAB();

void chooseinput();
void standartinp();
void fileinp();
void randominp();
void sort_mode(int arr[],int size);
void quicksort(int buffer_arr[],int size);
void insertionsort(int buffer_arr[], int size);


#endif
