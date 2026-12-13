#include "courier.h"
#include <iostream>
const Item katalog[] = {{1, "Boots of Speed", 500, false},
                        {2, "Mystic Staff", 2700, true},
                        {3, "Tango", 90, false},
                        {4, "Magic Stick", 200, false}};
const int jumlahKatalog = sizeof(katalog) / sizeof(katalog[0]);
bool requestPengiriman(Queue &q, MLL &l, int hero, int item, int &next) {
    auto h = findHero(l, hero);
    if (!h)
        return false;
    for (const auto &i : katalog)
        if (i.id == item && h->data.gold >= i.harga) {
            enqueue(q, Request{next++, hero, i});
            h->data.gold -= i.harga;
            return true;
        }
    return false;
}
bool prosesPengiriman(Queue &q, MLL &l, const Graph &g, Courier &c) {
    Request r;
    if (!dequeue(q, r)) {
        std::cout << "Antrean kosong\n";
        return false;
    }
    auto h = findHero(l, r.hero);
    if (!h) {
        std::cout << "Gagal: hero tidak ada\n";
        return false;
    }
    int shop = r.item.secret ? 1 : 0;
    auto a = cariRuteTercepat(g, c.lokasi, shop), b = cariRuteTercepat(g, shop, h->data.lokasi);
    if (h->data.jumlahItem >= 6 || a.jarak < 0 || b.jarak < 0) {
        h->data.gold += r.item.harga;
        std::cout << "Gagal: slot penuh atau rute tidak tersedia. Gold kembali.\n";
        return false;
    }
    insertItem(*h, r.item);
    c.lokasi = h->data.lokasi;
    ++c.total;
    std::cout << "R" << r.id << " - " << r.item.nama << " | Berhasil\nRute ke toko: ";
    printRoute(g, a);
    std::cout << "\nRute ke hero: ";
    printRoute(g, b);
    std::cout << "\nWaktu: " << (a.jarak + b.jarak) / (c.level ? 2.0 : 1.0) << " detik\n";
    displayInventory(*h);
    return true;
}
bool upgradeCourier(Courier &c, HeroNode &h) {
    if (c.level || h.data.gold < 1000)
        return false;
    h.data.gold -= 1000;
    c.level = 1;
    return true;
}
void tampilStatusCourier(const Courier &c, const Graph &g) {
    std::cout << "Lokasi: " << g.nama[c.lokasi] << " | Level: " << c.level
              << " | Total berhasil: " << c.total << '\n';
}
