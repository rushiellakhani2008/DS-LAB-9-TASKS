
#include <iostream>
#include <queue>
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

// Insert into normal BST
Node* insert(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Calculate height
int height(Node* root) {
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + max(leftHeight, rightHeight);
}

// Calculate balance factor
int balanceFactor(Node* root) {
    if (root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

// Display balance factor of every node
void displayBalance(Node* root) {
    if (root == NULL)
        return;

    displayBalance(root->left);

    cout << root->data
         << "(BF=" << balanceFactor(root) << ") ";

    displayBalance(root->right);
}

// Count original nodes
int countNodes(Node* root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Step 1: Convert BST into a right-skewed vine
void createVine(Node*& root) {
    Node dummy(0);
    dummy.right = root;

    Node* tail = &dummy;
    Node* rest = tail->right;

    while (rest != NULL) {

        if (rest->left != NULL) {

            Node* temp = rest->left;

            rest->left = temp->right;
            temp->right = rest;

            tail->right = temp;

            rest = temp;
        }
        else {
            tail = rest;
            rest = rest->right;
        }
    }

    root = dummy.right;
}

// Step 2: Compress vine using left rotations
void compress(Node*& root, int count) {
    Node dummy(0);
    dummy.right = root;

    Node* scanner = &dummy;

    for (int i = 0; i < count; i++) {

        Node* child = scanner->right;

        if (child == NULL || child->right == NULL)
            break;

        Node* grandchild = child->right;

        scanner->right = grandchild;

        child->right = grandchild->left;
        grandchild->left = child;

        scanner = grandchild;
    }

    root = dummy.right;
}

// Day-Stout-Warren conversion
void convertToAVL(Node*& root, int n) {

    if (root == NULL || n <= 1)
        return;

    // Convert into vine
    createVine(root);

    // Find largest perfect tree size
    int m = 1;

    while (m <= n)
        m = 2 * m + 1;

    m = (m - 1) / 2;

    // First compression
    compress(root, n - m);

    // Further compressions
    while (m > 1) {
        m = m / 2;
        compress(root, m);
    }
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Level order traversal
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

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }

        cout << endl;
    }
}

// Verify AVL property
bool isAVL(Node* root) {
    if (root == NULL)
        return true;

    int bf = balanceFactor(root);

    if (bf < -1 || bf > 1)
        return false;

    return isAVL(root->left) &&
           isAVL(root->right);
}

int main() {
    Node* root = NULL;

    int arr[] = {
        100, 90, 80, 70, 60,
        50, 40, 30, 20, 10
    };

    int n = 10;

    // Construct original BST
    for (int i = 0; i < n; i++) {
        root = insert(root, arr[i]);
    }

    cout << "ORIGINAL BST\n";

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nOriginal Height: "
         << height(root);

    cout << "\nBalance Factors: ";
    displayBalance(root);

    cout << "\n\nConverting BST into AVL Tree...\n";

    // Convert existing BST using rotations
    convertToAVL(root, n);

    cout << "\nFINAL AVL TREE\n";

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\n\nFinal Height: "
         << height(root);

    cout << "\nBalance Factors: ";
    displayBalance(root);

    cout << "\n\nLevel Order Traversal:\n";
    levelOrder(root);

    // Verification
    cout << "\nAVL Verification: ";

    if (isAVL(root))
        cout << "AVL Property Maintained";
    else
        cout << "AVL Property Violated";

    cout << "\nOriginal Nodes: " << n;

    cout << "\nFinal Nodes: "
         << countNodes(root);

    return 0;
}
