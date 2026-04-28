#include <iostream>

using namespace std;

struct Node{
    int key;
    Node* left;
    Node* right;
    int balance;
};

int Height(Node* root){
    int left, right;
    if(root==nullptr)
         return 0;
    else{
        left = Height(root->left);
        right = Height(root->right);
            if(left > right)
                return left+1;
            else return right+1;
    }
}

int takeBalance(Node* root){
    int balance = Height(root->left) - Height(root->right);
    return balance;
}

void rotateRight(Node* &root){
    Node* node = root->left;
    root->left = node->right;
    node->right = root;
    root = node;
}

void rotateLeft(Node* &root){
    Node* node = root->right;
    root->right = node->left;
    node->left = root;
    root = node;
}

Node* createNode(int key, Node* node = nullptr){
    if (node == nullptr){
        Node* root = new Node;
        root->key = key;
        root->left = nullptr;
        root->right = nullptr;
        root->balance = takeBalance(root);
        return root;
    }
    if(node->key > key){
        node->left = createNode(key, node->left);
    }
    else if(node->key < key){
        node->right = createNode(key, node->right);
    }
    node->balance = takeBalance(node);
    return node;
}

void inOrder (Node* root){
    if (root){
        inOrder(root->left);
        cout << root->key << '(' << root->balance << ") ";
        inOrder(root->right);
    }
}

int main(){
    Node* root = createNode(30);

    Node* node1 = createNode(20, root);
    Node* node2 = createNode(40, root);
    Node* node3 = createNode(10, root);
    Node* node4 = createNode(25, root);
    Node* node5 = createNode(35, root);
    Node* node6 = createNode(50, root);
    Node* node7 = createNode(51, root);
    Node* node8 = createNode(52, root);
    

    inOrder(root);
    cout << endl;

    rotateLeft(root);
    inOrder(root);


    return 0;
}