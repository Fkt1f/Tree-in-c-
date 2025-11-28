#include "queue.h"
#include "avl_tree.h"
using namespace std;

QueueNode::QueueNode(AVLNode* val) {
    data = val; 
    next = nullptr;
}

Queue::Queue() {
    front = nullptr; 
    back = nullptr;
}

Queue::~Queue() {
    while (!empty()) {
        pop();
    }
}

void Queue::push(AVLNode* val) {
    QueueNode* node = new QueueNode(val);
    if (!back) {
        front = node;
        back = node;
    }
    else {
        back->next = node;
        back = node;
    }
}

AVLNode* Queue::pop() {
    if (!front) { 
        return nullptr;
    }
    QueueNode* temp = front;
    AVLNode* val = temp->data;
    front = front->next;

    if (!front) {
        back = nullptr;
    }
    delete temp;
    return val;
}

bool Queue::empty() const {
    return front == nullptr;
}