
#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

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

int height(Node* root) {
    if (root == NULL)
        return 0;

    return root->height;
}

int balanceFactor(Node* root) {
    if (root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

int maxValue(int a, int b) {
    return (a > b) ? a : b;
}

void updateHeight(Node* root) {
    root->height = 1 + maxValue(
        height(root->left),
        height(root->right)
    );
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node* rebalance(Node* root, vector<string>& rotations) {
    if (root == NULL)
        return root;

    updateHeight(root);

    int bf = balanceFactor(root);

    if (bf > 1 && balanceFactor(root->left) >= 0) {
        rotations.push_back("LL at " + to_string(root->data));
        return rightRotate(root);
    }

    if (bf > 1 && balanceFactor(root->left) < 0) {
        rotations.push_back("LR at " + to_string(root->data));
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && balanceFactor(root->right) <= 0) {
        rotations.push_back("RR at " + to_string(root->data));
        return leftRotate(root);
    }

    if (bf < -1 && balanceFactor(root->right) > 0) {
        rotations.push_back("RL at " + to_string(root->data));
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* insert(Node* root, int value, vector<string>& rotations) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value, rotations);

    else if (value > root->data)
        root->right = insert(root->right, value, rotations);

    else
        return root;

    return rebalance(root, rotations);
}

Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int key, vector<string>& rotations) {
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key, rotations);

    else if (key > root->data)
        root->right = deleteNode(root->right, key, rotations);

    else {
        if (root->left == NULL || root->right == NULL) {
            Node* temp = root->left ? root->left : root->right;

            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(
            root->right, temp->data, rotations
        );
    }

    return rebalance(root, rotations);
}

void displayBalance(Node* root) {
    if (root == NULL)
        return;

    displayBalance(root->left);

    cout << root->data << "(BF="
         << balanceFactor(root) << ") ";

    displayBalance(root->right);
}

void showRotations(vector<string>& rotations) {
    if (rotations.empty()) {
        cout << "No rotation required.\n";
    }
    else {
        for (int i = 0; i < rotations.size(); i++)
            cout << rotations[i] << endl;
    }
}

void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void levelOrder(Node* root) {
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int count = q.size();

        while (count--) {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left)
                q.push(current->left);

            if (current->right)
                q.push(current->right);
        }

        cout << endl;
    }
}

int main() {
    Node* root = NULL;

    int arr[] = {
        45, 25, 65, 15, 35, 55,
        75, 10, 20, 30, 40, 5
    };

    cout << "AVL INSERTION\n";

    for (int i = 0; i < 12; i++) {
        vector<string> rotations;

        cout << "\nInserting: " << arr[i] << endl;

        root = insert(root, arr[i], rotations);

        cout << "Balance Factors: ";
        displayBalance(root);

        cout << "\nRotations:\n";
        showRotations(rotations);
    }

    int del[] = {75, 65, 55};

    cout << "\nAVL DELETION\n";

    for (int i = 0; i < 3; i++) {
        vector<string> rotations;

        cout << "\nDeleting: " << del[i] << endl;

        root = deleteNode(root, del[i], rotations);

        cout << "Balance Factors: ";
        displayBalance(root);

        cout << "\nRotations:\n";
        showRotations(rotations);
    }

    cout << "\nFINAL AVL TREE\n";

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\n\nLevel Order Traversal:\n";
    levelOrder(root);

    cout << "\nTree Height: " << height(root);

    return 0;
}
