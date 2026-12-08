#include <iostream>
#include <cstdlib>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;   // nullptr ki jagah NULL
    }
};

// Josephus problem
// n = total log, k = har k-wa banda eliminate hoga
int josephus(int n, int k) {

    if (n <= 0 || k <= 0) {
        cout << "Invalid input!" << endl;
        return -1;
    }

    // 1 se n tak circular linked list banao
    Node* head = new Node(1);
    Node* prev = head;

    for (int i = 2; i <= n; i++) {
        prev->next = new Node(i);
        prev = prev->next;
    }
    prev->next = head;   // circular bana diya

    Node* current = head;
    Node* last = prev;   // current se pehle wala node

    // jab tak sirf 1 node bache
    while (current->next != current) {

        // k-1 step aage jao
        for (int count = 1; count < k; count++) {
            last = current;
            current = current->next;
        }

        // current ko eliminate karo
        cout << "Eliminated: " << current->data << endl;
        last->next = current->next;

        Node* toDelete = current;
        current = current->next;
        delete toDelete;
    }

    int survivor = current->data;
    delete current;   // aakhri node free karo

    return survivor;
}

int main() {
    int n = 7;   // total log
    int k = 3;   // har 3rd banda

    cout << "Total people (n) = " << n << endl;
    cout << "Elimination count (k) = " << k << endl;
    cout << endl;

    int result = josephus(n, k);

    cout << "\nThe survivor is: " << result << endl;

    return 0;
}
