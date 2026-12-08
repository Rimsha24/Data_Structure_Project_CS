#include <iostream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
};

Student s[100] = {
    {101,"Ayesha Khan"}, {102,"Bilal Ahmed"},
    {103,"Hira Noor"}, {104,"Usman Raza"}
};
int countS = 4;

void displayStudents() {
    for(int i=0;i<countS;i++)
        cout << s[i].id << " - " << s[i].name << endl;
}

void bubbleSort() {
    for(int i=0;i<countS-1;i++)
        for(int j=0;j<countS-i-1;j++)
            if(s[j].id>s[j+1].id)
                swap(s[j],s[j+1]);
}

int linearSearch(int id) {
    for(int i=0;i<countS;i++)
        if(s[i].id==id) return i;
    return -1;
}

int binarySearch(int id) {
    bubbleSort();
    int l=0, r=countS-1;
    while(l<=r) {
        int m=(l+r)/2;
        if(s[m].id==id) return m;
        if(s[m].id<id) l=m+1;
        else r=m-1;
    }
    return -1;
}

// Singly Linked List: Lost Cards
class LostList {
    struct Node {
        int id;
        Node* next;
        Node(int x) { id=x; next=NULL; }
    };
    Node* head=NULL;

public:
    bool search(int id) {
        Node* t=head;
        while(t) {
            if(t->id==id) return true;
            t=t->next;
        }
        return false;
    }

    void add(int id) {
        if(search(id)) return;
        Node* n=new Node(id);
        n->next=head;
        head=n;
    }

    void remove(int id) {
        Node *t=head,*p=NULL;
        while(t && t->id!=id) {
            p=t; t=t->next;
        }
        if(!t) return;
        if(!p) head=t->next;
        else p->next=t->next;
        delete t;
    }

    void display() {
        Node* t=head;
        while(t) {
            cout<<t->id<<" ";
            t=t->next;
        }
        cout<<endl;
    }
};

// Doubly Linked List: Found Cards
class FoundList {
    struct Node {
        int id;
        Node *next,*prev;
        Node(int x) { id=x; next=prev=NULL; }
    };
    Node *head=NULL,*tail=NULL;

public:
    bool search(int id) {
        Node* t=head;
        while(t) {
            if(t->id==id) return true;
            t=t->next;
        }
        return false;
    }

    void add(int id) {
        if(search(id)) return;
        Node* n=new Node(id);
        if(!head) head=tail=n;
        else {
            tail->next=n;
            n->prev=tail;
            tail=n;
        }
    }

    void remove(int id) {
        Node* t=head;
        while(t && t->id!=id) t=t->next;
        if(!t) return;

        if(t->prev) t->prev->next=t->next;
        else head=t->next;

        if(t->next) t->next->prev=t->prev;
        else tail=t->prev;

        delete t;
    }

    void display() {
        Node* t=head;
        while(t) {
            cout<<t->id<<" ";
            t=t->next;
        }
        cout<<endl;
    }
};

// Stack: Admin Actions
class Stack {
    int a[100],top=-1;

public:
    bool isEmpty() { return top==-1; }

    void push(int id) {
        if(top<99) a[++top]=id;
    }

    void pop() {
        if(isEmpty()) cout<<"Stack empty\n";
        else cout<<"Removed action: "<<a[top--]<<endl;
    }

    void display() {
        for(int i=top;i>=0;i--)
            cout<<a[i]<<" ";
        cout<<endl;
    }
};

// Linked List Queue
class Queue {
    struct Node {
        int id;
        Node* next;
        Node(int x) { id=x; next=NULL; }
    };
    Node *front=NULL,*rear=NULL;

public:
    bool isEmpty() { return front==NULL; }

    void enqueue(int id) {
        Node* n=new Node(id);
        if(!rear) front=rear=n;
        else {
            rear->next=n;
            rear=n;
        }
    }

    void dequeue() {
        if(isEmpty()) {
            cout<<"Queue empty\n";
            return;
        }
        Node* t=front;
        cout<<"Processed ID: "<<t->id<<endl;
        front=front->next;
        if(!front) rear=NULL;
        delete t;
    }
};

// Circular Queue
class CircularQueue {
    int a[10],front=0,rear=-1,count=0;

public:
    void enqueue(int id) {
        if(count==10) {
            cout<<"Queue full\n";
            return;
        }
        rear=(rear+1)%10;
        a[rear]=id;
        count++;
    }

    void dequeue() {
        if(count==0) {
            cout<<"Queue empty\n";
            return;
        }
        cout<<"Returned card ID: "<<a[front]<<endl;
        front=(front+1)%10;
        count--;
    }

    void display() {
        for(int i=0;i<count;i++)
            cout<<a[(front+i)%10]<<" ";
        cout<<endl;
    }
};

// Priority Queue
class PriorityQueue {
    struct Node {
        int id,priority;
        Node* next;
        Node(int x,int p) {
            id=x; priority=p; next=NULL;
        }
    };
    Node* front=NULL;

public:
    void enqueue(int id,int p) {
        Node* n=new Node(id,p);
        if(!front || p<front->priority) {
            n->next=front;
            front=n;
        }
        else {
            Node* t=front;
            while(t->next && t->next->priority<=p)
                t=t->next;
            n->next=t->next;
            t->next=n;
        }
    }

    void dequeue() {
        if(!front) {
            cout<<"No priority requests\n";
            return;
        }
        Node* t=front;
        cout<<"Priority ID: "<<t->id<<endl;
        front=front->next;
        delete t;
    }

    void display() {
        Node* t=front;
        while(t) {
            cout<<t->id<<" ("<<t->priority<<") ";
            t=t->next;
        }
        cout<<endl;
    }
};

int main() {
    LostList lost;
    FoundList found;
    Stack actions;
    Queue normal,urgent;
    CircularQueue returned;
    PriorityQueue priority;

    int ch,id,p,pos;

    do {
        cout<<"\n===== STUDENT ID RECOVERY SYSTEM =====\n";
        cout<<"1. Display Students\n";
        cout<<"2. Linear Search\n";
        cout<<"3. Binary Search\n";
        cout<<"4. Bubble Sort\n";
        cout<<"5. Report Lost Card\n";
        cout<<"6. Record Found Card\n";
        cout<<"7. Display Lost Cards\n";
        cout<<"8. Display Found Cards\n";
        cout<<"9. Verify and Return Card\n";
        cout<<"10. Add Normal Request\n";
        cout<<"11. Add Urgent Request\n";
        cout<<"12. Process Normal Request\n";
        cout<<"13. Process Urgent Request\n";
        cout<<"14. Add Priority Request\n";
        cout<<"15. Process Priority Request\n";
        cout<<"16. Show Returned Cards\n";
        cout<<"17. Process Notification\n";
        cout<<"18. Show Admin Actions\n";
        cout<<"19. Remove Last Action\n";
        cout<<"0. Exit\nChoice: ";
        cin>>ch;

        switch(ch) {
        case 1:
            displayStudents();
            break;

        case 2:
        case 3:
            cout<<"Enter ID: ";
            cin>>id;
            pos=(ch==2)?linearSearch(id):binarySearch(id);
            if(pos==-1) cout<<"Student not found\n";
            else cout<<s[pos].name<<endl;
            break;

        case 4:
            bubbleSort();
            displayStudents();
            break;

        case 5:
            cout<<"Enter ID: ";
            cin>>id;
            if(linearSearch(id)!=-1) {
                lost.add(id);
                normal.enqueue(id);
                cout<<"Lost report added\n";
            }
            else cout<<"Invalid ID\n";
            break;

        case 6:
            cout<<"Enter found card ID: ";
            cin>>id;
            if(linearSearch(id)!=-1) {
                found.add(id);
                cout<<"Found card recorded\n";
            }
            else cout<<"Invalid ID\n";
            break;

        case 7:
            lost.display();
            break;

        case 8:
            found.display();
            break;

        case 9:
            cout<<"Enter ID: ";
            cin>>id;
            pos=linearSearch(id);
            if(pos!=-1 && lost.search(id) && found.search(id)) {
                cout<<"Card returned to "<<s[pos].name<<endl;
                lost.remove(id);
                found.remove(id);
                actions.push(id);
                returned.enqueue(id);
            }
            else cout<<"Verification failed\n";
            break;

        case 10:
            cin>>id;
            normal.enqueue(id);
            break;

        case 11:
            cin>>id;
            urgent.enqueue(id);
            break;

        case 12:
            normal.dequeue();
            break;

        case 13:
            urgent.dequeue();
            break;

        case 14:
            cout<<"Enter ID and priority (1=High, 2=Medium, 3=Low): ";
            cin>>id>>p;
            priority.enqueue(id,p);
            break;

        case 15:
            priority.dequeue();
            break;

        case 16:
            returned.display();
            break;

        case 17:
            returned.dequeue();
            break;

        case 18:
            actions.display();
            break;

        case 19:
            actions.pop();
            break;

        case 0:
            cout<<"Thank you!\n";
            break;

        default:
            cout<<"Invalid choice\n";
        }

    } while(ch!=0);

    return 0;
}
