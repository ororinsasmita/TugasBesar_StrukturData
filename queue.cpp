#include "queue.h"
#include <iostream>
void enqueue(Queue &q, Request r) {
    auto p = new QNode{r};
    if (q.tail)
        q.tail->next = p;
    else
        q.head = p;
    q.tail = p;
}
bool dequeue(Queue &q, Request &r) {
    if (!q.head)
        return false;
    auto p = q.head;
    r = p->data;
    q.head = p->next;
    if (!q.head)
        q.tail = nullptr;
    delete p;
    return true;
}
bool isEmptyQueue(const Queue &q) {
    return !q.head;
}
const Request *peekFront(const Queue &q) {
    return q.head ? &q.head->data : nullptr;
}
void displayQueue(const Queue &q) {
    if (!q.head)
        std::cout << "Antrean kosong\n";
    for (auto p = q.head; p; p = p->next)
        std::cout << "R" << p->data.id << " | Hero " << p->data.hero << " | " << p->data.item.nama
                  << " | " << p->data.status << '\n';
}
bool pending(const Queue &q, int id) {
    for (auto p = q.head; p; p = p->next)
        if (p->data.hero == id)
            return true;
    return false;
}
void clearQueue(Queue &q) {
    Request r;
    while (dequeue(q, r)) {
    }
}
