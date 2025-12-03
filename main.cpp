#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <fstream>

#include "BST.h"
#include "BST_AVL.h"
#include "RBT.h"
using namespace std;

void workWithBST() {
	struct Node* root = NULL;
	vector<int> values = { 1,2,5,3,4,9,6,7,8,10 };
	for (int val : values) {
		root = insert(root, val);
	}
	cout << "Tree after insertions:" << endl;
	printTree(root, NULL, false);
	cout << "\nDeleting node with value 3:" << endl;
	struct Node* pred = NULL;
	struct Node* nodeToDelete = searchNode(root,3,pred);
	printNode(nodeToDelete);
	deleteNodeH(nodeToDelete,pred);
	cout << "Tree after deletion:" << endl;
	printTree(root, NULL, false);
	cout<<"Max node"<<endl;
	printNode(maxNode(root));
	cout<<"Min node"<<endl;
	printNode(minNode(root));
	cout << "Pram obhod" << endl;
	preOrder(root);
	cout << endl;
	cout<<"Center obhod"<<endl;
	inOrder(root);
	cout << endl;
	cout<<"Obrat obhod"<<endl;
	postOrder(root);
	cout << endl;
	cout<<"BFS obhod"<<endl;
	BFS(root,root->height-1);
	freeTree(root);
}


void workWithAVL() {
	struct Node* rootAVL = NULL;
	vector<int> valuesAVL = { 1,2,3,4,5,6,7,8,9,10};
	for (int val : valuesAVL) {
		rootAVL = insertAVL(rootAVL, val);
	}
	cout << "Tree after insertions:" << endl;
	printTree(rootAVL, NULL, false);
	cout << "\nDeleting node with value 3:" << endl;
	struct Node*predAVL=NULL;
	struct Node* nodeToDeleteAVL = searchNode(rootAVL,3,predAVL);
	cout<<"Node winth 3"<<endl;
	printNode(nodeToDeleteAVL);
	deleteNodeHAVL(rootAVL,nodeToDeleteAVL,predAVL);
	cout << "Tree after deletion: 3" << endl;
	printTree(rootAVL, NULL, false);
	struct Node*predAVL1=NULL;
	struct Node* nodeToDeleteAVL1 = searchNode(rootAVL,1,predAVL1);
	deleteNodeHAVL(rootAVL,nodeToDeleteAVL1,predAVL1);
	cout << "Tree after deletion 1:" << endl;
	printTree(rootAVL, NULL, false);
	cout<<"Max node"<<endl;
	printNode(maxNode(rootAVL));
	cout<<"Min node"<<endl;
	printNode(minNode(rootAVL));
	cout << "Pram obhod" << endl;
	preOrder(rootAVL);
	cout << endl;
	cout<<"Center obhod"<<endl;
	inOrder(rootAVL);
	cout << endl;
	cout<<"Obrat obhod"<<endl;
	postOrder(rootAVL);
	cout << endl;
	cout<<"BFS obhod"<<endl;
	BFS(rootAVL,rootAVL->height-1);
	freeTree(rootAVL);
}


void workWithRBT() {
	initializeNIL();
	NodeRBT* rootRBT = NIL;
	vector<int> valuesRBT = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
	for (int val : valuesRBT) {
		insert(rootRBT, val);
	}
	cout << "Tree after insertions:" << endl;
	printTreeRBT(rootRBT, NULL, false);
	NodeRBT* nodeRBT1 = search(rootRBT,10);
	cout << "Node with 10" << endl;
	printNode(nodeRBT1);
	cout<<endl;
	cout << "Tree after deletion 10:" << endl;
	deleteNode(rootRBT,nodeRBT1);
	printTreeRBT(rootRBT, NULL, false);
	cout<<"Max node"<<endl;
	printNode(maxNode(rootRBT));
	cout<<"Min node"<<endl;
	printNode(minNode(rootRBT));
	cout << "Pram obhod" << endl;
	preOrder(rootRBT);
	cout << endl;
	cout<<"Center obhod"<<endl;
	inOrder(rootRBT);
	cout << endl;
	cout<<"Obrat obhod"<<endl;
	postOrder(rootRBT);
	cout << endl;
	cout<<"BFS obhod"<<endl;
	printBFSTree(rootRBT);
	freeTree(rootRBT);
}


std::vector<int> generate_unique_keys_reservoir(int n, int min_val = 1, int max_val = 1000000) {
	if (max_val - min_val + 1 < n) {
		throw std::runtime_error("Диапазон значений слишком мал");
	}

	std::vector<int> result(n);
	std::random_device rd;
	std::mt19937 gen(rd());

	// Заполняем первыми n числами
	for (int i = 0; i < n; ++i) {
		result[i] = min_val + i;
	}

	for (int i = n; i <= max_val - min_val; ++i) {
		std::uniform_int_distribution<int> dist(0, i);
		int j = dist(gen);
		if (j < n) {
			result[j] = min_val + i;
		}
	}

	return result;
}
std::vector<int> gen(int n, int min_val = 1, int max_val = 1000000) {
	std::vector<int> result;
	for (int i = 0; i < n; ++i) {
		result.push_back(i);
	}
	return result;
}

void create1txt() {
	ofstream fout("1.txt");
	for (int i=1;i<10000;i++) {
		Node* root = NULL;
		vector<int> values = generate_unique_keys_reservoir(i);
		for (int val : values) {
			root = insert(root, val);
		}
		fout << i<<" "<<root->height<< endl;
		freeTree(root);
	}
}
void create2txt() {
	ofstream fout("2.txt");
	for (int i=1;i<10000;i++) {
		Node* root = NULL;
		vector<int> values = generate_unique_keys_reservoir(i);
		for (int val : values) {
			root = insertAVL(root, val);
		}
		fout << i<<" "<<root->height<< endl;
		freeTree(root);
	}
}

void create3txt() {
	ofstream fout("3.txt");
	for (int i=1;i<10000;i++) {
		initializeNIL();
		NodeRBT* rootRBT = NIL;
		vector<int> valuesRBT = generate_unique_keys_reservoir(i);
		for (int val : valuesRBT) {
			insert(rootRBT, val);
		}
		fout << i<<" "<<Height(rootRBT)<< endl;
		freeTree(rootRBT);
	}
}
void create2Mtxt() {
	ofstream fout("2M.txt");
	for (int i=1;i<10000;i++) {
		Node* root = NULL;
		vector<int> values = gen(i);
		for (int val : values) {
			root = insertAVL(root, val);
		}
		fout << i<<" "<<root->height<< endl;
		freeTree(root);
	}
}
void create3Mtxt() {
	ofstream fout("3M.txt");
	for (int i=1;i<10000;i++) {
		initializeNIL();
		NodeRBT* rootRBT = NIL;
		vector<int> valuesRBT = gen(i);
		for (int val : valuesRBT) {
			insert(rootRBT, val);
		}
		fout << i<<" "<<Height(rootRBT)<< endl;
		freeTree(rootRBT);
	}
}


int main() {
	cout<<"____________BST_____________"<<endl;
	workWithBST();
	cout<<"\n____________________________\n\n\n\n\n\n\n\n\n\n";
	cout<<"____________AVL_____________"<<endl;
	workWithAVL();
	cout<<"\n____________________________\n\n\n\n\n\n\n\n\n\n";
	cout<<"____________RBT_____________"<<endl;
	workWithRBT();
	cout<<"\n____________________________\n\n\n\n\n\n\n\n\n\n";
	// create1txt();
	// create2txt();
	// create3txt();
	// create2Mtxt();
	// create3Mtxt();
	return 0;
}