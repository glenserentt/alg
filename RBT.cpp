//
// Created by kosti on 02.12.2025.
//
#include "RBT.h"

NodeRBT* NIL = nullptr;

bool isNIL(const struct  NodeRBT* root) {
    if (root->left == nullptr && root->right == nullptr) {
        return true;
    }
    return false;
}

void printTreeRBT(const struct NodeRBT* root, struct Trunk* prev, const int isLeft) {
    if (root == nullptr) {
        return;
    }
    char* prev_str = "     ";
    struct Trunk* trunk = (struct Trunk*)malloc(sizeof(struct Trunk));   //new Trunk;   // (prev, prev_str);
    trunk->prev = prev;
    trunk->str = prev_str;
    printTreeRBT(root->right, trunk, true);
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
    char color=root->color==0?'R':'B';
    if (!isNIL(root))printf(" %d(%c)\n", root->value,color);
    else printf(" NIL(B)\n");
    if (prev) {
        prev->str = prev_str;
    }
    trunk->str = "    |";
    printTreeRBT(root->left, trunk, false);
}

NodeRBT* createNode(int value) {
    NodeRBT* newNode = new NodeRBT;
    newNode->value = value;
    newNode->color = RED;
    newNode->left = NIL;
    newNode->right = NIL;
    newNode->parent = NIL;
    return newNode;
}

void initializeNIL() {
    NIL = new NodeRBT;
    NIL->color = BLACK;
    NIL->left = nullptr;
    NIL->right = nullptr;
    NIL->parent = nullptr;
}

void leftRotate(NodeRBT* &root, NodeRBT* x) {
    NodeRBT* y = x->right;
    x->right = y->left;

    if (y->left != NIL) {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == NIL) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}


void rightRotate(NodeRBT* &root, NodeRBT* y) {
    NodeRBT* x = y->left;
    y->left = x->right;

    if (x->right != NIL) {
        x->right->parent = y;
    }

    x->parent = y->parent;

    if (y->parent == NIL) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }

    x->right = y;
    y->parent = x;
}

// Исправление дерева после вставки
void fixInsert(NodeRBT* &root, NodeRBT* node) {
    while (node->parent->color == RED) {
        if (node->parent == node->parent->parent->left) {
            NodeRBT* uncle = node->parent->parent->right;

            if (uncle->color == RED) {
                // Случай 1: дядя красный
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    // Случай 2: узел - правый потомок
                    node = node->parent;
                    leftRotate(root, node);
                }
                // Случай 3: узел - левый потомок
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                rightRotate(root, node->parent->parent);
            }
        } else {
            NodeRBT* uncle = node->parent->parent->left;

            if (uncle->color == RED) {
                // Случай 1: дядя красный
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    // Случай 2: узел - левый потомок
                    node = node->parent;
                    rightRotate(root, node);
                }
                // Случай 3: узел - правый потомок
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                leftRotate(root, node->parent->parent);
            }
        }
    }
    root->color = BLACK;
}


NodeRBT* search(NodeRBT* root, int value) {
    if (root == NIL || root->value == value) {
        return root;
    }

    if (value < root->value) {
        return search(root->left, value);
    } else {
        return search(root->right, value);
    }
}


void insert(NodeRBT* &root, int value) {
    NodeRBT* newNode = createNode(value);
    NodeRBT* y = NIL;
    NodeRBT* x = root;

    // Поиск места для вставки
    while (x != NIL) {
        y = x;
        if (newNode->value < x->value) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    newNode->parent = y;

    if (y == NIL) {
        root = newNode;
    } else if (newNode->value < y->value) {
        y->left = newNode;
    } else {
        y->right = newNode;
    }

    fixInsert(root, newNode);
}



void fixDelete(NodeRBT* &root, NodeRBT* node) {
    while (node != root && node->color == BLACK) {
        if (node == node->parent->left) {
            NodeRBT* brother = node->parent->right;

            if (brother->color == RED) {
                brother->color = BLACK;
                node->parent->color = RED;
                leftRotate(root, node->parent);
                brother = node->parent->right;
            }

            if (brother->left->color == BLACK && brother->right->color == BLACK) {
                brother->color = RED;
                node = node->parent;
            } else {
                if (brother->right->color == BLACK) {
                    brother->left->color = BLACK;
                    brother->color = RED;
                    rightRotate(root, brother);
                    brother = node->parent->right;
                }

                brother->color = node->parent->color;
                node->parent->color = BLACK;
                brother->right->color = BLACK;
                leftRotate(root, node->parent);
                node = root;
            }
        } else {
            NodeRBT* brother = node->parent->left;

            if (brother->color == RED) {
                brother->color = BLACK;
                node->parent->color = RED;
                rightRotate(root, node->parent);
                brother = node->parent->left;
            }

            if (brother->right->color == BLACK && brother->left->color == BLACK) {
                brother->color = RED;
                node = node->parent;
            } else {
                if (brother->left->color == BLACK) {
                    brother->right->color = BLACK;
                    brother->color = RED;
                    leftRotate(root, brother);
                    brother = node->parent->left;
                }

                brother->color = node->parent->color;
                node->parent->color = BLACK;
                brother->left->color = BLACK;
                rightRotate(root, node->parent);
                node = root;
            }
        }
    }
    node->color = BLACK;
}

NodeRBT*maxNode(NodeRBT * node) {
    while (node->right != NIL) {
        node = node->right;
    }
    return node;
}

NodeRBT* minNode(NodeRBT* node) {
    while (node->left != NIL) {
        node = node->left;
    }
    return node;
}

void deleteNode(NodeRBT* &root, NodeRBT* node) {
    if (node == NIL) return;

    NodeRBT* y = node;
    NodeRBT* x;
    Color originalColor = y->color;

    if (node->left == NIL) {
        x = node->right;
        if (node->parent == NIL) {
            root = node->right;
        } else if (node == node->parent->left) {
            node->parent->left = node->right;
        } else {
            node->parent->right = node->right;
        }
        node->right->parent = node->parent;
        delete node;
    } else if (node->right == NIL) {
        x = node->left;
        if (node->parent == NIL) {
            root = node->left;
        } else if (node == node->parent->left) {
            node->parent->left = node->left;
        } else {
            node->parent->right = node->left;
        }
        node->left->parent = node->parent;
        delete node;
    } else {
        y = minNode(node->right);
        originalColor = y->color;
        x = y->right;

        if (y->parent == node) {
            x->parent = y;
        } else {
            if (y->parent == NIL) {
                root = y->right;
            } else if (y == y->parent->left) {
                y->parent->left = y->right;
            } else {
                y->parent->right = y->right;
            }
            y->right->parent = y->parent;

            y->right = node->right;
            y->right->parent = y;
        }

        if (node->parent == NIL) {
            root = y;
        } else if (node == node->parent->left) {
            node->parent->left = y;
        } else {
            node->parent->right = y;
        }
        y->parent = node->parent;

        y->left = node->left;
        y->left->parent = y;
        y->color = node->color;

        delete node;
    }
    if (originalColor == BLACK) {
        fixDelete(root, x);
    }
}

void printNode(struct NodeRBT* h,int c) {
    if (h == NIL) {cout<<"NIL"<<endl;return;}
    cout <<"Value "<< h->value << ", Color "<<((h->color==0)?'R':'B')<< endl;
    if (c==0) {
        cout<<"Right"<<endl;
        printNode(h->right,1);
        cout<<"Left"<<endl;
        printNode(h->left,1);
    }
}


void preOrder(struct NodeRBT* h) {
    if (h == NIL) return;
    cout<<h->value<<" ";
    preOrder(h->left);
    preOrder(h->right);
}
void inOrder(struct NodeRBT* h) {
    if (h == NIL) return;
    inOrder(h->left);
    cout<<h->value<<" ";
    inOrder(h->right);
}
void postOrder(struct NodeRBT* h) {
    if (h == NIL) return;
    postOrder(h->left);
    postOrder(h->right);
    cout<<h->value<<" ";
}
int Height(struct NodeRBT* h) {
    if (h == NIL) return 0;
    int left = Height(h->left);
    int right = Height(h->right);
    return left > right ? left+1: right + 1;
}

void printBFS(struct NodeRBT* root,int level, int targetLevel) {
    if (root == NIL) return;
    if (level == targetLevel) {
        cout<<root->value<<" ";
    }
    else {
        printBFS(root->left,level-1,targetLevel);
        printBFS(root->right,level-1,targetLevel);
    }
}

void printBFSTree(struct NodeRBT* root) {
    cout<<"BFS"<<endl;
    int height = Height(root);
    for (int i = 1; i <= height; i++) {
        printBFS(root,height,i);
    }
}

void freeTree(struct NodeRBT* root) {
    if (root == NIL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}