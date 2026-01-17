#include<iostream>
#include<fstream>
#include<string>
using namespace std;

class Train {
public:
    int trainNo;
    string name;
    string source;
    string destination;
    string departureTime;
    int totalSeats;
    int availableSeats;
};
int stringToInt(string s) {
    int num = 0;
    for (int i = 0; i < s.length(); i++) {
        num = num * 10 + (s[i] - '0');
    }
    return num;
}

void searchTrains(string userSource, string userDestination) {
    ifstream file("trains.txt");
    if (!file) {
        cout << "Error: file is not opened !" << endl;
        return;
    }

    bool found = false;
    cout << "Available Trains from " << userSource << " to " << userDestination << ":" << endl;

    while (!file.eof()) {
        Train t;
        string temp;

        getline(file, temp, ',');
        if (temp == "") {
            break;
        }
        t.trainNo = stringToInt(temp);

        getline(file, t.name, ',');
        getline(file, t.source, ',');
        getline(file, t.destination, ',');
        getline(file, t.departureTime, ',');
        getline(file, temp, ',');
        t.totalSeats = stringToInt(temp);
        getline(file, temp);
        t.availableSeats = stringToInt(temp);

        if (t.source == userSource && t.destination == userDestination) {
            cout << t.trainNo << " - " << t.name << " Departure: " << t.departureTime << " Seats Available: " << t.availableSeats << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No trains found from " << userSource << " to " << userDestination << endl;
    }

    file.close();
}
class Node {
public:
    string PNR;
    string name;
    int age;
    string gender;
    int trainNo;
    string seatNo;
    string status;
    Node* next;

    Node(string pnr, string n, int a, string g, int tNo, string sNo, string st) {
        PNR = pnr;
        name = n;
        age = a;
        gender = g;
        trainNo = tNo;
        seatNo = sNo;
        status = st;
        next = nullptr;
    }
};
class LinkedList {
public:
    Node* head;
    LinkedList() { head = nullptr; }

    void insertAtEnd(Node* n) {
        if (head == nullptr) {
            head = n;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = n;
        }
    }

    void display() {
        if (head != nullptr) {
            Node* temp = head;
            while (temp != nullptr) {
                cout << temp->PNR << " - " << temp->name << " Train: " << temp->trainNo << " Seat: " << temp->seatNo << " Status: " << temp->status << endl;
                temp = temp->next;
            }
        } else {
            cout << "No bookings found." << endl;
        }
    }

    void deleteBooking(string pnr) {
        if (head == nullptr) {
            return;
        }

        Node* temp = head;
        Node* prev = nullptr;

        if (temp != nullptr && temp->PNR == pnr) {
            head = temp->next;
            delete temp;
            return;
        }

        while (temp != nullptr && temp->PNR != pnr) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            return;
        }

        prev->next = temp->next;
        delete temp;
    }
};
class QueueNode {
public:
    string PNR;
    string name;
    int age;
    string gender;
    int trainNo;
    QueueNode* next;

    QueueNode(string p, string n, int a, string g, int tNo) {
        PNR = p;
        name = n;
        age = a;
        gender = g;
        trainNo = tNo;
        next = nullptr;
    }
};

class Queue {
public:
    QueueNode* front;
    QueueNode* rear;

    Queue() {
        front = nullptr;
        rear = nullptr;
    }

    void enqueue(QueueNode* n) {
        if (rear == nullptr) {
            front = rear = n;
        } else {
            rear->next = n;
            rear = n;
        }
    }

    void display() {
        if (front != nullptr) {
            QueueNode* temp = front;
            cout << "Waiting List:" << endl;

            while (temp != nullptr) {
                cout << temp->PNR << " - " << temp->name << " | Train: " << temp->trainNo << endl;
                temp = temp->next;
            }
        } else {
            cout << "Waiting List is empty." << endl;
        }
    }
};
class StackNode {
public:
    string action;
    StackNode* next;

    StackNode(string a) {
        action = a;
        next = nullptr;
    }
};

class Stack {
public:
    StackNode* top;

    Stack() {
        top = nullptr;
    }

    void push(string action) {
        StackNode* n = new StackNode(action);
        n->next = top;
        top = n;
    }

    void display() {
        if (top != nullptr) {
            cout << "History (Last First):" << endl;
            StackNode* temp = top;
            while (temp != nullptr) {
                cout << temp->action << endl;
                temp = temp->next;
            }
        } else {
            cout << "No history found." << endl;
        }
    }
};

class BSTNode {
public:
    string PNR;
    BSTNode* left;
    BSTNode* right;

    BSTNode(string pnr) {
        PNR = pnr;
        left = nullptr;
        right = nullptr;
    }
};
class BST {
public:
    BSTNode* root;

    BST() {
        root = nullptr;
    }

    void insert(string pnr) {
        root = insertNode(root, pnr);
    }

    BSTNode* insertNode(BSTNode* node, string pnr) {
        if (node == nullptr) {
            return new BSTNode(pnr);
        }
        if (pnr < node->PNR) {
            node->left = insertNode(node->left, pnr);
        } else if (pnr > node->PNR) {
            node->right = insertNode(node->right, pnr);
        }
        return node;
    }

    void deleteBooking(string pnr) {
        root = deleteNode(root, pnr);
    }

    BSTNode* deleteNode(BSTNode* root, string pnr) {
        if (root == nullptr) {
            return root;
        }

        if (pnr < root->PNR) {
            root->left = deleteNode(root->left, pnr);
        } else if (pnr > root->PNR) {
            root->right = deleteNode(root->right, pnr);
        } else {
            if (root->left == nullptr) {
                BSTNode* temp = root->right;
                delete root;
                return temp;
            } else if (root->right == nullptr) {
                BSTNode* temp = root->left;
                delete root;
                return temp;
            }

            BSTNode* temp = minValueNode(root->right);
            root->PNR = temp->PNR;
            root->right = deleteNode(root->right, temp->PNR);
        }
        return root;
    }

    BSTNode* minValueNode(BSTNode* node) {
        BSTNode* current = node;
        while (current && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }
};

void cancelTicket(LinkedList& list, BST& bst, Stack& history) {
    string pnr;
    cout << "Enter PNR to cancel: ";
    cin >> pnr;

    bst.deleteBooking(pnr);
    list.deleteBooking(pnr);

    history.push("Cancelled Ticket PNR: " + pnr);

    cout << "Ticket with PNR " << pnr << " has been cancelled." << endl;
}

void bookTicket(LinkedList& list, Queue& waitingList, Stack& history, BST& bst) {
    string name, gender, pnr;
    int age, trainNo;

    cout << "Enter Passenger Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter Age: ";
    cin >> age;

    cout << "Enter Gender (M/F): ";
    cin.ignore();
    getline(cin, gender);

    cout << "Enter Train Number: ";
    cin >> trainNo;

    cout << "Enter PNR: ";
    cin.ignore();
    getline(cin, pnr);

    int seatsAvailable = 1;
    string seatNo = "S" + pnr;

    if (seatsAvailable > 0) {
        Node* passenger = new Node(pnr, name, age, gender, trainNo, seatNo, "Confirmed");
        list.insertAtEnd(passenger);
        bst.insert(pnr);

        ofstream file("bookings.txt", ios::app);
        file << pnr << "," << name << "," << age << "," << gender
             << "," << trainNo << "," << seatNo << ",Confirmed" << endl;
        file.close();

        cout << "Ticket Booked Successfully!" << endl;
        history.push("Booked Ticket PNR: " + pnr);
    } else {
        QueueNode* waitPassenger = new QueueNode(pnr, name, age, gender, trainNo);
        waitingList.enqueue(waitPassenger);

        cout << "No seats available. Added to Waiting List." << endl;
        history.push("Added to Waiting PNR: " + pnr);
    }
}
int main() {
    LinkedList bookingList;
    Queue waitingList;
    Stack history;
    BST bst;

    string source, destination;
    cout << "Enter Source Station: ";
    cin >> source;
    cout << "Enter Destination Station: ";
    cin >> destination;

    searchTrains(source, destination);

    int choice;
    do {
        cout << "2. Book Ticket" << endl;
        cout << "3. Show Confirmed Bookings" << endl;
        cout << "4. Show Waiting List" << endl;
        cout << "5. Show History (Stack)" << endl;
        cout << "6. Cancel Ticket" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 2) {
            bookTicket(bookingList, waitingList, history, bst);
        } else if (choice == 3) {
            bookingList.display();
        } else if (choice == 4) {
            waitingList.display();
        } else if (choice == 5) {
            history.display();
        } else if (choice == 6) {
            cancelTicket(bookingList, bst, history);
        }
    } while (choice != 0);

    cout << "Thank you for using the Railway Ticket Reservation System." << endl;
    return 0;
}
