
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

int maxValue(int a, int b) {
    return (a > b) ? a : b;
}

void updateHeight(Node* root) {
    root->height = 1 + maxValue(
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

Node* rebalance(Node* root, vector<string>& events) {
    if (root == NULL)
        return root;

    updateHeight(root);

    int bf = getBalance(root);

    // LL Case
    if (bf > 1 && getBalance(root->left) >= 0) {
        events.push_back("LL Rotation at node " +
                         to_string(root->data));

        return rightRotate(root);
    }

    // LR Case
    if (bf > 1 && getBalance(root->left) < 0) {
        events.push_back("LR Rotation at node " +
                         to_string(root->data));

        root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    // RR Case
    if (bf < -1 && getBalance(root->right) <= 0) {
        events.push_back("RR Rotation at node " +
                         to_string(root->data));

        return leftRotate(root);
    }

    // RL Case
    if (bf < -1 && getBalance(root->right) > 0) {
        events.push_back("RL Rotation at node " +
                         to_string(root->data));

        root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    return root;
}

Node* insert(Node* root, int value,
             vector<string>& events) {

    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value, events);

    else if (value > root->data)
        root->right = insert(root->right, value, events);

    else
        return root;

    return rebalance(root, events);
}

Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int key,
                 vector<string>& events) {

    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key, events);

    else if (key > root->data)
        root->right = deleteNode(root->right, key, events);

    else {

        // Node with no child or one child
        if (root->left == NULL || root->right == NULL) {

            Node* temp;

            if (root->left != NULL)
                temp = root->left;
            else
                temp = root->right;

            delete root;

            return temp;
        }

        // Node with two children
        else {
            Node* temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteNode(
                root->right, temp->data, events
            );
        }
    }

    return rebalance(root, events);
}

void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void displayBalance(Node* root) {
    if (root == NULL)
        return;

    displayBalance(root->left);

    cout << root->data
         << "(BF=" << getBalance(root) << ") ";

    displayBalance(root->right);
}

void levelOrder(Node* root) {
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int size = q.size();

        while (size--) {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }

        cout << endl;
    }
}

void showEvents(vector<string>& events) {
    if (events.empty()) {
        cout << "No rotation required. Tree is balanced.\n";
    }
    else {
        for (int i = 0; i < events.size(); i++)
            cout << events[i] << endl;
    }
}

int main() {
    Node* root = NULL;

    int arr[] = {
        45, 25, 65, 15, 35, 55,
        75, 10, 20, 30, 40, 5
    };

    cout << "AVL TREE INSERTION\n";

    for (int i = 0; i < 12; i++) {

        vector<string> events;

        cout << "\nInserting: " << arr[i] << endl;

        root = insert(root, arr[i], events);

        cout << "Balance Factors: ";
        displayBalance(root);

        cout << endl;

        showEvents(events);
    }

    int del[] = {75, 65, 55};

    cout << "\nAVL TREE DELETION\n";

    for (int i = 0; i < 3; i++) {

        vector<string> events;

        cout << "\nDeleting: " << del[i] << endl;

        root = deleteNode(root, del[i], events);

        cout << "Balance Factors: ";
        displayBalance(root);

        cout << endl;

        showEvents(events);
    }

    cout << "\nFINAL AVL TREE\n";

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\n\nLevel Order Traversal:\n";
    levelOrder(root);

    return 0;
}
