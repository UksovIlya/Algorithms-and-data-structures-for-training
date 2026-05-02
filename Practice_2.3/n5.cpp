#include <iostream>
using namespace std;

struct Node{
    int key;
    Node* left;
    Node* right;
    Node* parent;
    char color;
};

Node* createNode(Node* root, int key, Node* parent = nullptr){
    if(!root){
        Node* newNode = new Node;
        newNode->key = key;
        newNode->left = nullptr;
        newNode->right = nullptr;
        newNode->parent = parent;
        newNode->color = 'R';
        return newNode;
    }
    if(key < root->key){
        root->left = createNode(root->left, key, root);
    }else if(key > root->key){
        root->right = createNode(root->right, key, root);
    }
    return root;
}

int Height(Node* node){
    if (!node) return 1;
    int leftHeight = Height(node->left);
    int rightHeight = Height(node->right);
    if (leftHeight != rightHeight || leftHeight == -1) return -1;
    return leftHeight + (node->color == 'B' ? 1 : 0);
}

void rightRotate(Node*& root, Node* node){
    Node* leftChild = node->left;
    node->left = leftChild->right;
    if (leftChild->right) leftChild->right->parent = node;
    leftChild->parent = node->parent;
    if (!node->parent) root = leftChild;
    else if (node == node->parent->right) node->parent->right = leftChild;
    else node->parent->left = leftChild;
    leftChild->right = node;
    node->parent = leftChild;
}

void leftRotate(Node*& root, Node* node){
    Node* rightChild = node->right;
    node->right = rightChild->left;
    if (rightChild->left) rightChild->left->parent = node;
    rightChild->parent = node->parent;
    if (!node->parent) root = rightChild;
    else if (node == node->parent->left) node->parent->left = rightChild;
    else node->parent->right = rightChild;
    rightChild->left = node;
    node->parent = rightChild;
}

void fixInsert(Node*& root, Node* node){
    while(node->parent && node->parent->color == 'R'){
        Node* parent = node->parent;
        Node* grandparent = parent->parent;

        if(parent == grandparent->left){
            Node* uncle = grandparent->right;
            if(uncle && uncle->color == 'R'){
                parent->color = 'B';
                uncle->color = 'B';
                grandparent->color = 'R';
                node = grandparent;
            }else{
                if(node == parent->right){
                    leftRotate(root, parent);
                    node = parent;
                    parent = node->parent;
                }
                parent->color = 'B';
                grandparent->color = 'R';
                rightRotate(root, grandparent);
            }
        }else{
            Node* uncle = grandparent->left;
            if(uncle && uncle->color == 'R'){
                parent->color = 'B';
                uncle->color = 'B';
                grandparent->color = 'R';
                node = grandparent;
            }else{
                if(node == parent->left){
                    rightRotate(root, parent);
                    node = parent;
                    parent = node->parent;
                }
                parent->color = 'B';
                grandparent->color = 'R';
                leftRotate(root, grandparent);
            }
        }
    }
    root->color = 'B';
}

Node* insert(Node* root, int key){
    root = createNode(root, key);
    Node* inserted = root;
    while(inserted->key != key || (inserted->left && inserted->left->key == key))
        inserted = (key < inserted->key) ? inserted->left : inserted->right;

    Node* cur = root;
    while(cur){
        if(key == cur->key){ inserted = cur; break; }
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    fixInsert(root, inserted);
    return root;
}

Node* findMin(Node* node){
    while(node->left) node = node->left;
    return node;
}

void transplant(Node*& root, Node* u, Node* v){
    if(!u->parent) root = v;
    else if(u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    if(v) v->parent = u->parent;
}

void fixDelete(Node*& root, Node* node, Node* parent){
    while(node != root && (!node || node->color == 'B')){
        if(node == parent->left){
            Node* sibling = parent->right;
            if(sibling && sibling->color == 'R'){
                sibling->color = 'B';
                parent->color = 'R';
                leftRotate(root, parent);
                sibling = parent->right;
            }
            if((!sibling->left || sibling->left->color == 'B') &&
               (!sibling->right || sibling->right->color == 'B')){
                if(sibling) sibling->color = 'R';
                node = parent;
                parent = node->parent;
            }else{
                if(!sibling->right || sibling->right->color == 'B'){
                    if(sibling->left) sibling->left->color = 'B';
                    sibling->color = 'R';
                    rightRotate(root, sibling);
                    sibling = parent->right;
                }
                sibling->color = parent->color;
                parent->color = 'B';
                if(sibling->right) sibling->right->color = 'B';
                leftRotate(root, parent);
                node = root;
            }
        }else{
            Node* sibling = parent->left;
            if(sibling && sibling->color == 'R'){
                sibling->color = 'B';
                parent->color = 'R';
                rightRotate(root, parent);
                sibling = parent->left;
            }
            if((!sibling->right || sibling->right->color == 'B') &&
               (!sibling->left || sibling->left->color == 'B')){
                if(sibling) sibling->color = 'R';
                node = parent;
                parent = node->parent;
            }else{
                if(!sibling->left || sibling->left->color == 'B'){
                    if(sibling->right) sibling->right->color = 'B';
                    sibling->color = 'R';
                    leftRotate(root, sibling);
                    sibling = parent->left;
                }
                sibling->color = parent->color;
                parent->color = 'B';
                if(sibling->left) sibling->left->color = 'B';
                rightRotate(root, parent);
                node = root;
            }
        }
    }
    if(node) node->color = 'B';
}

Node* removeNode(Node* root, int key){
    Node* cur = root;
    while(cur && cur->key != key)
        cur = (key < cur->key) ? cur->left : cur->right;
    if(!cur) return root;

    Node* toDelete = cur;
    Node* child;
    Node* childParent;
    char originalColor = toDelete->color;

    if(!cur->left){
        child = cur->right;
        childParent = cur->parent;
        transplant(root, cur, cur->right);
    }else if(!cur->right){
        child = cur->left;
        childParent = cur->parent;
        transplant(root, cur, cur->left);
    }else{
        Node* successor = findMin(cur->right);
        originalColor = successor->color;
        child = successor->right;
        childParent = successor->parent;
        if(successor->parent == cur){
            childParent = successor;
        }else{
            transplant(root, successor, successor->right);
            successor->right = cur->right;
            successor->right->parent = successor;
        }
        transplant(root, cur, successor);
        successor->left = cur->left;
        successor->left->parent = successor;
        successor->color = cur->color;
    }
    delete toDelete;
    if(originalColor == 'B')
        fixDelete(root, child, childParent);
    return root;
}

void inOrder (Node* root){
    if (root){
        inOrder(root->left);
        cout << root->key << '(' << root->color << ") ";
        inOrder(root->right);
    }
}

int main(){
    Node* root = nullptr;

    int keys[] = {10, 20, 30, 15, 25, 5, 1, 7};
    for(int k : keys)
        root = insert(root, k);

    inOrder(root);
    cout << endl;

    root = removeNode(root, 20);
    cout << endl;
    inOrder(root);
    cout << endl <<"height: " << Height(root) << "\n\n";

    return 0;
}