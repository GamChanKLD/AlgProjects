#include "../include/second.h"

int SECONDLAB(){
    chooseinput();
    return 0;
}
void fileinp(){

    FILE *file = fopen("fileinp.txt", "r");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл %s\n", 'fileinp.txt');
        return;
    }
    
    int arr[1000];
    int size = 0;
    int num;
    
    printf("Считанный массив из файла: ");
    
    while (fscanf(file, "%d", &num) == 1 && size < 1000) {
        arr[size] = num;
        printf("%d ", num);
        size++;
    }
    
    printf("\n");
    fclose(file);
    printf("Размер массива: %d\n", size);
    sort_mode(arr, size);
}
void sort_mode(int arr[],int size) {
    int choice;

    printf("Выберите метод сортировки (1 - быстрая, 2 - вставками): ");
    while(scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Выберете 1 или 2: ");
        while (getchar() != '\n');
    }

    if (choice == 1) quicksort(arr,size);
    else if (choice == 2) insertionsort(arr,size);

    printf("Отсортированный массив: ");

    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]); 
        if (i != size - 1) printf(" ");
    }
    printf("\n");
}
void standartinp() {
    int size;
    printf("Введите длину массива: ");
    scanf("%d", &size);
    int arr[size];
    printf("Введите массив длины %d:\n", size);
        for(int i = 0; i < size; i++) {
            scanf("%d", &arr[i]);
        }
    sort_mode(arr,size);
}
void randominp(){
    srand(time(NULL));
    int size;
    printf("Введите длину массива: ");
    scanf("%d", &size);
    int arr[size];
    for (int i = 0; i < size;i++) arr[i] = rand()%(RMAX - RMIN + 1) + RMIN;
    printf("Получившийся массив: ");
    for (int i = 0; i < size;i++) printf("%d ", arr[i]);
    printf("\n");
    sort_mode(arr,size);
}
void chooseinput(){
    
    int choice;
    printf("Выберете способ ввода (1 - ручной ввод, 2 - случайный, 3 - из файла): ");
    while(scanf("%d", &choice) != 1 || (choice != 1 && choice != 2 && choice != 3)) {
        printf("Выберете 1,2 или 3: ");
        while (getchar() != '\n');
    }
    switch(choice) {
        case 1:
            standartinp();
            break;
        case 2:
            randominp();
            break;
        case 3:
            fileinp();
            break;
    }     
}
void quicksort(int buffer_arr[], int size){
    if (size<=1) return;
    int pivot = buffer_arr[size/2-1];
    int larr[size];
    int rarr[size];
    int marr[size];
    int r_count = 0,l_count = 0,m_count = 0;
    for (int i = 0; i<size;i++){
        if (buffer_arr[i] < pivot){
            larr[l_count] = buffer_arr[i];
            l_count++;
        }
        else if (buffer_arr[i] == pivot){
            marr[m_count] = buffer_arr[i];
            m_count++;
        }
        else {
            rarr[r_count] = buffer_arr[i];
            r_count++;
        }
    }
    quicksort(larr,l_count);
    quicksort(rarr,r_count);
    int j = 0;
    for (int i = 0; i<l_count;i++){
        buffer_arr[j] = larr[i];
        j++;
    }
    for (int i = 0; i<m_count;i++){
        buffer_arr[j] = marr[i];
        j++;
    }
    for (int i = 0; i<r_count;i++){
        buffer_arr[j] = rarr[i];
        j++;
    }
}   

void insertionsort(int buffer_arr[], int size){
    int key;
    for (int i = 0; i<size;i++){
        int j = i-1;
        key = buffer_arr[i];
        while (buffer_arr[j]>key && j>=0)
        {
            buffer_arr[j+1] = buffer_arr[j];
            j -= 1;
        }
        buffer_arr[j+1] = key;
    }
}