#pragma once
#include "queue.h"
#include "mll.h"
#include "graph.h"
extern const Item katalog[];
extern const int jumlahKatalog;
bool requestPengiriman(Queue &, MLL &, int, int, int &);
bool prosesPengiriman(Queue &, MLL &, const Graph &, Courier &);
bool upgradeCourier(Courier &, HeroNode &);
void tampilStatusCourier(const Courier &, const Graph &);
