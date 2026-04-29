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
    if (!root) return 0;
    int balance = Height(root->left) - Height(root->right);
    return balance;
}

void rotateRight(Node* &root){
    Node* node = root->left;
    root->left = node->right;
    node->right = root;
    node->balance = takeBalance(node);
    root->balance = takeBalance(root);
    root = node;
}

void rotateLeft(Node* &root){
    Node* node = root->right;
    root->right = node->left;
    node->left = root;
    node->balance = takeBalance(node);
    root->balance = takeBalance(root);
    root = node;
}

Node* createNode(int key, Node* node = nullptr){
    if (node == nullptr){
        Node* root = new Node;
        root->key = key;
        root->left = nullptr;
        root->right = nullptr;
        root->balance = 0;
        return root;
    }
    if(node->key > key){
        node->left = createNode(key, node->left);
    }
    else if(node->key < key){
        node->right = createNode(key, node->right);
    }

    node->balance = takeBalance(node);
    
    if (node->balance == 2){
        if (takeBalance(node->left) == -1){
            rotateLeft(node->left);
        }
        rotateRight(node);
    }

    else if(node->balance == -2){
        if (takeBalance(node->right) == 1){
            rotateRight(node->right);
        }
        rotateLeft(node);
    }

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
    Node* root = nullptr;
    
    root = createNode(30, root);
    root = createNode(20, root);
    root = createNode(40, root);
    root = createNode(10, root);
    root = createNode(25, root);
    root = createNode(35, root);
    root = createNode(50, root);
    root = createNode(51, root);
    root = createNode(52, root);
    
    inOrder(root);
    
    return 0;
}