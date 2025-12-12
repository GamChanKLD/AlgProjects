#include "../include/third.h"

int THIRDLAB()
{
    NodeList *head = NULL;
    printf("Введите количество элементов в списке: ");
    int count;
    scanf("%d", &count);
    
    for (int i = 0; i < count; i++) {
        int value;
        printf("Введите элемент %d: ", i + 1);
        scanf("%d", &value);
        addLast(&head, value);
    }
    
    printList(head);

    printf("Введите значение элемента, после которого нужно удалить: ");
    int q_value;
    scanf("%d", &q_value);
    
    NodeList* q = head;
    while (q != NULL && q->value != q_value) {
        q = q->next;
    }
    
    if (q != NULL) {
        delete_after(q);
        printf("Список после удаления: ");
        printList(head);
    } else {
        printf("Элемент со значением %d не найден в списке\n", q_value);
    }
    
    freeList(head);
    
    return 0;
}

void delete_after(NodeList* q) {
    if (q == NULL) {
        printf("Ошибка: передан NULL указатель\n");
        return;
    }
    
    if (q->next == NULL) {
        printf("Невозможно удалить - после указанного элемента нет следующего элемента\n");
        return;
    }
    
    NodeList* node_to_delete = q->next;

    q->next = node_to_delete->next;

    free(node_to_delete);
}

NodeList* createListNode(int value) 
{
    NodeList* newNode = (NodeList*)malloc(sizeof(NodeList));
    if (newNode == NULL) {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void addLast(NodeList** head, int data) 
{
    NodeList* newNode = createListNode(data); 
    
    if (*head == NULL) {
        *head = newNode;
        return;
    }

    NodeList* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
}

void printList(NodeList* head) {
    NodeList* current = head;
    printf("Список: ");
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

void freeList(NodeList* head) 
{
    NodeList* current = head;
    while (current != NULL) {
        NodeList* temp = current;
        current = current->next;
        free(temp);
    }
}