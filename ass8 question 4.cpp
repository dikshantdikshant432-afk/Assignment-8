#include <iostream>
#include <climits>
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

bool isBST(Node* root, long long minValue, long long maxValue) {
    if (root == NULL)
        return true;

    if (root->data <= minValue || root->data >= maxValue)
        return false;

    return isBST(root->left, minValue, root->data) &&
           isBST(root->right, root->data, maxValue);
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

    if (isBST(root, LLONG_MIN, LLONG_MAX))
        cout << "Given binary tree is a BST\n";
    else
        cout << "Given binary tree is not a BST\n";

    deleteTree(root);

    return 0;
}
