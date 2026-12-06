
#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

int rotationCount = 0;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(Node* root) {
    if (root == NULL)
        return 0;

    return root->height;
}

int getBalance(Node* root) {
    if (root == NULL)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

void updateHeight(Node* root) {
    root->height = 1 + max(
        getHeight(root->left),
        getHeight(root->right)
    );
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    rotationCount++;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    rotationCount++;

    return y;
}

Node* insert(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    updateHeight(root);

    int bf = getBalance(root);

    // LL
    if (bf > 1 && value < root->left->data)
        return rightRotate(root);

    // RR
    if (bf < -1 && value > root->right->data)
        return leftRotate(root);

    // LR
    if (bf > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if (bf < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key);

    else if (key > root->data)
        root->right = deleteNode(root->right, key);

    else {
        if (root->left == NULL || root->right == NULL) {
            Node* temp = root->left ?
                         root->left : root->right;

            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    updateHeight(root);

    int bf = getBalance(root);

    // LL
    if (bf > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR
    if (bf > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if (bf < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL
    if (bf < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void displayBalance(Node* root) {
    if (root == NULL)
        return;

    displayBalance(root->left);

    cout << root->data
         << "(BF=" << getBalance(root) << ") ";

    displayBalance(root->right);
}

void displayStatus(Node* root, string operation,
                   int previousCount) {

    cout << "\nAfter " << operation << endl;

    if (root != NULL)
        cout << "Root Node: " << root->data << endl;
    else
        cout << "Tree is empty.\n";

    cout << "Height: " << getHeight(root) << endl;

    cout << "Balance Factors: ";
    displayBalance(root);

    cout << "\nRotations in this operation: "
         << rotationCount - previousCount << endl;

    cout << "Total Rotations: "
         << rotationCount << endl;

    cout << "--------------------------\n";
}

int main() {
    Node* root = NULL;

    int initial[] = {
        50, 30, 70, 20, 40, 60, 80,
        10, 25, 35, 45
    };

    cout << "INITIAL AVL TREE\n";

    for (int i = 0; i < 11; i++) {
        int previousCount = rotationCount;

        root = insert(root, initial[i]);

        displayStatus(root,
            "Insertion of " + to_string(initial[i]),
            previousCount);
    }

    int insertValues[] = {5, 15, 22, 27};

    cout << "\nADDITIONAL INSERTIONS\n";

    for (int i = 0; i < 4; i++) {
        int previousCount = rotationCount;

        root = insert(root, insertValues[i]);

        displayStatus(root,
            "Insertion of " + to_string(insertValues[i]),
            previousCount);
    }

    int previousCount = rotationCount;

    root = deleteNode(root, 80);

    displayStatus(root, "Deletion of 80", previousCount);

    int moreValues[] = {90, 100};

    for (int i = 0; i < 2; i++) {
        previousCount = rotationCount;

        root = insert(root, moreValues[i]);

        displayStatus(root,
            "Insertion of " + to_string(moreValues[i]),
            previousCount);
    }

    int deleteValues[] = {70, 60};

    for (int i = 0; i < 2; i++) {
        previousCount = rotationCount;

        root = deleteNode(root, deleteValues[i]);

        displayStatus(root,
            "Deletion of " + to_string(deleteValues[i]),
            previousCount);
    }

    cout << "\nFINAL TOTAL ROTATIONS: "
         << rotationCount << endl;

    return 0;
}
