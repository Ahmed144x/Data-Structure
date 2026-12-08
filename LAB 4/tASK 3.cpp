#include <iostream>
#include <cstdlib>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Even position wale saare nodes delete karo
void deleteEvenPositionedNodes(Node*& head) {

    if (head == NULL) return;

    Node* current = head;
    Node* prev = NULL;
    int position = 1;

    while (current != NULL) {

        if (position % 2 == 0) {
            // Even position: node delete karo
            if (prev != NULL) {
                prev->next = current->next;
            } else {
                head = current->next;
            }

            Node* toDelete = current;
            current = current->next;
            delete toDelete;
        }
        else {
            // Odd position: node rakho
            prev = current;
            current = current->next;
        }

        position++;
    }
}

int main() {
    // Sample list: 10 -> 20 -> 30 -> 40 -> 50 -> 60
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);
    head->next->next->next->next = new Node(50);
    head->next->next->next->next->next = new Node(60);

    cout << "Original List: ";
    printList(head);

    deleteEvenPositionedNodes(head);

    cout << "After deleting even positioned nodes: ";
    printList(head);

    return 0;
}
