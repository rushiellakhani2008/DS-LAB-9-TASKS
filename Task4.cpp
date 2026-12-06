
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

Node* deleteOneChild(Node* root, int key) {
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteOneChild(root->left, key);

    else if (key > root->data)
        root->right = deleteOneChild(root->right, key);

    else {
        if ((root->left == NULL && root->right != NULL) ||
            (root->left != NULL && root->right == NULL)) {

            Node* temp;

            if (root->left != NULL)
                temp = root->left;
            else
                temp = root->right;

            delete root;
            return temp;
        }
    }

    return root;
}

bool hasOneChild(Node* root, int key) {
    if (root == NULL)
        return false;

    if (key < root->data)
        return hasOneChild(root->left, key);

    else if (key > root->data)
        return hasOneChild(root->right, key);

    return (root->left == NULL && root->right != NULL) ||
           (root->left != NULL && root->right == NULL);
}

int main() {
    Node* root = NULL;

    int arr[] = {50, 30, 70, 20, 40, 60};

    for (int i = 0; i < 6; i++) {
        root = insert(root, arr[i]);
    }

    cout << "Before deletion: ";
    inorder(root);

    int id;
    cout << "\nEnter node with exactly one child: ";
    cin >> id;

    if (hasOneChild(root, id)) {
        root = deleteOneChild(root, id);

        cout << "After deletion: ";
        inorder(root);
    }
    else {
        cout << "Invalid node! Node must have exactly one child.";
    }

    return 0;
}
