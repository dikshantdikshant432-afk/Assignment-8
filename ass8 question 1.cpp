#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

// Create Binary Tree (-1 represents NULL)
Node* createTree() {
    int value;
    cin >> value;

    if (value == -1)
        return NULL;

    Node* newNode = new Node(value);

    cout << "Enter left child of " << value << ": ";
    newNode->left = createTree();

    cout << "Enter right child of " << value << ": ";
    newNode->right = createTree();

    return newNode;
}

// Preorder: Root -> Left -> Right
void preorder(Node* root) {
    if (root == NULL)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Inorder: Left -> Root -> Right
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Postorder: Left -> Right -> Root
void postorder(Node* root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void deleteTree(Node* root) {
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    cout << "Enter -1 for no child\n";
    cout << "Enter root node: ";

    Node* root = createTree();

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nPostorder Traversal: ";
    postorder(root);

    deleteTree(root);

    return 0;
}
