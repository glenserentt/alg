
#include "BST_AVL.h"
void updateLevels(struct Node* node, int baseLevel) {
    if (!node) return;
    node->level = baseLevel;
    updateLevels(node->left, baseLevel + 1);
    updateLevels(node->right, baseLevel + 1);
}


struct Node *rightRotate(struct Node *y) {
    struct Node *x = y->left;
    struct Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    updateLevels(x, y->level);

    return x;
}

struct Node *leftRotate(struct Node *x) {
    struct Node *y = x->right;
    struct Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    updateLevels(y, x->level);
    return y;
}

int getBalance(const struct Node *N) {
    if (N == NULL)
        return 0;
    return height(N->left) - height(N->right);
}

struct Node* insertAVL(struct Node* node, int value,int level) {
    if (node == NULL)
        return createNode(value,level);

    if (value < node->value)
        node->left = insertAVL(node->left, value,level+1);
    else if (value > node->value)
        node->right = insertAVL(node->right, value,level+1);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && value < node->left->value)
        return rightRotate(node);
    if (balance < -1 && value > node->right->value)
        return leftRotate(node);

    if (balance > 1 && value > node->left->value) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && value < node->right->value) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

struct Node* balanceTree(struct Node* root) {
    if (!root) return NULL;

    // 1. Балансируем левое и правое поддеревья
    root->left  = balanceTree(root->left);
    root->right = balanceTree(root->right);

    // 2. Обновляем высоту
    root->height = 1 + max(height(root->left), height(root->right));

    // 3. Получаем баланс
    int balance = getBalance(root);

    // -----------------------
    // 4. Применяем вращения
    // -----------------------

    // LL
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void deleteNodeAVL(struct Node* h, struct Node* pred) {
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
        deleteNodeAVL(next, h);
        return;
    }
    if (h->left == NULL && h->right != NULL) {
        struct Node* next = h->right;
        h->value = next->value;
        h->height = 1+max(height(h->left), height(h->right));
        deleteNodeAVL(next, h);
    }
}
void deleteNodeHAVL(struct Node *&root,struct Node* h,struct Node* pred) {
    if (h == NULL) return;
    deleteNodeAVL(h,pred);
    root=balanceTree(root);
    checkingHeight(pred);
    checkingLevel(pred);
}