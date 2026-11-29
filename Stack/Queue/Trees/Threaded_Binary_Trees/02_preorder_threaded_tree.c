#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node* createNode(int data) {
    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->lthread = 1;
    newNode->rthread = 1;

    return newNode;
}

void createThreads(struct Node* root,
                   struct Node** prev) {
    if (root == NULL)
        return;

    if (root->lthread == 0)
        createThreads(root->left, prev);

    if (root->left == NULL) {
        root->lthread = 1;
        root->left = *prev;
    }

    if (*prev != NULL && (*prev)->right == NULL) {
        (*prev)->rthread = 1;
        (*prev)->right = root;
    }

    *prev = root;

    if (root->rthread == 0)
        createThreads(root->right, prev);
}

void preorder(struct Node* root) {
    struct Node* current = root;

    printf("Preorder Traversal: ");

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->lthread == 0) {
            current = current->left;
        }
        else if (current->rthread == 0) {
            current = current->right;
        }
        else {
            while (current != NULL &&
                   current->rthread == 1) {
                current = current->right;
            }

            if (current != NULL)
                current = current->right;
        }
    }

    printf("\n");
}

int main() {
    struct Node* root;
    struct Node* prev = NULL;

    root = createNode(10);
    root->left = createNode(5);
    root->right = createNode(15);

    root->lthread = 0;
    root->rthread = 0;

    root->left->left = createNode(3);
    root->left->right = createNode(7);

    root->left->lthread = 0;
    root->left->rthread = 0;

    createThreads(root, &prev);

    preorder(root);

    return 0;
}
