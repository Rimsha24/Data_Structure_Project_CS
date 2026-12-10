
#include <iostream>
#include <string>
using namespace std;

// LINKED LIST CLASS
class Visitor
{
public:
    int id;
    string name;
    Visitor* next;

    Visitor(int i, string n)
    {
        id = i;
        name = n;
        next = NULL;
    }
};

class VisitorList
{
    Visitor* head;

public:
    VisitorList()
    {
        head = NULL;
    }

    void addVisitor()
    {
        int id;
        string name;

        cout << "Enter Visitor ID: ";
        cin >> id;

        cout << "Enter Visitor Name: ";
        cin >> name;

        Visitor* newNode = new Visitor(id, name);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            Visitor* temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }

        cout << "Visitor Added Successfully!\n";
    }

    void displayVisitors()
    {
        Visitor* temp = head;

        if (temp == NULL)
        {
            cout << "No Visitors Found!\n";
            return;
        }

        while (temp != NULL)
        {
            cout << "ID: " << temp->id;
            cout << " Name: " << temp->name << endl;

            temp = temp->next;
        }
    }

    void searchVisitor()
    {
        int id;

        cout << "Enter Visitor ID: ";
        cin >> id;

        Visitor* temp = head;

        while (temp != NULL)
        {
            if (temp->id == id)
            {
                cout << "Visitor Found: " << temp->name << endl;
                return;
            }

            temp = temp->next;
        }

        cout << "Visitor Not Found!\n";
    }
};

// STACK CLASS
class AttractionStack
{
    string attractions[5];
    int top;

public:
    AttractionStack()
    {
        top = -1;
    }

    void visitAttraction()
    {
        if (top == 4)
        {
            cout << "Stack is Full!\n";
            return;
        }

        string place;

        cout << "Enter Attraction Name: ";
        cin >> place;

        top++;
        attractions[top] = place;

        cout << "Attraction Added to History!\n";
    }

    void showHistory()
    {
        if (top == -1)
        {
            cout << "No Attraction History!\n";
            return;
        }

        for (int i = top; i >= 0; i--)
        {
            cout << attractions[i] << endl;
        }
    }

    void undoVisit()
    {
        if (top == -1)
        {
            cout << "Stack is Empty!\n";
        }
        else
        {
            cout << "Removed: " << attractions[top] << endl;
            top--;
        }
    }
};

// GRAPH CLASS
class ParkGraph
{
    int graph[5][5];

    string places[5] =
    {
        "Entrance",
        "Zoo",
        "Garden",
        "Lake",
        "FoodArea"
    };

public:
    ParkGraph()
    {
        int temp[5][5] =
        {
            {0, 1, 1, 0, 0},
            {1, 0, 0, 1, 0},
            {1, 0, 0, 1, 1},
            {0, 1, 1, 0, 1},
            {0, 0, 1, 1, 0}
        };

        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                graph[i][j] = temp[i][j];
            }
        }
    }

    void showGraph()
    {
        cout << "\n--- Park Connections ---\n";

        for (int i = 0; i < 5; i++)
        {
            cout << places[i] << " connected to: ";

            for (int j = 0; j < 5; j++)
            {
                if (graph[i][j] == 1)
                {
                    cout << places[j] << " ";
                }
            }

            cout << endl;
        }
    }
};

// MAIN FUNCTION
int main()
{
    VisitorList visitors;
    AttractionStack history;
    ParkGraph park;

    int choice;

    do
    {
        cout << "\n===== PARK MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Visitor\n";
        cout << "2. Display Visitors\n";
        cout << "3. Search Visitor\n";
        cout << "4. Visit Attraction\n";
        cout << "5. Show Attraction History\n";
        cout << "6. Undo Last Visit\n";
        cout << "7. Show Park Graph\n";
        cout << "8. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                visitors.addVisitor();
                break;

            case 2:
                visitors.displayVisitors();
                break;

            case 3:
                visitors.searchVisitor();
                break;

            case 4:
                history.visitAttraction();
                break;

            case 5:
                history.showHistory();
                break;

            case 6:
                history.undoVisit();
                break;

            case 7:
                park.showGraph();
                break;

            case 8:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}
