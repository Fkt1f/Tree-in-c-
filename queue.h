#ifndef QUEUE_H
#define QUEUE_H

struct AVLNode;

struct QueueNode {
    AVLNode* data;
    QueueNode* next;
    QueueNode(AVLNode* val);
};

struct Queue {
    QueueNode* front;
    QueueNode* back;
    Queue();
    ~Queue();
    void push(AVLNode* val);
    AVLNode* pop();
    bool empty() const;
};

#endif