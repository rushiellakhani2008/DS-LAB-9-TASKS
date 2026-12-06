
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

Node* insert(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

bool search(Node* root, int key) {
    if (root == NULL)
        return false;

    if (root->data == key)
        return true;

    if (key < root->data)
        return search(root->left, key);

    else
        return search(root->right, key);
}

int main() {
    Node* root = NULL;

    int arr[] = {45, 25, 65, 15, 35, 55, 75};

    for (int i = 0; i < 7; i++) {
        root = insert(root, arr[i]);
    }

    int id;

    cout << "Enter book ID to search: ";
    cin >> id;

    if (search(root, id))
        cout << "Book exists in the library.";

    else
        cout << "Book does not exist in the library.";

    return 0;
}
