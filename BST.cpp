//
// Created by kosti on 30.11.2025.
//
#include "BST.h"

struct Node* createNode(const int value,const int level) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    node->level = level;
    return node;
}

int height(const struct Node* N) {
    if (N == NULL)
        return 0;
    return N->height;
}

struct Node* insert(struct Node* node, int value, int level) {
    if (node == NULL)
        return createNode(value,level);
    if (value < node->value) {
        node->left = insert(node->left, value,level+1);
    }
    else if (value > node->value) {
        node->right = insert(node->right, value,level+1);
    }
    else
        return node;
    node->height = 1 + max(height(node->left), height(node->right));
    return node;
}


void deleteNode(struct Node* h, struct Node* pred) {
    if (h == NULL) return;
    if (h->left == NULL && h->right == NULL) {
        if (pred->left == h) { pred->left = NULL; }
        else { pred->right = NULL; }
        free(h);
        return;
    }
    if (h->left != NULL) {
        struct Node* next = h->left;
        h->value = next->value;
        h->height = 1+max(height(h->left), height(h->right));
        deleteNode(next, h);
        return;
    }
    if (h->left == NULL && h->right != NULL) {
        struct Node* next = h->right;
        h->value = next->value;
        h->height = 1+max(height(h->left), height(h->right));
        deleteNode(next, h);
    }
}
void checkingHeight(struct Node* node) {
    if (node == NULL) return;
    node->height = 1 + max(height(node->left), height(node->right));
    checkingHeight(node->left);
    checkingHeight(node->right);
}
void checkingLevel(struct Node* node,int level) {
    if (node == NULL) return;
    node->height = level;
    checkingLevel(node->left,level+1);
    checkingLevel(node->right,level+1);
}
void deleteNodeH(struct Node* h,struct Node* pred) {
    if (h == NULL) return;
    deleteNode(h,pred);
    checkingHeight(pred);
    checkingLevel(pred);
}

void showTrunks(const struct Trunk* p)
{
    if (p == NULL) {
        return;
    }

    showTrunks(p->prev);
    printf("%s", p->str);
}

void printTree(const struct Node* root, struct Trunk* prev, const int isLeft) {
    if (root == NULL) {
        return;
    }
    char* prev_str = "     ";
    struct Trunk* trunk = (struct Trunk*)malloc(sizeof(struct Trunk));   //new Trunk;   // (prev, prev_str);
    trunk->prev = prev;
    trunk->str = prev_str;
    printTree(root->right, trunk, true);
    if (!prev) {
        trunk->str = "-----";
    }
    else if (isLeft)
    {
        trunk->str = ".----";
        prev_str = "    |";
    }
    else {
        trunk->str = "`----";
        prev->str = prev_str;
    }
    showTrunks(trunk);
    printf(" %d(%d)\n", root->value,root->level);
    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "    |";
    printTree(root->left, trunk, false);
}

Node * searchNode(struct Node* h,int value,struct Node*& p) {
    if (h == NULL) return NULL;
    if (value==h->value) {
        return h;
    }
    if (value < h->value) {
        p = h;
        return searchNode(h->left,value,p);
    }
    if (value > h->value) {
        p = h;
        return searchNode(h->right,value,p);
    }
}

Node * maxNode(struct Node* h) {
    if (h->right != NULL) {
        return maxNode(h->right);
    }
    return h;
}

Node * minNode(struct Node* h) {
    if (h->left != NULL) {
        return minNode(h->left);
    }
    return h;
}

void printNode(struct Node* h,int c) {
    if (h == NULL) {cout<<"Null"<<endl;return;}
    cout <<"Value "<< h->value << ", Level "<< h->level<< endl;
    if (c==0) {
        cout<<"Right"<<endl;
        printNode(h->right,1);
        cout<<"Left"<<endl;
        printNode(h->left,1);
    }
}

void preOrder(struct Node* h) {
    if (h == NULL) return;
    cout<<h->value<<" ";
    preOrder(h->left);
    preOrder(h->right);
}
void inOrder(struct Node* h) {
    if (h == NULL) return;
    inOrder(h->left);
    cout<<h->value<<" ";
    inOrder(h->right);
}
void postOrder(struct Node* h) {
    if (h == NULL) return;
    postOrder(h->left);
    postOrder(h->right);
    cout<<h->value<<" ";
}

void printBFSTree(struct Node* root,int level) {
    if (root == NULL) return;
    if (root->level == level) {
        cout<<root->value<<" ";
    }
    printBFSTree(root->left,level);
    printBFSTree(root->right,level);
}
void  BFS(struct Node* h, int maxheight) {
    if (h == NULL) return;
    for (int i =  maxheight; i >=0; i--) {
        printBFSTree(h,i);
    }
}

void freeTree(struct Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}