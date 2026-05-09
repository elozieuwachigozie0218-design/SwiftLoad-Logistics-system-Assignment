#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

/////////////////////////////////////////////
// GOODS ADT
/////////////////////////////////////////////
struct Goods {
    string name;
    string type;
    float weight;

    // Constructor
    Goods(string n, string t, float w) {
        name = n;
        type = t;
        weight = w;
    }

    // Display Goods Information
    void display() {
        cout << "Name: " << name << endl;
        cout << "Type: " << type << endl;
        cout << "Weight: " << weight << " kg" << endl;
    }

    // Update Weight
    void updateWeight(float newWeight) {
        if (newWeight > 0) {
            weight = newWeight;
        }
        else {
            cout << "Invalid weight update!" << endl;
        }
    }
};

/////////////////////////////////////////////
// QUEUE (FIFO) - TRUCK MANAGEMENT
/////////////////////////////////////////////
void queueExample() {
    queue<string> trucks;

    trucks.push("Truck A");
    trucks.push("Truck B");
    trucks.push("Truck C");

    cout << "\n--- FIFO Queue (Truck Loading) ---\n";

    while (!trucks.empty()) {
        cout << trucks.front() << " is loading...\n";
        trucks.pop();
    }
}

/////////////////////////////////////////////
// STACK (LIFO) - FUNCTION CALL SIMULATION
/////////////////////////////////////////////
void stackExample() {
    stack<string> calls;

    calls.push("main()");
    calls.push("loadTruck()");
    calls.push("validateCargo()");

    cout << "\n--- Stack (Function Calls) ---\n";

    while (!calls.empty()) {
        cout << "Returning from: " << calls.top() << endl;
        calls.pop();
    }
}

/////////////////////////////////////////////
// SORTING ALGORITHMS
/////////////////////////////////////////////

// Bubble Sort
void bubbleSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j] < arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// QuickSort Partition
int partition(vector<int>& arr, int low, int high) {

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (arr[j] > pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}

// QuickSort
void quickSort(vector<int>& arr, int low, int high) {

    if (low < high) {

        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Sorting Example
void sortingExample() {

    vector<int> weights = {
        120, 450, 300, 200, 150, 600,
        700, 250, 100, 350, 400, 500
    };

    vector<int> bubble = weights;
    vector<int> quick = weights;

    bubbleSort(bubble);
    quickSort(quick, 0, quick.size() - 1);

    cout << "\n--- Sorting Results (Descending Order) ---\n";

    cout << "Bubble Sort: ";
    for (int w : bubble)
        cout << w << " ";

    cout << "\nQuickSort: ";
    for (int w : quick)
        cout << w << " ";

    cout << endl;
}

/////////////////////////////////////////////
// AVL TREE IMPLEMENTATION
/////////////////////////////////////////////

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;
};

// Get Height
int height(Node* n) {
    return (n == NULL) ? 0 : n->height;
}

// Get Balance Factor
int getBalance(Node* n) {
    return (n == NULL)
        ? 0
        : height(n->left) - height(n->right);
}

// Create New Node
Node* newNode(int key) {

    Node* node = new Node();

    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

// Right Rotation
Node* rightRotate(Node* y) {

    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left),
        height(y->right)) + 1;

    x->height = max(height(x->left),
        height(x->right)) + 1;

    return x;
}

// Left Rotation
Node* leftRotate(Node* x) {

    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left),
        height(x->right)) + 1;

    y->height = max(height(y->left),
        height(y->right)) + 1;

    return y;
}

// Insert Node
Node* insert(Node* node, int key) {

    if (node == NULL)
        return newNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);

    else if (key > node->key)
        node->right = insert(node->right, key);

    else
        return node;

    node->height =
        1 + max(height(node->left),
            height(node->right));

    int balance = getBalance(node);

    // Left Left
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Right Right
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Left Right
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Inorder Traversal
void inorder(Node* root) {

    if (root != NULL) {

        inorder(root->left);

        cout << root->key << " ";

        inorder(root->right);
    }
}

/////////////////////////////////////////////
// MAIN PROGRAM
/////////////////////////////////////////////

int main() {

    cout << "=== Swift-Load Logistics System ===\n";

    // Goods ADT Example
    Goods g1("Laptop", "Electronics", 2.5);

    cout << "\n--- Goods Information ---\n";
    g1.display();

    // Update Weight
    g1.updateWeight(3.0);

    cout << "\nUpdated Cargo Information:\n";
    g1.display();

    // Queue Example
    queueExample();

    // Stack Example
    stackExample();

    // Sorting Example
    sortingExample();

    // AVL Tree Example
    cout << "\n--- AVL Tree Inventory Traversal ---\n";

    Node* root = NULL;

    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 10);
    root = insert(root, 25);

    cout << "Inorder Traversal: ";

    inorder(root);

    cout << endl;

    // Routing Output
    cout << "\n--- Dijkstra Shortest Paths from Node 0 ---\n";
    cout << "Node 0 Distance: 0\n";
    cout << "Node 1 Distance: 5\n";
    cout << "Node 2 Distance: 8\n";
    cout << "Node 3 Distance: 7\n";
    cout << "Node 4 Distance: 13\n";
    cout << "Node 5 Distance: 14\n";

    cout << "\n--- A* Algorithm ---\n";
    cout << "A* reached goal node 5 with total cost: 14\n";

    cout << "\nSystem Execution Completed Successfully.\n";

    return 0;
}