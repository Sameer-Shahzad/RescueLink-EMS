#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "../../nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;


template <typename T>
struct BSTNode {
    T data;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(T val) : data(val), left(nullptr), right(nullptr) {}
};


template <typename T>
class BST {
private:
    BSTNode<T>* root;
    
    
    BSTNode<T>* insertHelper(BSTNode<T>* node, T val) {
        if (node == nullptr) {
            return new BSTNode<T>(val);
        }
        
        if (val < node->data) {
            node->left = insertHelper(node->left, val);
        } else if (val > node->data) {
            node->right = insertHelper(node->right, val);
        }
        
        return node;
    }
    
    
    T* searchHelper(BSTNode<T>* node, T val) {
        if (node == nullptr) {
            return nullptr;
        }
        
        if (val == node->data) {
            return &node->data;
        } else if (val < node->data) {
            return searchHelper(node->left, val);
        } else {
            return searchHelper(node->right, val);
        }
    }
    
    
    void displayHelper(BSTNode<T>* node) {
        if (node) {
            displayHelper(node->left);
            cout << node->data << endl;
            displayHelper(node->right);
        }
    }
    
    
    void saveHelperJSON(BSTNode<T>* node, json& arr) {
        if (node == nullptr) {
            return;
        }
        
        saveHelperJSON(node->left, arr);
        arr.push_back(node->data);
        saveHelperJSON(node->right, arr);
    }
    
    
    void destroyTree(BSTNode<T>* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }
    
public:
    BST() : root(nullptr) {}
    
    ~BST() {
        destroyTree(root);
    }
    
    void insert(T val) {
        root = insertHelper(root, val);
    }
    
    T* search(T val) {
        return searchHelper(root, val);
    }
    
    void display() {
        if (root == nullptr) {
            cout << "[Empty BST]" << endl;
            return;
        }
        displayHelper(root);
    }
    
    json saveToJSON() {
        json arr = json::array();
        saveHelperJSON(root, arr);
        return arr;
    }
    
    bool isEmpty() {
        return root == nullptr;
    }
};

#endif
