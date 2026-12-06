
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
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

    return getHeight(root->left) -
           getHeight(root->right);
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

Node* rebalance(Node* root) {
    if (root == NULL)
        return root;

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

Node* insert(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    return rebalance(root);
}

// Recursive search function
Node* search(Node* root, int key) {
    if (root == NULL)
        return NULL;

    if (root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}

Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

// Delete any node and rebalance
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

        root->right = deleteNode(
            root->right, temp->data
        );
    }

    return rebalance(root);
}

// Return all leaf nodes in ascending order
// without modifying the original tree
void getLeafNodes(Node* root, vector<int>& leaves) {
    if (root == NULL)
        return;

    getLeafNodes(root->left, leaves);

    if (root->left == NULL && root->right == NULL)
        leaves.push_back(root->data);

    getLeafNodes(root->right, leaves);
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

    int initial[] = {
        40, 20, 60, 10, 30, 50, 70, 25, 35
    };

    for (int i = 0; i < 9; i++)
        root = insert(root, initial[i]);

    cout << "INITIAL AVL TREE: ";
    inorder(root);

    // Search operations
    int searchValues[] = {25, 55, 70};

    cout << "\n\nSEARCH RESULTS\n";

    for (int i = 0; i < 3; i++) {
        Node* result = search(root, searchValues[i]);

        if (result != NULL)
            cout << searchValues[i] << " Found\n";
        else
            cout << searchValues[i] << " Not Found\n";
    }

    // Delete root
    int rootValue = root->data;

    cout << "\nDeleting root: " << rootValue << endl;

    root = deleteNode(root, rootValue);

    cout << "After root deletion: ";
    inorder(root);

    // Insert additional values
    int moreValues[] = {15, 5, 65, 75, 80};

    cout << "\n\nINSERTING NEW VALUES\n";

    for (int i = 0; i < 5; i++) {
        root = insert(root, moreValues[i]);

        cout << "Inserted " << moreValues[i] << endl;
    }

    cout << "\nTree before leaf deletion: ";
    inorder(root);

    // Repeatedly delete qualifying leaf nodes
    cout << "\n\nDELETING LEAF NODES GREATER THAN 60\n";

    while (true) {
        vector<int> leaves;

        getLeafNodes(root, leaves);

        bool deleted = false;

        for (int i = 0; i < leaves.size(); i++) {
            if (leaves[i] > 60) {
                cout << "Deleting leaf: "
                     << leaves[i] << endl;

                root = deleteNode(root, leaves[i]);

                deleted = true;
                break;
            }
        }

        if (!deleted)
            break;
    }

    // Final tree
    cout << "\nFINAL AVL TREE\n";

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\n\nLevel Order Traversal:\n";
    levelOrder(root);

    cout << "\nTree Height: " << getHeight(root);

    // Display leaf nodes without modifying tree
    vector<int> finalLeaves;

    getLeafNodes(root, finalLeaves);

    cout << "\n\nLeaf Nodes in Ascending Order: ";

    for (int i = 0; i < finalLeaves.size(); i++)
        cout << finalLeaves[i] << " ";

    return 0;
}
