#include <iostream>
#include <string>
using namespace std;

const int SLOTS = 5;
const int MAX_WAITING = 20;
const int MAX_EXITS = 20;

struct Vehicle {
    string number;
    string owner;
    int slot;
    Vehicle* next;
};

struct WaitingVehicle {
    string number;
    string owner;
};

Vehicle* parkedHead = 0;
string slots[SLOTS];
WaitingVehicle waiting[MAX_WAITING];

int frontIndex = 0;
int rearIndex = -1;
int waitingCount = 0;

string recentExits[MAX_EXITS];
int topIndex = -1;

void addRecord(const string& number, const string& owner, int slot) {
    Vehicle* newVehicle = new Vehicle;
    newVehicle->number = number;
    newVehicle->owner = owner;
    newVehicle->slot = slot;
    newVehicle->next = parkedHead;
    parkedHead = newVehicle;
}

int findFreeSlot() {
    for (int i = 0; i < SLOTS; i++) {
        if (slots[i].empty()) {
            return i;
        }
    }
    return -1;
}

bool vehicleExists(const string& number) {
    for (int i = 0; i < SLOTS; i++) {
        if (slots[i] == number) {
            return true;
        }
    }

    for (int i = 0; i < waitingCount; i++) {
        int index = (frontIndex + i) % MAX_WAITING;
        if (waiting[index].number == number) {
            return true;
        }
    }

    return false;
}

bool enqueue(const string& number, const string& owner) {
    if (waitingCount == MAX_WAITING) {
        return false;
    }

    rearIndex = (rearIndex + 1) % MAX_WAITING;
    waiting[rearIndex].number = number;
    waiting[rearIndex].owner = owner;
    waitingCount++;
    return true;
}

WaitingVehicle dequeue() {
    WaitingVehicle vehicle;

    vehicle.number = "";
    vehicle.owner = "";

    if (waitingCount == 0) {
        return vehicle;
    }

    vehicle = waiting[frontIndex];
    frontIndex = (frontIndex + 1) % MAX_WAITING;
    waitingCount--;

    return vehicle;
}

void removeRecord(const string& number) {
    Vehicle* current = parkedHead;
    Vehicle* previous = 0;

    while (current != 0 && current->number != number) {
        previous = current;
        current = current->next;
    }

    if (current == 0) {
        return;
    }

    if (previous == 0) {
        parkedHead = current->next;
    } else {
        previous->next = current->next;
    }

    delete current;
}

void recordExit(const string& number) {
    if (topIndex < MAX_EXITS - 1) {
        topIndex++;
        recentExits[topIndex] = number;
    } else {
        for (int i = 1; i < MAX_EXITS; i++) {
            recentExits[i - 1] = recentExits[i];
        }
        recentExits[MAX_EXITS - 1] = number;
    }
}

void parkVehicle() {
    string number;
    string owner;

    cout << "Vehicle number: ";
    cin >> number;

    if (vehicleExists(number)) {
        cout << "This vehicle is already parked or waiting.\n";
        return;
    }

    cout << "Owner name (one word): ";
    cin >> owner;

    int slot = findFreeSlot();

    if (slot == -1) {
        if (enqueue(number, owner)) {
            cout << "Parking full. Vehicle added to waiting queue.\n";
        } else {
            cout << "Parking and waiting queue are full. Vehicle was not added.\n";
        }
        return;
    }

    slots[slot] = number;
    addRecord(number, owner, slot + 1);

    cout << "Parked at slot " << slot + 1 << ".\n";
}

void exitVehicle() {
    string number;

    cout << "Vehicle number to exit: ";
    cin >> number;

    int slot = -1;

    for (int i = 0; i < SLOTS; i++) {
        if (slots[i] == number) {
            slot = i;
            break;
        }
    }

    if (slot == -1) {
        cout << "Vehicle not found in the parking lot.\n";
        return;
    }

    slots[slot] = "";
    removeRecord(number);
    recordExit(number);

    cout << "Vehicle exited.\n";

    if (waitingCount > 0) {
        WaitingVehicle next = dequeue();

        slots[slot] = next.number;
        addRecord(next.number, next.owner, slot + 1);

        cout << "Next waiting vehicle " << next.number
             << " assigned slot " << slot + 1 << ".\n";
    }
}

void display() {
    cout << "\n--- Parking Slots ---\n";

    for (int i = 0; i < SLOTS; i++) {
        cout << "Slot " << i + 1 << ": ";

        if (slots[i].empty()) {
            cout << "Empty\n";
        } else {
            cout << slots[i] << "\n";
        }
    }

    cout << "Waiting vehicles: ";

    for (int i = 0; i < waitingCount; i++) {
        int index = (frontIndex + i) % MAX_WAITING;
        cout << waiting[index].number << " ";
    }

    cout << "\n";
}

void deleteAllRecords() {
    while (parkedHead != 0) {
        Vehicle* next = parkedHead->next;
        delete parkedHead;
        parkedHead = next;
    }
}

int main() {
    int choice;

    do {
        cout << "\n=== SMART PARKING MANAGEMENT ===\n"
             << "1. Park vehicle\n"
             << "2. Vehicle exit\n"
             << "3. Display parking\n"
             << "4. Show most recent exit\n"
             << "0. Exit\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            break;
        }

        if (choice == 1) {
            parkVehicle();
        } else if (choice == 2) {
            exitVehicle();
        } else if (choice == 3) {
            display();
        } else if (choice == 4) {
            if (topIndex == -1) {
                cout << "No exit history.\n";
            } else {
                cout << "Last exited: " << recentExits[topIndex] << "\n";
            }
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    deleteAllRecords();
    return 0;
}