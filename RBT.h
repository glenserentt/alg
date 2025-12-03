#ifndef RBT_H
#define RBT_H
#include <iostream>
#include "BST.h"
using namespace std;
enum Color { RED, BLACK };
struct NodeRBT {
    int value;
    Color color;
    NodeRBT* left;
    NodeRBT* right;
    NodeRBT* parent;
};
extern NodeRBT* NIL;
bool isNIL(const struct  NodeRBT* root);
void printTreeRBT(const struct NodeRBT* root, struct Trunk* prev, const int isLeft);
NodeRBT* createNode(int value);
void initializeNIL();
void leftRotate(NodeRBT* &root, NodeRBT* x);
void rightRotate(NodeRBT* &root, NodeRBT* y);
void fixInsert(NodeRBT* &root, NodeRBT* node);
NodeRBT* search(NodeRBT* root, int value);
void insert(NodeRBT* &root, int value);
void fixDelete(NodeRBT* &root, NodeRBT* node);
NodeRBT*maxNode(NodeRBT * node);
NodeRBT* minNode(NodeRBT* node);
void deleteNode(NodeRBT* &root, NodeRBT* node);
void printNode(struct NodeRBT* h,int c=0);
void preOrder(struct NodeRBT* h);
void inOrder(struct NodeRBT* h);
void postOrder(struct NodeRBT* h);
int Height(struct NodeRBT* h);
void printBFS(struct NodeRBT* root,int level, int targetLevel);
void printBFSTree(struct NodeRBT* root);
void freeTree(struct NodeRBT* root);
#endif //RBT_H
