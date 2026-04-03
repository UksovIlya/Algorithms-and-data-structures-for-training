#include <iostream>
#include <vector>

using namespace std;

struct Node {
    string name;
    vector<string>* phones = new vector<string>();
    Node* left;
    Node* right;
};

// Вставка новой записи в телефонный справочник (бинарное дерево поиска).
Node* insert(Node* root, string name, string phone) {
    if (root == nullptr) {
        Node* new_node = new Node();
        new_node->name = name;
        new_node->phones->push_back(phone);
        new_node->left = nullptr;
        new_node->right = nullptr;
        return new_node;
    }

    if (name == root->name) {
        root->phones->push_back(phone);
    } else if (name < root->name) {
        root->left = insert(root->left, name, phone);
    } else {
        root->right = insert(root->right, name, phone);
    }

    return root;
}

// Поиск контакта по имени и вывод всех номеров телефонов.
Node* find(Node* root) {
    string name;
    cout << "Enter name to search: ";
    cin >> name;
    if (root == nullptr) {
        return nullptr;
    }

    if (name == root->name) {
        cout << "Phones for " << name << ": ";
        for (int i = 0; i < root->phones->size(); ++i) {
            cout << (*root->phones)[i] << " ";
        }
        cout << endl;
        return root;
    } else if (name < root->name) {
        return find(root->left);
    } else {
        return find(root->right);
    }
}

// Основная функция с тестами справочника.
int main(){
    Node* root = nullptr;
    root = insert(root, "Alice", "1234567890");
    root = insert(root, "Bob", "0987654321");
    root = insert(root, "Alice", "5555555555");

    find(root);

    return 0;
}

