// ============================================================
//  ds_library.h  -  Campus Navigator own Data Structures library
//  CS-250 Data Structures and Algorithms - header-only templates
//  NO STL containers are used for these core structures.
//  Structures: Singly LinkedList, Queue, Stack,
//              Sorted Linked List (priority queue), BST.
// ============================================================
#ifndef DS_LIBRARY_H
#define DS_LIBRARY_H

#include <string>

// ---------------- Singly Linked List ----------------
template <typename T>
struct LLNode {
    T data;
    LLNode* next;
    LLNode(const T& d) : data(d), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    LLNode<T>* head;
    LLNode<T>* tail;
    int count;
public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedList() { clear(); }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void clear() {
        while (head) { LLNode<T>* t = head; head = head->next; delete t; }
        tail = nullptr; count = 0;
    }
    void pushBack(const T& v) {
        LLNode<T>* n = new LLNode<T>(v);
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }
    void pushFront(const T& v) {
        LLNode<T>* n = new LLNode<T>(v);
        n->next = head; head = n;
        if (!tail) tail = n;
        count++;
    }
    bool removeFirst(const T& v) {
        LLNode<T>* prev = nullptr; LLNode<T>* cur = head;
        while (cur) {
            if (cur->data == v) {
                if (prev) prev->next = cur->next; else head = cur->next;
                if (cur == tail) tail = prev;
                delete cur; count--; return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }
    bool contains(const T& v) const {
        for (LLNode<T>* c = head; c; c = c->next) if (c->data == v) return true;
        return false;
    }
    int size() const { return count; }
    bool empty() const { return count == 0; }
    LLNode<T>* getHead() const { return head; }
};

// ---------------- Queue (FIFO) - powers BFS ----------------
template <typename T>
class Queue {
private:
    LLNode<T>* frontPtr;
    LLNode<T>* rearPtr;
    int count;
public:
    Queue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}
    ~Queue() { while (!empty()) dequeue(); }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& v) {
        LLNode<T>* n = new LLNode<T>(v);
        if (!rearPtr) frontPtr = rearPtr = n;
        else { rearPtr->next = n; rearPtr = n; }
        count++;
    }
    bool dequeue() {
        if (!frontPtr) return false;
        LLNode<T>* t = frontPtr; frontPtr = frontPtr->next;
        if (!frontPtr) rearPtr = nullptr;
        delete t; count--; return true;
    }
    bool front(T& out) const {
        if (!frontPtr) return false;
        out = frontPtr->data; return true;
    }
    bool empty() const { return count == 0; }
    int size() const { return count; }
    // copy contents front->rear into caller array (for display / lab panel)
    int toArray(T* arr, int maxN) const {
        int i = 0;
        for (LLNode<T>* c = frontPtr; c && i < maxN; c = c->next) arr[i++] = c->data;
        return i;
    }
};

// ---------------- Stack (LIFO) - route reconstruction + history ----------------
template <typename T>
class Stack {
private:
    LLNode<T>* topPtr;
    int count;
public:
    Stack() : topPtr(nullptr), count(0) {}
    ~Stack() { T tmp; while (pop(tmp)) {} }
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& v) {
        LLNode<T>* n = new LLNode<T>(v);
        n->next = topPtr; topPtr = n; count++;
    }
    bool pop(T& out) {
        if (!topPtr) return false;
        out = topPtr->data;
        LLNode<T>* t = topPtr; topPtr = topPtr->next; delete t; count--;
        return true;
    }
    bool peek(T& out) const {
        if (!topPtr) return false;
        out = topPtr->data; return true;
    }
    bool empty() const { return count == 0; }
    int size() const { return count; }
    int toArray(T* arr, int maxN) const {  // top -> bottom
        int i = 0;
        for (LLNode<T>* c = topPtr; c && i < maxN; c = c->next) arr[i++] = c->data;
        return i;
    }
};

// ---------------- Sorted Linked List - used as Priority Queue for Dijkstra ----------------
// Always kept in ascending order; removeMin() gives the smallest element.
template <typename T>
class SortedList {
private:
    LLNode<T>* head;
    int count;
public:
    SortedList() : head(nullptr), count(0) {}
    ~SortedList() { T tmp; while (removeMin(tmp)) {} }
    SortedList(const SortedList&) = delete;
    SortedList& operator=(const SortedList&) = delete;

    void insertSorted(const T& v) {   // O(n) insertion, list stays sorted
        LLNode<T>* n = new LLNode<T>(v);
        if (!head || v < head->data) { n->next = head; head = n; }
        else {
            LLNode<T>* c = head;
            while (c->next && c->next->data < v) c = c->next;
            n->next = c->next; c->next = n;
        }
        count++;
    }
    bool removeMin(T& out) {
        if (!head) return false;
        out = head->data;
        LLNode<T>* t = head; head = head->next; delete t; count--;
        return true;
    }
    bool empty() const { return count == 0; }
    int size() const { return count; }
    int toArray(T* arr, int maxN) const {
        int i = 0;
        for (LLNode<T>* c = head; c && i < maxN; c = c->next) arr[i++] = c->data;
        return i;
    }
};

// ---------------- Binary Search Tree - building directory ----------------
// Keyed by Key (std::string building name). In-order traversal = alphabetical.
template <typename Key, typename Value>
class BST {
private:
    struct BNode {
        Key key; Value value; BNode* left; BNode* right;
        BNode(const Key& k, const Value& v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };
    BNode* root;
    int count;
    void destroy(BNode* n) { if (!n) return; destroy(n->left); destroy(n->right); delete n; }
    void inorder(BNode* n, Value* arr, int& i, int maxN) const {
        if (!n || i >= maxN) return;
        inorder(n->left, arr, i, maxN);
        if (i < maxN) arr[i++] = n->value;
        inorder(n->right, arr, i, maxN);
    }
    void prefix(BNode* n, const Key& pre, Value* arr, int& i, int maxN) const {
        if (!n || i >= maxN) return;
        prefix(n->left, pre, arr, i, maxN);
        if (n->key.size() >= pre.size() && n->key.compare(0, pre.size(), pre) == 0 && i < maxN)
            arr[i++] = n->value;
        prefix(n->right, pre, arr, i, maxN);
    }
public:
    BST() : root(nullptr), count(0) {}
    ~BST() { destroy(root); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(const Key& k, const Value& v) {
        BNode** cur = &root;
        while (*cur) {
            if (k < (*cur)->key) cur = &((*cur)->left);
            else if ((*cur)->key < k) cur = &((*cur)->right);
            else { (*cur)->value = v; return; }
        }
        *cur = new BNode(k, v); count++;
    }
    bool search(const Key& k, Value& out) const {
        BNode* cur = root;
        while (cur) {
            if (k < cur->key) cur = cur->left;
            else if (cur->key < k) cur = cur->right;
            else { out = cur->value; return true; }
        }
        return false;
    }
    // all values whose key starts with 'pre', in alphabetical order
    int prefixSearch(const Key& pre, Value* arr, int maxN) const {
        int i = 0; prefix(root, pre, arr, i, maxN); return i;
    }
    int inorderTraversal(Value* arr, int maxN) const {
        int i = 0; inorder(root, arr, i, maxN); return i;
    }
    int size() const { return count; }
};

#endif // DS_LIBRARY_H
