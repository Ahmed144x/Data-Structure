#include <iostream>
using namespace std;
struct Node {
 int data;
 int height;
 Node* left;
 Node* right;
};
Node* createNode(int value) {
 Node* temp = new Node;
 temp->data = value;
 temp->height = 1;
 temp->left = NULL;
 temp->right = NULL;
 return temp;
}
int maxNum(int a, int b) {
 if (a > b)
 return a;
 return b;
}
int getHeight(Node* node) {
 if (node == NULL)
 return 0;
 return node->height;
}
int getBalance(Node* node) {
 if (node == NULL)
 return 0;
 return getHeight(node->left) - getHeight(node->right);
}
Node* rightRotate(Node* y) {
 Node* x = y->left;
 Node* temp = x->right;
 x->right = y;
 y->left = temp;
 y->height = 1 + maxNum(getHeight(y->left), getHeight(y->right));
 x->height = 1 + maxNum(getHeight(x->left), getHeight(x->right));
 return x;
}
Node* leftRotate(Node* x) {
 Node* y = x->right;
 Node* temp = y->left;
 y->left = x;
 x->right = temp;
 x->height = 1 + maxNum(getHeight(x->left), getHeight(x->right));
 y->height = 1 + maxNum(getHeight(y->left), getHeight(y->right));
 return y;
}
Node* insert(Node* root, int value) {
 if (root == NULL)
 return createNode(value);
 if (value < root->data)
 root->left = insert(root->left, value);
 else
 root->right = insert(root->right, value);
 root->height = 1 + maxNum(getHeight(root->left), getHeight(root->right));
 int balance = getBalance(root);
 if (balance > 1 && value < root->left->data) {
 cout << "Unbalanced node = " << root->data << ", Balance factor = " << balance << ", Case = LL" 
<< endl;
 return rightRotate(root);
 }
 if (balance < -1 && value > root->right->data) {
 cout << "Unbalanced node = " << root->data << ", Balance factor = " << balance << ", Case = RR" 
<< endl;
 return leftRotate(root);
 }
if (balance > 1 && value > root->left->data) {
 cout << "Unbalanced node = " << root->data << ", Balance factor = " << balance << ", Case = LR" 
<< endl;
 root->left = leftRotate(root->left);
 return rightRotate(root);
 }
 if (balance < -1 && value < root->right->data) {
 cout << "Unbalanced node = " << root->data << ", Balance factor = " << balance << ", Case = RL" 
<< endl;
 root->right = rightRotate(root->right);
 return leftRotate(root);
 } return root;
}
void display(Node* root, int space) {
 if (root == NULL)
 return;
 display(root->right, space + 5);
 for (int i = 0; i < space; i++)
 cout << " ";
 cout << root->data << endl;
 display(root->left, space + 5);
}
void inorder(Node* root) {
 if (root == NULL)
 return;
 inorder(root->left);
 cout << root->data << " ";
 inorder(root->right);
}
int main() {
 Node* root = NULL;
 int keys[12] = {90, 30, 80, 70, 50, 60, 40, 100, 120, 20, 10, 110};
 for (int i = 0; i < 12; i++) {
 cout << "\nInserting " << keys[i] << endl;
 root = insert(root, keys[i]);
 display(root, 0);
 }
cout << "\nFinal AVL Tree:" << endl;
 display(root, 0);
 cout << "\nInorder: ";
 inorder(root);
 cout << endl;
 return 0;
}
