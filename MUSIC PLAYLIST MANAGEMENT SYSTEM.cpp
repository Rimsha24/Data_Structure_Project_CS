#include <iostream>
using namespace std;

class Node
{
public:
    string song;
    Node* next;
    Node* prev;

    Node(string s)
    {
        song = s;
        next = NULL;
        prev = NULL;
    }
};

class MusicPlaylist
{
    Node* head;
    Node* tail;
    Node* current;

public:
    MusicPlaylist()
    {
        head = tail = current = NULL;
    }

    void addSong(string s)
    {
        Node* n = new Node(s);

        if (head == NULL)
            head = tail = current = n;
        else
        {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
        cout << "Song Added!\n";
    }

    void display()
    {
        Node* temp = head;

        while (temp != NULL)
        {
            cout << temp->song << endl;
            temp = temp->next;
        }
    }

    void nextSong()
    {
        if (current != NULL && current->next != NULL)
        {
            current = current->next;
            cout << "Playing: " << current->song << endl;
        }
        else
            cout << "No Next Song!\n";
    }

    void previousSong()
    {
        if (current != NULL && current->prev != NULL)
        {
            current = current->prev;
            cout << "Playing: " << current->song << endl;
        }
        else
            cout << "No Previous Song!\n";
    }
};

// Queue using Linked List
class Queue
{
    Node* front;
    Node* rear;

public:
    Queue()
    {
        front = rear = NULL;
    }

    void enqueue(string s)
    {
        Node* n = new Node(s);

        if (rear == NULL)
            front = rear = n;
        else
        {
            rear->next = n;
            rear = n;
        }

        cout << "Song Added to Queue!\n";
    }

    void dequeue()
    {
        if (front == NULL)
        {
            cout << "Queue is Empty!\n";
            return;
        }

        Node* temp = front;
        cout << "Playing: " << front->song << endl;

        front = front->next;

        if (front == NULL)
            rear = NULL;

        delete temp;
    }
};

int main()
{
    MusicPlaylist p;
    Queue q;

    int choice;
    string song;

    do
    {
        cout << "\n1. Add Song";
        cout << "\n2. Display Playlist";
        cout << "\n3. Next Song";
        cout << "\n4. Previous Song";
        cout << "\n5. Add to Queue";
        cout << "\n6. Play Queue Song";
        cout << "\n0. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Song: ";
            cin >> song;
            p.addSong(song);
            break;

        case 2:
            p.display();
            break;

        case 3:
            p.nextSong();
            break;

        case 4:
            p.previousSong();
            break;

        case 5:
            cout << "Enter Song: ";
            cin >> song;
            q.enqueue(song);
            break;

        case 6:
            q.dequeue();
            break;

        case 0:
            cout << "Good Bye!";
            break;

        default:
            cout << "Invalid Choice!";
        }

    } while (choice != 0);

    return 0;
}
