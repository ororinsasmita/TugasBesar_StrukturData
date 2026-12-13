#pragma once
#include "types.h"
struct QNode {
    Request data;
    QNode *next = nullptr;
};
struct Queue {
    QNode *head = nullptr, *tail = nullptr;
};
void enqueue(Queue &, Request);
bool dequeue(Queue &, Request &);
bool isEmptyQueue(const Queue &);
const Request *peekFront(const Queue &);
void displayQueue(const Queue &);
bool pending(const Queue &, int);
void clearQueue(Queue &);
