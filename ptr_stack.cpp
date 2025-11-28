#include "ptr_stack.h"
#include <iostream>
using namespace std;

void initPtrStack(PtrStack* st) {
    st->capacity = 10;
    st->data = new void* [st->capacity];
    st->size = 0;
}

void destroyPtrStack(PtrStack* st) {
    delete[] st->data;
    st->data = nullptr;
    st->size = 0;
    st->capacity = 0;
}

void pushPtr(PtrStack* st, void* el) {
    if (st->size >= st->capacity) {
        int newCap = st->capacity * 2;
        void** newData = new void* [newCap];
        for (int i = 0; i < st->size; ++i) {
            newData[i] = st->data[i];
        }
        delete[] st->data;
        st->data = newData;
        st->capacity = newCap;
    }
    st->data[st->size] = el;
    ++st->size;
}

void* popPtr(PtrStack* st) {
    if (st->size <= 0) {
        throw "Error size!";
    }
    --st->size;
    return st->data[st->size];
}

void* topPtr(PtrStack* st) {
    if (st->size <= 0) {
        throw "Error size!";
    }
    return st->data[st->size - 1];
}

bool isPtrStackEmpty(PtrStack* st) {
    return st->size == 0;
}