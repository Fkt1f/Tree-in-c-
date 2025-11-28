#ifndef PTR_STACK_H
#define PTR_STACK_H

struct PtrStack {
    void** data;
    int size;
    int capacity;
};

void initPtrStack(PtrStack* st);
void destroyPtrStack(PtrStack* st);
void pushPtr(PtrStack* st, void* el);
void* popPtr(PtrStack* st);
void* topPtr(PtrStack* st);
bool isPtrStackEmpty(PtrStack* st);

#endif