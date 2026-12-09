// =====================================================================
//  STUDENT DESK HELP SYSTEM  -  Week 1 to 14
//
//  PART 1: BACKEND  = data + logic (no menus, no forms)
//  PART 2: FRONTEND = menu + input/output (calls the backend)
//
//  TEAM DIVISION  (search "MEM 1", "MEM 2", "MEM 3" to find your part)
//  ---------------------------------------------------------------
//  MEM 1 : Backend  Week 1-5   Array, Searching, Sorting, Linked List,
//                              Doubly Linked List
//          Frontend            askNumber/askText + all Student screens
//  MEM 2 : Backend  Week 6-11  Stack, Queue, Circular Queue, BST
//          Frontend            Stack, History, Token and BST screens
//  MEM 3 : Backend  Week 12-14 Heap (priority queue), Graph (BFS/DFS)
//          Frontend            Help desk screens, Graph screen,
//                              Menu and main()
// =====================================================================
#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;
const int DEPT = 5;

// #####################################################################
//                         PART 1 : BACKEND
// #####################################################################

// =====================================================================
//  MEM 1 STARTS (Backend): Week 1 to Week 5
// =====================================================================

// ---------- WEEK 1 : Structure + Array (students) ----------
struct Student {
    int id;
    string name, department;
};
Student students[MAX];
int studentCount = 0;

// ---------- WEEK 2 : Linear Search + Binary Search ----------
int findStudent(int id) {                     // linear search: returns index or -1
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == id) return i;
    return -1;
}

bool addStudent(Student s) {                  // false if full or ID already exists
    if (studentCount == MAX || findStudent(s.id) != -1) return false;
    students[studentCount++] = s;
    return true;
}

bool removeStudent(int id) {                  // delete from array by shifting left
    int index = findStudent(id);
    if (index == -1) return false;
    for (int i = index; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--;
    return true;
}

int binarySearch(int id) {                    // array must be sorted first
    int low = 0, high = studentCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (students[mid].id == id) return mid;
        if (id < students[mid].id) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

// ---------- WEEK 3 : Sorting (Bubble Sort) ----------
void bubbleSort() {
    for (int i = 0; i < studentCount - 1; i++)
        for (int j = 0; j < studentCount - i - 1; j++)
            if (students[j].id > students[j + 1].id) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
}

// ---------- WEEK 4 : Singly Linked List (help requests) ----------
struct Request {
    int id, studentId, priority;              // priority: 1 normal, 2 important, 3 urgent
    string category, description, status;
    Request* next;
};
Request* requestHead = NULL;
int nextRequestId = 1;

Request* getRequest(int id) {
    for (Request* r = requestHead; r != NULL; r = r->next)
        if (r->id == id) return r;
    return NULL;
}

Request* addRequest(int studentId, string category, string description, int priority) {
    Request* r = new Request;
    r->id = nextRequestId++;
    r->studentId = studentId;
    r->category = category;
    r->description = description;
    r->priority = priority;
    r->status = "Pending";
    r->next = requestHead;                    // insert at front
    requestHead = r;
    return r;
}

int deleteRequest(int id) {                   // 0 = deleted, 1 = not found, 2 = not pending
    Request *cur = requestHead, *prev = NULL;
    while (cur != NULL && cur->id != id) { prev = cur; cur = cur->next; }
    if (cur == NULL) return 1;
    if (cur->status != "Pending") return 2;
    if (prev == NULL) requestHead = cur->next;
    else prev->next = cur->next;
    delete cur;
    return 0;
}

// ---------- WEEK 5 : Doubly Linked List (resolved history) ----------
struct History {
    int requestId;
    History *prev, *next;
};
History *historyHead = NULL, *historyTail = NULL;

void addHistory(int id) {                     // insert at the end
    History* h = new History;
    h->requestId = id;
    h->prev = historyTail;
    h->next = NULL;
    if (historyTail == NULL) historyHead = h;
    else historyTail->next = h;
    historyTail = h;
}

// =====================================================================
//  MEM 1 ENDS  |  MEM 2 STARTS (Backend): Week 6 to Week 11
// =====================================================================

// ---------- WEEK 6 : Stack (resolved requests, last in first out) ----------
int stackArr[MAX];
int stackTop = -1;

void stackPush(int id) {
    if (stackTop < MAX - 1) stackArr[++stackTop] = id;
}

int resolveRequest(int id) {                  // 0 = resolved, 1 = not found, 2 = already resolved
    Request* r = getRequest(id);
    if (r == NULL) return 1;
    if (r->status == "Resolved") return 2;
    r->status = "Resolved";
    stackPush(id);
    addHistory(id);
    return 0;
}

// ---------- WEEK 7 : Simple Queue (normal requests, first in first out) ----------
int normalQueue[MAX];
int qFront = 0, qRear = -1;

void queuePush(int id) {
    if (qRear < MAX - 1) normalQueue[++qRear] = id;
}

int queuePop() {                              // returns -1 if empty
    if (qFront > qRear) return -1;
    return normalQueue[qFront++];
}

// ---------- WEEK 8 : Circular Queue (service tokens) ----------
int tokens[MAX];
int cFront = -1, cRear = -1;

bool tokenAdd(int token) {
    if ((cRear + 1) % MAX == cFront) return false;        // full
    if (cFront == -1) cFront = 0;
    cRear = (cRear + 1) % MAX;
    tokens[cRear] = token;
    return true;
}

int tokenCall() {                             // returns -1 if empty
    if (cFront == -1) return -1;
    int token = tokens[cFront];
    if (cFront == cRear) cFront = cRear = -1;             // became empty
    else cFront = (cFront + 1) % MAX;
    return token;
}

// ---------- WEEK 9 + 10 : Binary Search Tree (insert, search) ----------
struct TreeNode {
    int id;
    TreeNode *left, *right;
};
TreeNode* studentTree = NULL;

void treeInsert(TreeNode*& root, int id) {
    if (root == NULL) {
        root = new TreeNode;
        root->id = id;
        root->left = root->right = NULL;
    }
    else if (id < root->id) treeInsert(root->left, id);
    else if (id > root->id) treeInsert(root->right, id);
}

bool treeSearch(TreeNode* root, int id) {
    if (root == NULL) return false;
    if (id == root->id) return true;
    if (id < root->id) return treeSearch(root->left, id);
    return treeSearch(root->right, id);
}

// ---------- WEEK 11 : BST Delete + Inorder Traversal ----------
void treeDelete(TreeNode*& root, int id) {
    if (root == NULL) return;
    if (id < root->id) treeDelete(root->left, id);
    else if (id > root->id) treeDelete(root->right, id);
    else if (root->left == NULL) {            // no left child
        TreeNode* old = root;
        root = root->right;
        delete old;
    } else if (root->right == NULL) {         // no right child
        TreeNode* old = root;
        root = root->left;
        delete old;
    } else {                                  // two children: use smallest of right side
        TreeNode* small = root->right;
        while (small->left != NULL) small = small->left;
        root->id = small->id;
        treeDelete(root->right, small->id);
    }
}

void inorder(TreeNode* root) {                // left, root, right = sorted order
    if (root == NULL) return;
    inorder(root->left);
    cout << root->id << " ";
    inorder(root->right);
}

// =====================================================================
//  MEM 2 ENDS  |  MEM 3 STARTS (Backend): Week 12 to Week 14
// =====================================================================

// ---------- WEEK 12 : Heap / Priority Queue (urgent requests) ----------
int heapArr[MAX];
int heapSize = 0;

int priorityOf(int id) {
    Request* r = getRequest(id);
    return r ? r->priority : 0;
}

void swapInt(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void heapPush(int id) {                       // add at end, then move UP
    if (heapSize == MAX) return;
    int i = heapSize++;
    heapArr[i] = id;
    while (i > 0 && priorityOf(heapArr[i]) > priorityOf(heapArr[(i - 1) / 2])) {
        swapInt(heapArr[i], heapArr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

int heapPop() {                               // remove top, then move last one DOWN
    if (heapSize == 0) return -1;
    int top = heapArr[0];
    heapArr[0] = heapArr[--heapSize];
    int i = 0;
    while (true) {
        int left = 2 * i + 1, right = 2 * i + 2, big = i;
        if (left < heapSize && priorityOf(heapArr[left]) > priorityOf(heapArr[big])) big = left;
        if (right < heapSize && priorityOf(heapArr[right]) > priorityOf(heapArr[big])) big = right;
        if (big == i) break;
        swapInt(heapArr[i], heapArr[big]);
        i = big;
    }
    return top;
}

void addToWaiting(Request* r) {               // urgent -> heap, others -> queue
    if (r->priority == 3) heapPush(r->id);
    else queuePush(r->id);
}

Request* serveNext() {                        // urgent first, then normal queue
    while (heapSize > 0 || qFront <= qRear) {
        int id = (heapSize > 0) ? heapPop() : queuePop();
        Request* r = getRequest(id);
        if (r != NULL && r->status == "Pending") {        // skip deleted / already served
            r->status = "In Progress";
            return r;
        }
    }
    return NULL;
}

// ---------- WEEK 13 + 14 : Graph (departments) : BFS and DFS ----------
string departments[DEPT] = {"Admissions", "Accounts", "Examination", "IT Support", "Library"};
int graph[DEPT][DEPT] = {
    {0, 1, 0, 0, 0},
    {1, 0, 1, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 1, 0, 1},
    {0, 0, 0, 1, 0}};

void bfs(int start) {                         // uses a queue, visits level by level
    bool visited[DEPT] = {false};
    int queue[DEPT], front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = true;
    while (front < rear) {
        int cur = queue[front++];
        cout << departments[cur] << " -> ";
        for (int i = 0; i < DEPT; i++)
            if (graph[cur][i] == 1 && !visited[i]) {
                visited[i] = true;
                queue[rear++] = i;
            }
    }
    cout << "END\n";
}

void dfs(int cur, bool visited[]) {           // uses recursion, goes deep first
    visited[cur] = true;
    cout << departments[cur] << " -> ";
    for (int i = 0; i < DEPT; i++)
        if (graph[cur][i] == 1 && !visited[i]) dfs(i, visited);
}


// #####################################################################
//                         PART 2 : FRONTEND
//            (menu, forms, messages - calls the backend above)
// #####################################################################

// =====================================================================
//  MEM 1 (Frontend): input helpers + Student screens
// =====================================================================

int askNumber(string text) {
    int n;
    cout << text;
    cin >> n;
    cin.ignore(10000, '\n');                  // remove leftover Enter
    return n;
}

string askText(string text) {
    string s;
    cout << text;
    getline(cin, s);
    return s;
}

// ---------- Student screens ----------
void registerStudentScreen() {
    cout << "===== STUDENT REGISTRATION =====\n";
    Student s;
    s.id = askNumber("Enter Student ID: ");
    s.name = askText("Enter Name: ");
    s.department = askText("Enter Department / Program: ");

    if (addStudent(s)) {
        treeInsert(studentTree, s.id);        // keep BST in sync
        cout << "Student registered successfully!\n";
    } else cout << "Storage full or this ID already exists.\n";
}

void showStudents() {
    if (studentCount == 0) { cout << "No students registered.\n"; return; }
    cout << "ID\tName\t\tDepartment\n";
    for (int i = 0; i < studentCount; i++)
        cout << students[i].id << "\t" << students[i].name << "\t\t" << students[i].department << "\n";
}

void showFoundStudent(int index) {
    if (index == -1) cout << "Student not found.\n";
    else cout << "Found: " << students[index].name << " | " << students[index].department << "\n";
}

void linearSearchScreen() {
    showFoundStudent(findStudent(askNumber("Enter student ID: ")));
}

void sortScreen() {
    bubbleSort();
    cout << "Students sorted by ID (Bubble Sort).\n";
    showStudents();
}

void binarySearchScreen() {
    if (studentCount == 0) { cout << "No students registered.\n"; return; }
    sortScreen();                             // binary search needs sorted data
    showFoundStudent(binarySearch(askNumber("Enter student ID to search: ")));
}

void deleteStudentScreen() {
    int id = askNumber("Enter student ID to delete: ");
    if (removeStudent(id)) {
        treeDelete(studentTree, id);
        cout << "Student deleted.\n";
    } else cout << "Student not found.\n";
}

// =====================================================================
//  MEM 2 STARTS (Frontend): Stack, History, Token and BST screens
// =====================================================================
// ---------- Data structure screens ----------
void stackScreen() {
    if (stackTop == -1) { cout << "No resolved requests.\n"; return; }
    cout << "Resolved requests (latest first): ";
    for (int i = stackTop; i >= 0; i--) cout << stackArr[i] << " ";
    cout << "\n";
}

void historyScreen() {
    if (historyHead == NULL) { cout << "No history available.\n"; return; }
    cout << "Resolved history (oldest to newest): ";
    for (History* h = historyHead; h != NULL; h = h->next) cout << h->requestId << " ";
    cout << "\n";
}

void tokenScreen() {
    cout << "1. Add token\n2. Call next token\n3. Show tokens\n";
    int choice = askNumber("Choice: ");
    if (choice == 1) {
        cout << (tokenAdd(askNumber("Enter token number: ")) ? "Token added.\n" : "Token queue is full.\n");
    } else if (choice == 2) {
        int token = tokenCall();
        if (token == -1) cout << "No tokens waiting.\n";
        else cout << "Now calling token " << token << "\n";
    } else if (choice == 3) {
        if (cFront == -1) { cout << "No tokens waiting.\n"; return; }
        cout << "Tokens: ";
        for (int i = cFront; ; i = (i + 1) % MAX) {
            cout << tokens[i] << " ";
            if (i == cRear) break;
        }
        cout << "\n";
    }
}

void bstScreen() {
    int id = askNumber("Enter student ID to search in BST: ");
    cout << (treeSearch(studentTree, id) ? "Student ID exists in BST.\n" : "Student ID not found in BST.\n");
    cout << "BST IDs in sorted order: ";
    inorder(studentTree);
    cout << "\n";
}

// =====================================================================
//  MEM 3 STARTS (Frontend): Help desk screens, Graph screen, Menu, main()
// =====================================================================
// ---------- Help desk screens ----------
void submitRequestScreen() {
    cout << "===== HELP REQUEST FORM =====\n";
    int sid = askNumber("Enter Student ID: ");
    if (findStudent(sid) == -1) { cout << "Please register this student first.\n"; return; }

    string category = askText("Category (Fee / Registration / Exam / ID Card / Other): ");
    string problem = askText("Describe your problem: ");
    int priority = askNumber("Priority (1 = Normal, 2 = Important, 3 = Urgent): ");
    if (priority < 1 || priority > 3) priority = 1;

    Request* r = addRequest(sid, category, problem, priority);
    addToWaiting(r);
    cout << "Request submitted! Your Request ID: " << r->id << "\n";
}

void showRequests() {
    if (requestHead == NULL) { cout << "No requests available.\n"; return; }
    cout << "Request ID | Student ID | Category | Priority | Status\n";
    for (Request* r = requestHead; r != NULL; r = r->next)
        cout << r->id << " | " << r->studentId << " | " << r->category
             << " | " << r->priority << " | " << r->status << "\n";
}

void serveScreen() {
    Request* r = serveNext();
    if (r == NULL) { cout << "No waiting requests.\n"; return; }
    cout << "Now serving request #" << r->id << " from student #" << r->studentId << "\n";
    cout << "Category: " << r->category << "\nProblem: " << r->description << "\n";
}

void resolveScreen() {
    int code = resolveRequest(askNumber("Enter request ID to mark resolved: "));
    if (code == 0) cout << "Request marked as resolved.\n";
    else if (code == 1) cout << "Request not found.\n";
    else cout << "Already resolved.\n";
}

void deleteRequestScreen() {
    int code = deleteRequest(askNumber("Enter request ID to delete: "));
    if (code == 0) cout << "Request deleted.\n";
    else if (code == 1) cout << "Request not found.\n";
    else cout << "Only pending requests can be deleted.\n";
}

void graphScreen() {
    for (int i = 0; i < DEPT; i++) cout << i << ". " << departments[i] << "\n";
    int start = askNumber("Enter starting department (0-4): ");
    if (start < 0 || start >= DEPT) { cout << "Invalid department.\n"; return; }

    cout << "BFS: ";
    bfs(start);
    bool visited[DEPT] = {false};
    cout << "DFS: ";
    dfs(start, visited);
    cout << "END\n";
}

// ---------- Main menu ----------
void showMenu() {
    cout << "\n==============================================\n"
         << "          STUDENT DESK HELP SYSTEM\n"
         << "==============================================\n"
         << " STUDENTS\n"
         << "  1. Register Student        2. View Students\n"
         << "  3. Find (Linear Search)    4. Sort by ID\n"
         << "  5. Find (Binary Search)   16. Delete Student\n"
         << "\n HELP DESK\n"
         << "  6. Submit Request          7. View Requests\n"
         << "  8. Serve Next Request      9. Mark Resolved\n"
         << " 10. Delete Pending Request\n"
         << "\n DATA STRUCTURES\n"
         << " 11. Resolved Stack         12. Resolved History\n"
         << " 13. Service Tokens         14. Departments (BFS/DFS)\n"
         << " 15. Search in BST\n"
         << "\n  0. Exit\n"
         << "----------------------------------------------\n"
         << "Enter your choice: ";
}

int main() {
    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {               // letters typed instead of number
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number.\n";
            choice = -1;
            continue;
        }
        cin.ignore(10000, '\n');
        cout << "\n";

        switch (choice) {
            case 1:  registerStudentScreen(); break;
            case 2:  showStudents();          break;
            case 3:  linearSearchScreen();    break;
            case 4:  sortScreen();            break;
            case 5:  binarySearchScreen();    break;
            case 6:  submitRequestScreen();   break;
            case 7:  showRequests();          break;
            case 8:  serveScreen();           break;
            case 9:  resolveScreen();         break;
            case 10: deleteRequestScreen();   break;
            case 11: stackScreen();           break;
            case 12: historyScreen();         break;
            case 13: tokenScreen();           break;
            case 14: graphScreen();           break;
            case 15: bstScreen();             break;
            case 16: deleteStudentScreen();   break;
            case 0:  cout << "Thank you for using Student Desk Help System!\n"; break;
            default: cout << "Invalid option. Choose 0 to 16.\n";
        }

        if (choice != 0) {
            cout << "\nPress Enter to return to the menu...";
            cin.get();
        }
    } while (choice != 0);

    return 0;
}
