// DSA Assignment 3: Emergency Ambulance Dispatch System (RR=79, T=7, U=9)
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string FULL_NAME = "YOUR FULL NAME";   // <-- change this
const string ROLL = "F24-0679";
const int RR = 79, T = 7, U = 9;
const int N = 8 + RR % 5;                    // 12

struct Record { string id, name, emergency, location; int priority; };
struct Node { Record r; Node *prev, *next; };

void banner() {
    time_t now = time(0); tm *t = localtime(&now);
    char d[20], c[20];
    strftime(d, 20, "%d-%m-%Y", t); strftime(c, 20, "%H:%M:%S", t);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\nASSIGNMENT 3\n"
         << "Student Name : " << FULL_NAME << "\nRoll Number  : " << ROLL
         << "\nDate         : " << d << "\nTime         : " << c
         << "\n========================================================\n";
}
void show(const Record &r) {
    cout << r.id << " | " << r.name << " | " << r.emergency << " | " << r.location << " | P" << r.priority << "\n";
}
void showList(Node *p) {
    if (!p) cout << "(empty)\n";
    for (; p; p = p->next) show(p->r);
}

class Queue {                // singly linked list, FIFO
    Node *head = nullptr, *tail = nullptr; int count = 0;
public:
    bool isEmpty() { return head == nullptr; }
    void enqueue(const Record &r) {
        Node *n = new Node{r, nullptr, nullptr};
        if (isEmpty()) head = tail = n; else { tail->next = n; tail = n; }
        count++;
    }
    void dequeue() {
        if (isEmpty()) { cout << "Queue is empty, cannot dequeue.\n"; return; }
        Node *n = head; head = head->next;
        if (!head) tail = nullptr;
        cout << "Dequeued: "; show(n->r);
        delete n; count--;
    }
    void front() { if (isEmpty()) cout << "Front: none\n"; else { cout << "Front: "; show(head->r); } }
    void status() {
        front();
        if (tail) { cout << "Rear : "; show(tail->r); } else cout << "Rear : none\n";
        cout << "Size : " << count << "\n";
    }
    void display() { showList(head); }
};

class PriorityQueue {        // sorted singly linked list
    Node *head = nullptr;
public:
    void insert(const Record &r) {
        Node *n = new Node{r, nullptr, nullptr};
        if (!head || r.priority < head->r.priority) { n->next = head; head = n; return; }
        Node *p = head;
        // "<=" walks past equal priorities, so earlier arrivals stay ahead
        while (p->next && p->next->r.priority <= r.priority) p = p->next;
        n->next = p->next; p->next = n;
    }
    bool isEmpty() { return !head; }
    void serve() {
        if (!head) return;
        Node *n = head; head = head->next; show(n->r); delete n;
    }
    void display() { showList(head); }
};

class Deque {                // doubly linked list
    Node *head = nullptr, *tail = nullptr;
public:
    void insertFront(const Record &r) {
        Node *n = new Node{r, nullptr, head};
        if (head) head->prev = n; else tail = n;
        head = n;
    }
    void insertRear(const Record &r) {
        Node *n = new Node{r, tail, nullptr};
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    void deleteFront() {
        if (!head) { cout << "Deque is empty.\n"; return; }
        Node *n = head; head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        cout << "Removed from front: "; show(n->r); delete n;
    }
    void deleteRear() {
        if (!tail) { cout << "Deque is empty.\n"; return; }
        Node *n = tail; tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        cout << "Removed from rear: "; show(n->r); delete n;
    }
    void display() { showList(head); }
};

Record rec[20];

void generate() {
    string names[] = {FULL_NAME, "Ali Raza", "Sana Khan", "Bilal Ahmed", "Ayesha Noor", "Usman Tariq",
        "Hina Shah", "Hamza Iqbal", "Maryam Bibi", "Zain Abbas", "Nimra Javed", "Faisal Mehmood"};
    string cases[] = {"Road accident", "Chest pain", "Breathing problem", "Burn injury", "Fracture", "High fever"};
    string places[] = {"Sector 1", "Sector 2", "Sector 3", "Sector 4"};
    for (int k = 1; k <= N; k++) {
        string id = to_string(RR) + (k < 10 ? "0" : "") + to_string(k);
        rec[k - 1] = {id, names[k - 1], cases[(k - 1) % 6], places[(k - 1) % 4], (k * (U + 2) + T) % 3 + 1};
    }
}

void queueDemo() {
    Queue q;
    for (int i = 0; i < N; i++) q.enqueue(rec[i]);
    cout << "\n--- Complete queue ---\n"; q.display();
    for (int i = 1; i <= 3; i++) { cout << "\n--- Dequeue " << i << " ---\n"; q.dequeue(); q.status(); }
    cout << "\n--- Emptying the queue ---\n";
    while (!q.isEmpty()) q.dequeue();
    q.status();
    cout << "Dequeue on empty queue: "; q.dequeue();
}
void priorityDemo() {
    PriorityQueue pq;
    for (int i = 0; i < N; i++) {
        pq.insert(rec[i]);
        cout << "\n--- After inserting " << rec[i].id << " ---\n"; pq.display();
    }
    cout << "\n--- Serving order ---\n";
    for (int i = 1; !pq.isEmpty(); i++) { cout << i << ". "; pq.serve(); }
}
void dequeDemo() {
    Deque d;
    for (int i = 0; i < N; i++) {
        d.insertRear(rec[i]);
        cout << "\n--- insertRear " << rec[i].id << " ---\n"; d.display();
    }
    Record vip = {to_string(RR) + "99", "VIP Patient", "Cardiac arrest", "Sector 1", 1};
    cout << "\n--- insertFront VIP ---\n"; d.insertFront(vip); d.display();
    cout << "\n--- deleteRear ---\n"; d.deleteRear(); d.display();
    cout << "\n--- deleteFront ---\n"; d.deleteFront(); d.display();
}

void linearSearch(Record a[], const string &key) {
    int comp = 0; bool found = false;
    for (int i = 0; i < N && !found; i++) { comp++; found = a[i].id == key; }
    cout << "Linear search " << key << ": " << (found ? "FOUND" : "NOT FOUND") << ", comparisons = " << comp << "\n";
}
// comparisons = number of records examined
void binarySearch(Record a[], const string &key) {
    int low = 0, high = N - 1, comp = 0; bool found = false;
    cout << "\nBinary search " << key << "\n";
    while (low <= high && !found) {
        int mid = (low + high) / 2; comp++;
        cout << "low=" << low << " mid=" << mid << " high=" << high << " (mid ID " << a[mid].id << ")\n";
        if (a[mid].id == key) found = true;
        else if (a[mid].id < key) low = mid + 1;
        else high = mid - 1;
    }
    cout << (found ? "FOUND" : "NOT FOUND") << ", comparisons = " << comp << "\n";
}
void searchDemo() {
    Record a[20];
    for (int i = 0; i < N; i++) a[i] = rec[i];
    string existing = to_string(RR) + (RR % N + 1 < 10 ? "0" : "") + to_string(RR % N + 1);
    string missing = to_string(RR) + "00";
    cout << "\n--- Array ---\n"; for (int i = 0; i < N; i++) show(a[i]);
    linearSearch(a, existing); linearSearch(a, missing);
    for (int i = 1; i < N; i++) {          // insertion sort by ID
        Record key = a[i]; int j = i - 1;
        while (j >= 0 && a[j].id > key.id) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
    cout << "\n--- Sorted array ---\n"; for (int i = 0; i < N; i++) show(a[i]);
    binarySearch(a, existing); binarySearch(a, missing);
}

int main() {
    banner(); generate();
    int c;
    do {
        cout << "\nEMERGENCY AMBULANCE DISPATCH\n1. Queue\n2. Priority Queue\n3. Deque\n4. Searching\n0. Exit\nChoice: ";
        if (!(cin >> c)) break;
        if (c == 1) queueDemo();
        else if (c == 2) priorityDemo();
        else if (c == 3) dequeDemo();
        else if (c == 4) searchDemo();
        else if (c != 0) cout << "Invalid choice.\n";
    } while (c != 0);
}
