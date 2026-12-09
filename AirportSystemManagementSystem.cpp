#include <iostream>
#include <string>
using namespace std;

// Module 1: Anoosha (Linked List)
class Baggage
{
public:
    int tag;
    string owner;
    string destination;
    Baggage* next;

    Baggage(int t, string o, string d)
    {
        tag = t;
        owner = o;
        destination = d;
        next = NULL;
    }
};

class BaggageList
{
    Baggage* head;

public:
    BaggageList()
    {
        head = NULL;
    }

    void addBaggage()
    {
        int tag;
        string owner, dest;

        cout << "Enter Baggage Tag Number: ";
        cin >> tag;

        cout << "Enter Owner Name: ";
        cin >> owner;

        cout << "Enter Destination: ";
        cin >> dest;

        Baggage* newNode = new Baggage(tag, owner, dest);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            Baggage* temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }

        cout << "Baggage Added Successfully!\n";
    }

    void displayBaggage()
    {
        Baggage* temp = head;

        if (temp == NULL)
        {
            cout << "No Baggage Found!\n";
            return;
        }

        while (temp != NULL)
        {
            cout << "Tag: " << temp->tag;
            cout << " Owner: " << temp->owner;
            cout << " Destination: " << temp->destination << endl;

            temp = temp->next;
        }
    }

    void searchBaggage()
    {
        int tag;

        cout << "Enter Baggage Tag to Search: ";
        cin >> tag;

        Baggage* temp = head;

        while (temp != NULL)
        {
            if (temp->tag == tag)
            {
                cout << "Baggage Found! Owner: " << temp->owner<<endl;
                cout << " Destination: " << temp->destination << endl;
                return;
            }

            temp = temp->next;
        }

        cout << "Baggage Not Found!\n";
    }
};

//Module 2: Iqra (BST + Graph)
class TreeNode
{
public:
    int tag;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int t)
    {
        tag = t;
        left = NULL;
        right = NULL;
    }
};

class AirportSystem
{
    int graph[5][5];

    string terminals[5] =
    {
        "CheckIn",
        "Security",
        "GateA",
        "GateB",
        "Loading"
    };

    TreeNode* root;

    TreeNode* insert(TreeNode* node, int tag)
    {
        if (node == NULL)
        {
            return new TreeNode(tag);
        }

        if (tag < node->tag)
        {
            node->left = insert(node->left, tag);
        }
        else if (tag > node->tag)
        {
            node->right = insert(node->right, tag);
        }

        return node;
    }

    void inorder(TreeNode* node)
    {
        if (node == NULL)
        {
            return;
        }

        inorder(node->left);
        cout << node->tag << " ";
        inorder(node->right);
    }

public:
    AirportSystem()
    {
        root = NULL;

        int temp[5][5] =
        {
            {0, 1, 0, 0, 0},
            {0, 0, 1, 1, 0},
            {0, 0, 0, 0, 1},
            {0, 0, 0, 0, 1},
            {0, 0, 0, 0, 0}
        };

        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                graph[i][j] = temp[i][j];
            }
        }
    }

    void addSortedTag()
    {
        int tag;

        cout << "Enter Tag Number to Sort: ";
        cin >> tag;

        root = insert(root, tag);

        cout << "Tag Added to Sorted List!"<<endl;
    }

    void showSortedTags()
    {
        if (root == NULL)
        {
            cout << "No Sorted Tags Found!"<<endl;
            return;
        }

        cout << "Sorted Tags: ";
        inorder(root);
        cout << endl;
    }

    void showGraph()
    {
        cout << "\n--- Airport Route Map ---\n";

        for (int i = 0; i < 5; i++)
        {
            cout << terminals[i] << " -> ";

            for (int j = 0; j < 5; j++)
            {
                if (graph[i][j] == 1)
                {
                    cout << terminals[j] << " ";
                }
            }

            cout << endl;
        }
    }
};

// Module 3: Tatheer (Stack)
class ScanStack
{
    string scans[5];
    int top;

public:
    ScanStack()
    {
        top = -1;
    }

    void scanBaggage()
    {
        if (top == 4)
        {
            cout << "Scan History is Full!"<<endl;
            return;
        }

        string place;

        cout << "Enter Scanner Location: ";
        cin >> place;

        top++;
        scans[top] = place;

        cout << "Scan Recorded!"<<endl;
    }

    void showScans()
    {
        if (top == -1)
        {
            cout << "No Scan History!"<<endl;
            return;
        }

        for (int i = top; i >= 0; i--)
        {
            cout << scans[i] << endl;
        }
    }

    void undoScan()
    {
        if (top == -1)
        {
            cout << "Nothing to Undo!"<<endl;
        }
        else
        {
            cout << "Removed Scan: " << scans[top] << endl;
            top--;
        }
    }
};

//Main function
int main()
{
    BaggageList baggage;
    AirportSystem airport;
    ScanStack scans;

    int choice;

    do
    {
        cout << "\n===== SMART AIRPORT BAGGAGE SYSTEM =====\n";
        cout << "1. Add Baggage"<<endl;
        cout << "2. Display All Baggage"<<endl;
        cout << "3. Search Baggage by Tag"<<endl;
        cout << "4. Add Tag to Sorted List"<<endl;
        cout << "5. Show Sorted Tags"<<endl;
        cout << "6. Show Airport Route Map"<<endl;
        cout << "7. Scan Baggage"<<endl;
        cout << "8. Show Scan History"<<endl;
        cout << "9. Undo Last Scan"<<endl;
        cout << "10. Exit"<<endl;

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                baggage.addBaggage();
                break;

            case 2:
                baggage.displayBaggage();
                break;

            case 3:
                baggage.searchBaggage();
                break;

            case 4:
                airport.addSortedTag();
                break;

            case 5:
                airport.showSortedTags();
                break;

            case 6:
                airport.showGraph();
                break;

            case 7:
                scans.scanBaggage();
                break;

            case 8:
                scans.showScans();
                break;

            case 9:
                scans.undoScan();
                break;

            case 10:
                cout << "Thank You!"<<endl;
                break;

            default:
                cout << "Invalid Choice!"<<endl;
        }

    } while (choice != 10);

    return 0;
}
