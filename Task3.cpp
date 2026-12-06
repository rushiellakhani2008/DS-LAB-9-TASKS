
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

void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

Node* deleteLeaf(Node* root, int key) {
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteLeaf(root->left, key);

    else if (key > root->data)
        root->right = deleteLeaf(root->right, key);

    else {
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }
    }

    return root;
}

int main() {
    Node* root = NULL;

    int arr[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++) {
        root = insert(root, arr[i]);
    }

    cout << "Before deletion: ";
    inorder(root);

    int id;
    cout << "\nEnter leaf product ID to delete: ";
    cin >> id;

    root = deleteLeaf(root, id);

    cout << "After deletion: ";
    inorder(root);

    return 0;
}
