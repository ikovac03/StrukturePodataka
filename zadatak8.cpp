#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define EXIT_SUCCESS 0
#define MALLOC_ERROR -1

struct _treeNode;
typedef struct _treeNode* Position;
typedef struct _treeNode {
	int value;
	Position left;
	Position right;
} TreeNode;

Position createNode(int value);
Position insertElement(Position root, int value);
Position searchElement(Position root, int value);
Position findMax(Position root);
Position deleteElement(Position root, int value);
int printInorder(Position root);
int printPreorder(Position root);
int printPostorder(Position root);
int getTreeHeight(Position root);
int printLevel(Position root, int level);
int printLevelorder(Position root);
int freeTree(Position root);

int main()
{
	Position root = NULL;
	Position found = NULL;
	int choice = 0;
	int val = 0;

	do {
		printf("\n--- BINARNO STABLO PRETRAZIVANJA ---\n");
		printf("1. Unos novog elementa\n");
		printf("2. Ispis - Inorder\n");
		printf("3. Ispis - Preorder\n");
		printf("4. Ispis - Postorder\n");
		printf("5. Ispis - Level order\n");
		printf("6. Pronalazenje elementa\n");
		printf("7. Brisanje elementa\n");
		printf("0. Izlaz\n");
		printf("Odabir: ");
		if (scanf("%d", &choice) != 1) {
			while (getchar() != '\n');
			continue;
		}

		switch (choice) {
		case 1:
			printf("Unesite vrijednost: ");
			scanf("%d", &val);
			root = insertElement(root, val);
			break;

		case 2:
			if (root == NULL) printf("Stablo je prazno.\n");
			else {
				printf("Inorder: ");
				printInorder(root);
				printf("\n");
			}
			break;

		case 3:
			if (root == NULL) printf("Stablo je prazno.\n");
			else {
				printf("Preorder: ");
				printPreorder(root);
				printf("\n");
			}
			break;

		case 4:
			if (root == NULL) printf("Stablo je prazno.\n");
			else {
				printf("Postorder: ");
				printPostorder(root);
				printf("\n");
			}
			break;

		case 5:
			if (root == NULL) printf("Stablo je prazno.\n");
			else {
				printf("Level order: ");
				printLevelorder(root);
				printf("\n");
			}
			break;

		case 6:
			printf("Unesite element za pretragu: ");
			scanf("%d", &val);
			found = searchElement(root, val);
			if (found != NULL)
				printf("Element %d je pronaden u stablu.\n", found->value);
			else
				printf("Element %d ne postoji u stablu.\n", val);
			break;

		case 7:
			printf("Unesite element za brisanje: ");
			scanf("%d", &val);
			root = deleteElement(root, val);
			break;

		case 0:
			freeTree(root);
			root = NULL;
			printf("Memorija oslobodena. Izlaz iz programa.\n");
			break;

		default:
			printf("Neispravan unos, pokusajte ponovno.\n");
			break;
		}
	} while (choice != 0);

	return EXIT_SUCCESS;
}

Position createNode(int value)
{
	Position newNode = (Position)malloc(sizeof(TreeNode));
	if (newNode == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return NULL;
	}

	newNode->value = value;
	newNode->left = NULL;
	newNode->right = NULL;

	return newNode;
}

Position insertElement(Position root, int value)
{
	if (root == NULL) {
		return createNode(value);
	}

	if (value < root->value) {
		root->left = insertElement(root->left, value);
	}
	else if (value > root->value) {
		root->right = insertElement(root->right, value);
	}
	else {
		printf("Element %d vec postoji u stablu!\n", value);
	}

	return root;
}

Position searchElement(Position root, int value)
{
	if (root == NULL || root->value == value) {
		return root;
	}

	if (value < root->value) {
		return searchElement(root->left, value);
	}

	return searchElement(root->right, value);
}

Position findMax(Position root)
{
	if (root == NULL) return NULL;

	while (root->right != NULL) {
		root = root->right;
	}

	return root;
}

Position deleteElement(Position root, int value)
{
	Position temp = NULL;

	if (root == NULL) {
		printf("Element %d nije pronaden za brisanje.\n", value);
		return NULL;
	}

	if (value < root->value) {
		root->left = deleteElement(root->left, value);
	}
	else if (value > root->value) {
		root->right = deleteElement(root->right, value);
	}
	else {
		// Slucaj 1: Cvor ima dvoje djece (zamjena s najvecim u lijevom podstablu)
		if (root->left != NULL && root->right != NULL) {
			temp = findMax(root->left);
			root->value = temp->value;
			root->left = deleteElement(root->left, temp->value);
		}
		// Slucaj 2: Cvor ima jedno dijete ili nema djece
		else {
			temp = root;
			if (root->left == NULL) {
				root = root->right;
			}
			else {
				root = root->left;
			}
			free(temp);
		}
	}

	return root;
}

int printInorder(Position root)
{
	if (root != NULL) {
		printInorder(root->left);
		printf("%d ", root->value);
		printInorder(root->right);
	}
	return EXIT_SUCCESS;
}

int printPreorder(Position root)
{
	if (root != NULL) {
		printf("%d ", root->value);
		printPreorder(root->left);
		printPreorder(root->right);
	}
	return EXIT_SUCCESS;
}

int printPostorder(Position root)
{
	if (root != NULL) {
		printPostorder(root->left);
		printPostorder(root->right);
		printf("%d ", root->value);
	}
	return EXIT_SUCCESS;
}

int getTreeHeight(Position root)
{
	int leftHeight = 0;
	int rightHeight = 0;

	if (root == NULL) {
		return 0;
	}

	leftHeight = getTreeHeight(root->left);
	rightHeight = getTreeHeight(root->right);

	return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

int printLevel(Position root, int level)
{
	if (root == NULL) {
		return EXIT_SUCCESS;
	}

	if (level == 1) {
		printf("%d ", root->value);
	}
	else if (level > 1) {
		printLevel(root->left, level - 1);
		printLevel(root->right, level - 1);
	}

	return EXIT_SUCCESS;
}

int printLevelorder(Position root)
{
	int height = getTreeHeight(root);
	int i = 0;

	for (i = 1; i <= height; i++) {
		printLevel(root, i);
	}

	return EXIT_SUCCESS;
}

int freeTree(Position root)
{
	if (root == NULL) {
		return EXIT_SUCCESS;
	}

	freeTree(root->left);
	freeTree(root->right);
	free(root);

	return EXIT_SUCCESS;
}