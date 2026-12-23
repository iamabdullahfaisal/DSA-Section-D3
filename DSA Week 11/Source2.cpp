
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Insert function
Node* insert(Node* root, int value) {
    if (root == NULL) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Find minimum recursively
int findMin(Node* root) {
    if (root->left == NULL)
        return root->data;

    return findMin(root->left);
}

// Find maximum recursively
int findMax(Node* root) {
    if (root->right == NULL)
        return root->data;

    return findMax(root->right);
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 80);

    cout << "BST: ";
    inorder(root);

    cout << "\nMinimum value: " << findMin(root);
    cout << "\nMaximum value: " << findMax(root);

    return 0;
}
