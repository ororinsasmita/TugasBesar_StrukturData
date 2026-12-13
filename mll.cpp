#include "mll.h"
#include <iostream>
HeroNode *findHero(const MLL &l, int id) {
    for (auto p = l.first; p; p = p->next)
        if (p->data.id == id)
            return p;
    return nullptr;
}
bool insertHero(MLL &l, Hero h) {
    if (findHero(l, h.id) || h.id <= 0 || h.gold < 0 || h.lokasi < 0 || h.lokasi >= 6)
        return false;
    h.jumlahItem = 0;
    l.first = new HeroNode{h, l.first, nullptr};
    return true;
}
bool deleteHero(MLL &l, int id) {
    HeroNode **p = &l.first;
    while (*p && (*p)->data.id != id)
        p = &(*p)->next;
    if (!*p)
        return false;
    auto h = *p;
    *p = h->next;
    while (h->firstItem) {
        auto i = h->firstItem;
        h->firstItem = i->next;
        delete i;
    }
    delete h;
    return true;
}
void displayHero(const MLL &l) {
    if (!l.first)
        std::cout << "Belum ada hero\n";
    for (auto p = l.first; p; p = p->next)
        std::cout << p->data.id << " | " << p->data.nama << " | Gold: " << p->data.gold
                  << " | Lokasi: " << p->data.lokasi << " | Slot: " << p->data.jumlahItem << "/6\n";
}
bool insertItem(HeroNode &h, Item i) {
    if (h.data.jumlahItem >= 6)
        return false;
    h.firstItem = new ItemNode{i, h.firstItem};
    ++h.data.jumlahItem;
    return true;
}
ItemNode *findItem(const HeroNode &h, int id) {
    for (auto p = h.firstItem; p; p = p->next)
        if (p->data.id == id)
            return p;
    return nullptr;
}
bool deleteItem(HeroNode &h, int id) {
    ItemNode **p = &h.firstItem;
    while (*p && (*p)->data.id != id)
        p = &(*p)->next;
    if (!*p)
        return false;
    auto i = *p;
    *p = i->next;
    delete i;
    --h.data.jumlahItem;
    return true;
}
void displayInventory(const HeroNode &h) {
    std::cout << h.data.nama << " (" << h.data.jumlahItem << "/6)\n";
    for (auto p = h.firstItem; p; p = p->next)
        std::cout << p->data.id << " | " << p->data.nama << '\n';
}
void clearMLL(MLL &l) {
    while (l.first)
        deleteHero(l, l.first->data.id);
}
