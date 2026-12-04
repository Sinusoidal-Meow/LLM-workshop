#include <stdio.h>
#include <stdlib.h>

// AVL tree node
struct Node {
    int key;
    struct Node* left;
    struct Node* right;
    int height;
};

// Create a new node
struct Node* createNode(int x) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));

    node->key = x;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

// Get the height of a node
int height(struct Node* node) {
    if (node == NULL)
        return 0;

    return node->height;
}

// Get the balance factor of a node
int getBalance(struct Node* node) {
    if (node == NULL)
        return 0;

    return height(node->left) - height(node->right);
}

// Get the maximum of two values
int max(int a, int b) {
    return (a > b) ? a : b; 
}

// Perform a right rotation
struct Node* rightRotate(struct Node* y) {
    struct Node* x = y->left;
    struct Node* temp = x->right;

    x->right = y;
    y->left = temp;

    // Update heights
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

// Perform a left rotation
struct Node* leftRotate(struct Node* x) {
    struct Node* y = x->right;
    struct Node* temp = y->left;

    y->left = x;
    x->right = temp;

    // Update heights
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

// Insert a key into the AVL tree
struct Node* insertToAVL(struct Node* node, int key) {

    // Insert the key as in a normal BST
    if (node == NULL)
        return createNode(key);

    if (key < node->key)
        node->left = insertToAVL(node->left, key);
    else if (key > node->key)
        node->right = insertToAVL(node->right, key);
    else
        return node;

    // Update the height
    node->height = 1 + max(height(node->left), height(node->right));

    // Get the balance factor
    int balance = getBalance(node);

    // Left-Left case
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Right-Right case
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Left-Right case
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Left case
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Print preorder traversal
void preOrder(struct Node* root) {
    if (root == NULL)
        return;

    printf("%d ", root->key);
    preOrder(root->left);
    preOrder(root->right);
}

int main() {
    struct Node* root = NULL;

    root = insertToAVL(root, 10);
    root = insertToAVL(root, 20);
    root = insertToAVL(root, 30);
    root = insertToAVL(root, 40);
    root = insertToAVL(root, 50);
    root = insertToAVL(root, 25);

    // Print the preorder traversal
    preOrder(root);

    return 0;
}