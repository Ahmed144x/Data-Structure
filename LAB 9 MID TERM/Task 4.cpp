#include <iostream>
using namespace std;
struct Node {
 int data;
 Node* next;
};
void insertEnd(Node*& head, int value) {
 Node* newNode = new Node;
 newNode->data = value;
 newNode->next = NULL;
 if (head == NULL) {
 head = newNode;
 return;
 }
 Node* temp = head;
 while (temp->next != NULL) {
 temp = temp->next;
 }
 temp->next = newNode;
}
void display(Node* head) {
 Node* temp = head;
 while (temp != NULL) {
 cout << temp->data << " -> ";
 temp = temp->next;
 }
 cout << "NULL" << endl;
}
void reverseList(Node*& head) {
 Node* prev = NULL;
 Node* curr = head;
 Node* next = NULL;
 while (curr != NULL) {
 next = curr->next;
 curr->next = prev;
 prev = curr;
 curr = next;
 }
 head = prev;
}
void freeList(Node*& head) {
 while (head != NULL) {
 Node* temp = head;
 head = head->next;
 delete temp;
 }
}
int main() {
 Node* head = NULL;
 insertEnd(head, 10);
 insertEnd(head, 20);
 insertEnd(head, 30);
 insertEnd(head, 40);
 insertEnd(head, 50);
 cout << "Before Reversal: ";
 display(head);
 reverseList(head);
 cout << "After Reversal: ";
 display(head);
 freeList(head);
 return 0;
}
