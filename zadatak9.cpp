#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SUCCESS 0
#define ERR_FILE -1
#define ERR_MEM -2
#define COUNT 10 
#define MIN_VAL 11
#define MAX_VAL 89

typedef struct treeNode* TreePtr;
typedef struct treeNode {
    int value;
    TreePtr leftChild;
    TreePtr rightChild;
} TreeNode;

TreePtr createNode(int val);
TreePtr addElement(TreePtr current, int val);
int sumAndReplace(TreePtr current);
void exportInorder(TreePtr current, int depth, FILE* fp);
TreePtr freeAll(TreePtr current);

int main()
{
    TreePtr root = NULL;
    FILE* outFile = NULL;
    int i = 0;

    srand((unsigned int)time(NULL));

    outFile = fopen("stablo_ispis.txt", "w");
    if (!outFile) {
        perror("Greska pri otvaranju datoteke");
        return ERR_FILE;
    }

    
    for (i = 0; i < COUNT; i++) {
        int randomNum = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
        root = addElement(root, randomNum);
        if (!root) {
            fclose(outFile);
            return ERR_MEM;
        }
    }

    fprintf(outFile, "Inorder prije funkcije replace:\n");
    exportInorder(root, 0, outFile);

    sumAndReplace(root);

    fprintf(outFile, "\nInorder nakon funkcije replace:\n");
    exportInorder(root, 0, outFile);

    fclose(outFile);
    root = freeAll(root);

    return SUCCESS;
}

TreePtr createNode(int val)
{
    TreePtr newNode = (TreePtr)malloc(sizeof(TreeNode));
    if (!newNode) {
        printf("Neuspjela alokacija memorije!\n");
        return NULL;
    }

    newNode->value = val;
    newNode->leftChild = NULL;
    newNode->rightChild = NULL;

    return newNode;
}

TreePtr addElement(TreePtr current, int val)
{
    if (current == NULL) {
        return createNode(val);
    }

    // Prema Slici 1: veci ili jednaki idu lijevo, manji desno //
    if (val >= current->value) {
        current->leftChild = addElement(current->leftChild, val);
    }
    else {
        current->rightChild = addElement(current->rightChild, val);
    }

    return current;
}

int sumAndReplace(TreePtr current)
{
    int oldValue = 0;
    int leftSum = 0;
    int rightSum = 0;

    if (current == NULL) {
        return 0;
    }

    oldValue = current->value;
    leftSum = sumAndReplace(current->leftChild);
    rightSum = sumAndReplace(current->rightChild);

    current->value = leftSum + rightSum;

    return oldValue + current->value;
}

void exportInorder(TreePtr current, int depth, FILE* fp)
{
    int k = 0;

    if (current == NULL) {
        return;
    }

    exportInorder(current->leftChild, depth + 1, fp);

    for (k = 0; k < depth; k++) {
        fprintf(fp, "\t");
    }
    fprintf(fp, "%d\n", current->value);

    exportInorder(current->rightChild, depth + 1, fp);
}

TreePtr freeAll(TreePtr current)
{
    if (current != NULL) {
        freeAll(current->leftChild);
        freeAll(current->rightChild);
        free(current);
    }
    return NULL;
}

