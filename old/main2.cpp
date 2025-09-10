#include<iostream>
#include <ostream>
#include<stdlib.h>
#include<stdio.h>

using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;
    Node* tail; // for O(1) append
    int count;  // for O(1) size
public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedList() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
    // Append a node with value 'val' at the end (O(1))
    void add(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }
    // Alias for add
    void insert(int val) { add(val); }
    // Remove the first node with value 'val'
    void remove(int val) {
        if (!head) return;
        if (head->data == val) {
            Node* toDelete = head;
            head = head->next;
            if (toDelete == tail) tail = nullptr;
            delete toDelete;
            count--;
            return;
        }
        Node* current = head;
        while (current->next && current->next->data != val) {
            current = current->next;
        }
        if (current->next) {
            Node* toDelete = current->next;
            current->next = current->next->next;
            if (toDelete == tail) tail = current;
            delete toDelete;
            count--;
        }
    }
    // Find the index of the first occurrence of value 'val', or -1 if not found
    int find(int val) {
        Node* temp = head;
        int index = 0;
        while (temp) {
            if (temp->data == val) return index;
            temp = temp->next;
            index++;
        }
        return -1;
    }
    // Get the size of the list (O(1))
    int size() const { return count; }
    void print() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main(){

    LinkedList list;
    // Add elements
    list.add(10);
    list.add(20);
    list.add(30);
    list.add(20);
    cout << "List after adding 10, 20, 30, 20: ";
    list.print();
    cout << "Size: " << list.size() << endl;

    // Find elements
    cout << "Index of 20: " << list.find(20) << endl;
    cout << "Index of 30: " << list.find(30) << endl;
    cout << "Index of 40: " << list.find(40) << endl;

    // Remove an element
    list.remove(20);
    cout << "List after removing first 20: ";
    list.print();
    cout << "Size: " << list.size() << endl;

    // Remove head
    list.remove(10);
    cout << "List after removing 10: ";
    list.print();
    cout << "Size: " << list.size() << endl;

    // Remove tail
    list.remove(30);
    cout << "List after removing 30: ";
    list.print();
    cout << "Size: " << list.size() << endl;

    // Remove last element
    list.remove(20);
    cout << "List after removing last 20: ";
    list.print();
    cout << "Size: " << list.size() << endl;

    return 0;
}