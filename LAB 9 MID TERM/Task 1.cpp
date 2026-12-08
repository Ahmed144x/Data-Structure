#include <iostream>
using namespace std;
class Queue {
 int arr[100];
 int f, r, count;
public:
 Queue() {
 f = 0;
 r = -1;
 count = 0;
 }
 bool isEmpty() {
 return count == 0;
 }
 bool isFull() {
 return count == 100;
 }
 void enqueue(int x) {
 if (isFull()) {
 cout << "Queue is full!" << endl;
 return;
 }
 r = (r + 1) % 100;
 arr[r] = x;
 count++;
 }
 int dequeue() {
 if (isEmpty()) {
 cout << "Queue is empty!" << endl;
 return -1;
 }
 int x = arr[f];
 f = (f + 1) % 100;
 count--;
 return x;
 }
 int front() {
 if (isEmpty())
 return -1;
 return arr[f];
 }
 void display() {
 cout << "[ ";
 for (int i = 0; i < count; i++) {
 cout << arr[(f + i) % 100] << " ";
 }
 cout << "]";
 }
};
class MyStack {
 Queue q1, q2;
public:
 void push(int x) {
 if (q1.isFull()) {
 cout << "Stack is full!" << endl;
 return;
 }
 q2.enqueue(x);
 while (!q1.isEmpty()) {
 q2.enqueue(q1.dequeue());
 }
 while (!q2.isEmpty()) {
 q1.enqueue(q2.dequeue());
 }
 }
 int pop() {
 if (isEmpty()) {
 cout << "Stack is empty!" << endl;
 return -1;
 }
 return q1.dequeue();
 }
 int top() {
 if (isEmpty())
 return -1;
 return q1.front();
 }
 bool isEmpty() {
 return q1.isEmpty();
 }
 void display() {
 cout << "q1 = ";
 q1.display();
 cout << "\nq2 = ";
 q2.display();
 cout << endl;
 }
};
int main() {
 MyStack s;
 cout << "push(15)" << endl;
 s.push(15);
 s.display();
 cout << "\npush(25)" << endl;
 s.push(25);
 s.display();
 cout << "\npush(35)" << endl;
 s.push(35);
 s.display();
 cout << "\npop() = " << s.pop() << endl;
 s.display();
 cout << "\npush(45)" << endl;
 s.push(45);
 s.display();
 cout << "\ntop() = " << s.top() << endl;
 s.display();
 cout << "\npop() = " << s.pop() << endl;
 s.display();
 cout << "\nisEmpty() = "
 << (s.isEmpty() ? "true" : "false") << endl;
 return 0;
}
