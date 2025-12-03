
#ifndef BST_H
#define BST_H
#include <iostream>
using namespace std;
struct Node {
    int value;
    struct Node* left;
    struct Node* right;
    int height;
    int level;
    int size;
};
struct Node* createNode(const int value,const int level);
int height(const struct Node* N);
struct Node* insert(struct Node* node, int value, int level=0);
void deleteNode(struct Node* h, struct Node* pred);
void checkingHeight(struct Node* node);
void checkingLevel(struct Node* node,int level=0);
void deleteNodeH(struct Node* h,struct Node* pred);
#define true    1
#define false   0

struct Trunk
{
    struct Trunk* prev;
    char* str;
};

void showTrunks(const struct Trunk* p);

void printTree(const struct Node* root, struct Trunk* prev, const int isLeft);

Node * searchNode(struct Node* h,int value,struct Node*& p);

Node * maxNode(struct Node* h);

Node * minNode(struct Node* h);
void printNode(struct Node* h,int c=0);

void preOrder(struct Node* h);
void inOrder(struct Node* h);
void postOrder(struct Node* h);

void printBFSTree(struct Node* root,int level);
void  BFS(struct Node* h, int maxheight);

void freeTree(struct Node* root);
#endif //BST_H
