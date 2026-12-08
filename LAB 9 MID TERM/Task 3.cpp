#include <iostream>
using namespace std;
struct Node {
 int key;
 Node* left;
 Node* right;
 int height;
};
int height(Node* n) {
 if (n == NULL)
 return 0;
 return n->height;
}
int maxValue(int a, int b) {
 if (a > b)
 return a;
 else
 return b;
}
Node* newNode(int key) {
 Node* n = new Node;
 n->key = key;
 n->left = NULL;
 n->right = NULL;
 n->height = 1;
 return n;
}
int getBalance(Node* n) {
 if (n == NULL)
 return 0;
 return height(n->left) - height(n->right);
}
Node* rightRotate(Node* y) {
 Node* x = y->left;
 Node* temp = x->right;
 x->right = y;
 y->left = temp;
 y->height = 1 + maxValue(height(y->left),
 height(y->right));
 x->height = 1 + maxValue(height(x->left),
 height(x->right));
 return x;
}
Node* leftRotate(Node* x) {
 Node* y = x->right;
 Node* temp = y->left;
 y->left = x;
 x->right = temp;
 x->height = 1 + maxValue(height(x->left),
 height(x->right));
 y->height = 1 + maxValue(height(y->left),
 height(y->right));
 return y;
}
Node* insert(Node* root, int key) {
 if (root == NULL)
 return newNode(key);
 if (key < root->key)
 root->left = insert(root->left, key);
 else if (key > root->key)
 root->right = insert(root->right, key);
 else
 return root;
 root->height = 1 + maxValue(height(root->left),
 height(root->right));
 int balance = getBalance(root);
 if (balance > 1 && key < root->left->key)
 return rightRotate(root);
 if (balance < -1 && key > root->right->key)
 return leftRotate(root);
 if (balance > 1 && key > root->left->key) {
 root->left = leftRotate(root->left);
 return rightRotate(root);
 }
 if (balance < -1 && key < root->right->key) {
 root->right = rightRotate(root->right);
 return leftRotate(root);
 }
 return root;
}
void preorder(Node* root) {
 if (root != NULL) {
 cout << root->key << " ";
 preorder(root->left);
 preorder(root->right);
 }
}
int main() {
 Node* root = NULL;
 int keys[] = {
 90, 30, 80, 70, 50, 60,
 40, 100, 120, 20, 10, 110
 };
 for (int i = 0; i < 12; i++) {
 root = insert(root, keys[i]);
 }
 cout << "Preorder Traversal: ";
 preorder(root);
 cout << endl;}
 
