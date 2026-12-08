#include <iostream>
#include <cstdlib>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class CircularList {
public:
    Node* head;

    CircularList() { head = NULL; }

    void insertAtEnd(int val) {
        Node* n = new Node;
        n->data = val;
        if (head == NULL) {
            head = n;
            n->next = head;
            return;
        }
        Node* t = head;
        while (t->next != head) t = t->next;
        t->next = n;
        n->next = head;
    }

    void display() {
        if (head == NULL) { cout << "List is empty\n"; return; }
        Node* t = head;
        do {
            cout << t->data << " ";
            t = t->next;
        } while (t != head);
        cout << endl;
    }

    // p = 0 even delete karta hai, p = 1 odd delete karta hai
    void deleteByParity(int p) {
        while (head != NULL && abs(head->data) % 2 == p) {
            if (head->next == head) {
                delete head;
                head = NULL;
                return;
            }
            Node* last = head;
            while (last->next != head) last = last->next;
            Node* temp = head;
            head = head->next;
            last->next = head;
            delete temp;
        }
        if (head == NULL) return;

        Node* cur = head;
        while (cur->next != head) {
            if (abs(cur->next->data) % 2 == p) {
                Node* temp = cur->next;
                cur->next = temp->next;
                delete temp;
            }
            else {
                cur = cur->next;
            }
        }
    }
};

int main() {
    CircularList list;
    int vals[] = {2, 3, 4, 5, 6, 7, 8};
    int n = 7;

    for (int i = 0; i < n; i++) {
        list.insertAtEnd(vals[i]);
    }

    cout << "Original: ";
    list.display();

    list.deleteByParity(0);   // even delete
    cout << "After deleting evens: ";
    list.display();

    list.deleteByParity(1);   // odd delete
    cout << "After deleting odds: ";
    list.display();

    return 0;
}
