#include <iostream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    int marks[5];
};

struct Node {
    Student data;
    Node* next;
    Node* prev;
};

class LinkedList {
public:
    Node* head = nullptr;
    void add(Student s) {
        Node* n = new Node{s, nullptr, nullptr};
        if (!head) head = n;
        else {
            Node* t = head;
            while (t->next) t = t->next;
            t->next = n;
            n->prev = t;
        }
    }
    void display() {
        for (Node* t = head; t; t = t->next)
            cout << t->data.roll << " " << t->data.name << endl;
    }
};

class Stack {
    Student arr[100];
    int top = -1;
public:
    void push(Student s) { if (top < 99) arr[++top] = s; }
    Student pop() { return (top >= 0) ? arr[top--] : Student{-1, ""}; }
    bool empty() { return top == -1; }
};

class Queue {
    int arr[100];
    int f = 0, r = -1;
public:
    void enqueue(int token) { if (r < 99) arr[++r] = token; }
    int dequeue() { return (f <= r) ? arr[f++] : -1; }
    void display() {
        for (int i = f; i <= r; i++) cout << arr[i] << " ";
        cout << endl;
    }
};

struct BSTNode {
    Student data;
    BSTNode* left;
    BSTNode* right;
};

class BST {
public:
    BSTNode* root = nullptr;	
    BSTNode* insert(BSTNode* r, Student s) {
        if (!r) return new BSTNode{s, nullptr, nullptr};
        (s.roll < r->data.roll) ? r->left = insert(r->left, s) : r->right = insert(r->right, s);
        return r;
    }
    BSTNode* search(BSTNode* r, int roll) {
        if (!r || r->data.roll == roll) return r;
        return (roll < r->data.roll) ? search(r->left, roll) : search(r->right, roll);
    }
};

class HashTable {
    Student table[100];
    bool filled[100] = {};
public:
    int hashFunc(int roll) { return roll % 100; }
    void insert(Student s) { table[hashFunc(s.roll)] = s; filled[hashFunc(s.roll)] = true; }
    Student search(int roll) { return (filled[hashFunc(roll)]) ? table[hashFunc(roll)] : Student{-1, ""}; }
};

class Graph {
    int adj[6][6] = {};
public:
    void addEdge(int u, int v) { adj[u][v] = adj[v][u] = 1; }
    void bfs(int start) {
        bool visited[6] = {};
        int q[10], f = 0, r = 0;
        q[r++] = start;
        visited[start] = true;
        while (f < r) {
            int u = q[f++];
            cout << u << " ";
            for (int v = 0; v < 6; v++)
                if (adj[u][v] && !visited[v]) visited[v] = true, q[r++] = v;
        }
        cout << endl;
    }
};

void quickSort(Student arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high].marks[0], i = low - 1;
        for (int j = low; j < high; j++)
            if (arr[j].marks[0] > pivot) swap(arr[++i], arr[j]);
        swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int binarySearch(Student arr[], int n, int roll) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (arr[mid].roll == roll) return mid;
        (arr[mid].roll < roll) ? l = mid + 1 : r = mid - 1;
    }
    return -1;
}

int main() {
    LinkedList list;
    Stack undoStack;
    Queue tokenQueue;
    BST bst;
    HashTable ht;
    Graph campus;

    int n;
    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Student s;
        cout << "Enter roll number: ";
        cin >> s.roll;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, s.name);
        cout << "Enter marks for 5 subjects: ";
        for (int j = 0; j < 5; j++) cin >> s.marks[j];

        list.add(s);
        bst.root = bst.insert(bst.root, s);
        ht.insert(s);
    }

    cout << "Students:" << endl;
    list.display();

    int token;
    cout << "Enter number of tokens: ";
    cin >> token;
    for (int i = 0; i < token; i++) {
        int t;
        cout << "Enter token " << i + 1 << ": ";
        cin >> t;
        tokenQueue.enqueue(t);
    }

    cout << "Queue: ";
    tokenQueue.display();

    campus.addEdge(0, 1);
    campus.addEdge(1, 2);
    campus.addEdge(2, 3);

    cout << "Campus BFS: ";
    campus.bfs(0);

    Student arr[n];
    Node* t = list.head;
    for (int i = 0; i < n; i++) {
        arr[i] = t->data;
        t = t->next;
    }

    quickSort(arr, 0, n - 1);
    cout << "Sorted by Marks:" << endl;
    for (int i = 0; i < n; i++) cout << arr[i].name << " " << arr[i].marks[0] << endl;

    int roll;
    cout << "Enter roll number to search: ";
    cin >> roll;
    int idx = binarySearch(arr, n, roll);
    if (idx != -1) cout << "Found at index " << idx << endl;
    else cout << "Not found" << endl;

    return 0;
}
