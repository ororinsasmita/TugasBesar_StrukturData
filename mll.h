#pragma once
#include "types.h"
struct ItemNode {
    Item data;
    ItemNode *next = nullptr;
};
struct HeroNode {
    Hero data;
    HeroNode *next = nullptr;
    ItemNode *firstItem = nullptr;
};
struct MLL {
    HeroNode *first = nullptr;
};
HeroNode *findHero(const MLL &, int);
bool insertHero(MLL &, Hero);
bool deleteHero(MLL &, int);
void displayHero(const MLL &);
bool insertItem(HeroNode &, Item);
ItemNode *findItem(const HeroNode &, int);
bool deleteItem(HeroNode &, int);
void displayInventory(const HeroNode &);
void clearMLL(MLL &);
