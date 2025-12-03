
#include <iostream>
#include "BST.h"
using namespace std;

#ifndef BST_AVL_H
#define BST_AVL_H
void updateLevels(struct Node* node, int baseLevel);
struct Node *rightRotate(struct Node *y);
struct Node *leftRotate(struct Node *x);
int getBalance(const struct Node *N);
struct Node* insertAVL(struct Node* node, int value,int level=0);
struct Node* balanceTree(struct Node* root);
void deleteNodeAVL(struct Node* h, struct Node* pred);
void deleteNodeHAVL(struct Node *&root,struct Node* h,struct Node* pred);
#endif //BST_AVL_H
