#include "../include/fourth.h"

int FOURTHLAB() {
    srand(time(NULL)); 
    
    int maxNodes, maxValue;
    
    printf("Введите максимальное количество узлов в дереве: ");
    scanf("%d", &maxNodes);
    
    printf("Введите максимальное значение ключа: ");
    scanf("%d", &maxValue);
    
    struct Node* root = generateRandomBST(maxNodes, maxValue);
    
    printf("\nСгенерированное бинарное дерево поиска:\n");
    printTree(root, NULL, 0);
    printf("\n");

    int result = countBalancedNodesWrapper(root);
    printf("Количество вершин с равными высотами поддеревьев: %d\n", result);

    freeTree(&root);

    return 0;
}

struct Node* createNode(int key) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int countBalancedNodes(struct Node* root, int* totalCount) {
    if (root != NULL) {
        int leftHeight = countBalancedNodes(root->left, totalCount);
        int rightHeight = countBalancedNodes(root->right, totalCount);

        if (leftHeight == rightHeight) {
            (*totalCount)++;
        }
        return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    }
}

int countBalancedNodesWrapper(struct Node* root) {
    int count = 0;
    countBalancedNodes(root, &count);
    return count;
}

void freeTree(struct Node** root) {
    if (*root != NULL) {

        freeTree(&(*root)->left);
        freeTree(&(*root)->right);
        free(*root);
        *root = NULL;
    }
}

void showTrunks(struct Trunk* p) {
    if (p == NULL) {
        return;
    }

    showTrunks(p->prev);
    printf("%s", p->str);
}

void printTree(struct Node* root, struct Trunk* prev, int isLeft) {
    if (root == NULL) {
        return;
    }

    char* prev_str = "     ";

    struct Trunk* trunk = (struct Trunk*)malloc(sizeof(struct Trunk)); 
    trunk->prev = prev;
    trunk->str = prev_str;

    printTree(root->right, trunk, true);

    if (!prev) {
        trunk->str = "-----";
    }
    else if (isLeft)
    {
        trunk->str = ".----";
        prev_str = "    |";
    }
    else {
        trunk->str = "`----";
        prev->str = prev_str;
    }

    showTrunks(trunk);
    printf(" %d\n", root->key);

    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "    |";

    printTree(root->left, trunk, false);
    free(trunk);
}

void insertBST(struct Node** root, int key) {
    if (*root == NULL) {
        *root = createNode(key);
    }
    else if (key < (*root)->key) {
        insertBST(&(*root)->left, key);
    }
    else if (key > (*root)->key) {
        insertBST(&(*root)->right, key);
    }
}

struct Node* generateRandomBST(int maxNodes, int maxValue) {
    if (maxNodes <= 0) {
        return NULL;
    }
    
    struct Node* root = NULL;
    int currentNodes = 0;

    int* values = (int*)malloc(maxNodes * sizeof(int)); /*явно указываем тип данных переменной, чтобы компилятор знал,
                                                             что по этому адресу будут храниться целые числа*/        
    int generatedCount = 0;
    while (generatedCount < maxNodes && generatedCount < maxValue) {
        int newValue = rand() % maxValue + 1;
        int isDuplicate = false;

        for (int i = 0; i < generatedCount; i++) {
            if (values[i] == newValue) {
                isDuplicate = true;
                break;
            }
        }
        
        if (!isDuplicate) {
            values[generatedCount] = newValue;
            generatedCount++;
        }
    }

    for (int i = generatedCount - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    for (int i = 0; i < generatedCount; i++) {
        insertBST(&root, values[i]);
    }
    
    free(values);
    return root;
}