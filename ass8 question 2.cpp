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

// Insert node into BST
Node* insert(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// (a) Recursive Search
bool recursiveSearch(Node* root, int key) {
    if (root == NULL)
        return false;

    if (root->data == key)
        return true;

    if (key < root->data)
        return recursiveSearch(root->left, key);

    return recursiveSearch(root->right, key);
}

// (a) Non-Recursive Search
bool iterativeSearch(Node* root, int key) {
    while (root != NULL) {
        if (root->data == key)
            return true;

        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return false;
}

// (b) Maximum Element
Node* findMax(Node* root) {
    if (root == NULL)
        return NULL;

    while (root->right != NULL)
        root = root->right;

    return root;
}

// (c) Minimum Element
Node* findMin(Node* root) {
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;

    return root;
}

// (d) Inorder Successor
Node* successor(Node* root, int key) {
    Node* succ = NULL;

    while (root != NULL) {
        if (key < root->data) {
            succ = root;
            root = root->left;
        }
        else if (key > root->data) {
            root = root->right;
        }
        else {
            if (root->right != NULL)
                succ = findMin(root->right);

            return succ;
        }
    }

    return NULL;
}

// (e) Inorder Predecessor
Node* predecessor(Node* root, int key) {
    Node* pred = NULL;

    while (root != NULL) {
        if (key > root->data) {
            pred = root;
            root = root->right;
        }
        else if (key < root->data) {
            root = root->left;
        }
        else {
            if (root->left != NULL)
                pred = findMax(root->left);

            return pred;
        }
    }

    return NULL;
}

void deleteTree(Node* root) {
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node* root = NULL;
    Node* result = NULL;

    int n, value, key, choice;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter node values: ";
    for (int i = 0; i < n; i++) {
        cin >> value;
        root = insert(root, value);
    }

    do {
        cout << "\n--- BST MENU ---\n";
        cout << "1. Recursive Search\n";
        cout << "2. Non-Recursive Search\n";
        cout << "3. Maximum Element\n";
        cout << "4. Minimum Element\n";
        cout << "5. Inorder Successor\n";
        cout << "6. Inorder Predecessor\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key: ";
                cin >> key;

                cout << (recursiveSearch(root, key)
                         ? "Element found"
                         : "Element not found") << endl;
                break;

            case 2:
                cout << "Enter key: ";
                cin >> key;

                cout << (iterativeSearch(root, key)
                         ? "Element found"
                         : "Element not found") << endl;
                break;

            case 3:
                result = findMax(root);

                if (result != NULL)
                    cout << "Maximum: " << result->data << endl;
                else
                    cout << "Tree is empty\n";
                break;

            case 4:
                result = findMin(root);

                if (result != NULL)
                    cout << "Minimum: " << result->data << endl;
                else
                    cout << "Tree is empty\n";
                break;

            case 5:
                cout << "Enter key: ";
                cin >> key;

                if (!iterativeSearch(root, key)) {
                    cout << "Node not found\n";
                    break;
                }

                result = successor(root, key);

                if (result != NULL)
                    cout << "Successor: " << result->data << endl;
                else
                    cout << "No successor exists\n";
                break;

            case 6:
                cout << "Enter key: ";
                cin >> key;

                if (!iterativeSearch(root, key)) {
                    cout << "Node not found\n";
                    break;
                }

                result = predecessor(root, key);

                if (result != NULL)
                    cout << "Predecessor: " << result->data << endl;
                else
                    cout << "No predecessor exists\n";
                break;

            case 7:
                cout << "Exiting program\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 7);

    deleteTree(root);

    return 0;
}
