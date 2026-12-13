#include "courier.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
int input(const char *prompt) {
    for (;;) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s))
            std::exit(0);
        std::istringstream in(s);
        int n;
        char extra;
        if (in >> n && !(in >> extra))
            return n;
        std::cout << "Masukkan bilangan bulat.\n";
    }
}
int main() {
    Queue q;
    MLL l;
    Graph g;
    Courier c;
    createGraph(g);
    int next = 1;
    for (;;) {
        std::cout << "\n=== DOTA 2 Courier Delivery ===\n1. Kelola Hero\n2. Beli Item\n3. Lihat "
                     "Antrean\n4. Proses Pengiriman\n5. Inventory\n6. Buang/Jual Item\n7. Peta dan "
                     "Rute\n8. Upgrade Courier\n9. Status Courier\n0. Keluar\n";
        int m = input("Pilihan: ");
        if (m == 0)
            break;
        if (m == 1) {
            int s = input("1 Tambah | 2 Lihat | 3 Cari | 4 Hapus: ");
            if (s == 1) {
                int id = input("ID: ");
                std::string nama;
                std::cout << "Nama: ";
                std::getline(std::cin, nama);
                int gold = input("Gold awal: ");
                displayPeta(g);
                int loc = input("ID lokasi: ");
                std::cout << (insertHero(l, {id, nama, gold, loc}) ? "Berhasil"
                                                                   : "Data tidak valid")
                          << '\n';
            } else if (s == 2)
                displayHero(l);
            else if (s == 3) {
                auto h = findHero(l, input("ID hero: "));
                if (h) {
                    std::cout << h->data.nama << " | Gold: " << h->data.gold << '\n';
                    displayInventory(*h);
                } else
                    std::cout << "Tidak ditemukan\n";
            } else if (s == 4) {
                int id = input("ID hero: ");
                std::cout << (!pending(q, id) && deleteHero(l, id)
                                  ? "Berhasil"
                                  : "Gagal: hero tidak ada atau request aktif")
                          << '\n';
            }
        } else if (m == 2) {
            for (int i = 0; i < jumlahKatalog; i++)
                std::cout << katalog[i].id << " " << katalog[i].nama << " " << katalog[i].harga
                          << (katalog[i].secret ? " Secret" : " Base") << '\n';
            int h = input("ID hero: "), i = input("ID item: ");
            std::cout << (requestPengiriman(q, l, h, i, next) ? "Request masuk"
                                                              : "Gagal: data atau gold")
                      << '\n';
        } else if (m == 3)
            displayQueue(q);
        else if (m == 4)
            prosesPengiriman(q, l, g, c);
        else if (m == 5) {
            int id = input("ID hero (0 semua): ");
            if (!id) {
                for (auto h = l.first; h; h = h->next)
                    displayInventory(*h);
            } else if (auto h = findHero(l, id))
                displayInventory(*h);
            else
                std::cout << "Hero tidak ada\n";
        } else if (m == 6) {
            auto h = findHero(l, input("ID hero: "));
            if (!h) {
                std::cout << "Hero tidak ada\n";
                continue;
            }
            displayInventory(*h);
            int id = input("ID item: ");
            auto i = findItem(*h, id);
            if (!i) {
                std::cout << "Item tidak ada\n";
                continue;
            }
            int mode = input("1 Jual (50%) | 2 Buang: ");
            if (mode != 1 && mode != 2)
                continue;
            int refund = mode == 1 ? i->data.harga / 2 : 0;
            deleteItem(*h, id);
            h->data.gold += refund;
        } else if (m == 7) {
            displayPeta(g);
            int a = input("Asal: "), b = input("Tujuan: ");
            auto r = cariRuteTercepat(g, a, b);
            printRoute(g, r);
            if (r.jarak >= 0)
                std::cout << " = " << r.jarak << " detik";
            std::cout << '\n';
        } else if (m == 8) {
            auto h = findHero(l, input("ID hero pembayar (1000 gold): "));
            std::cout << (h && upgradeCourier(c, *h) ? "Upgrade berhasil" : "Upgrade gagal")
                      << '\n';
        } else if (m == 9)
            tampilStatusCourier(c, g);
        else
            std::cout << "Pilihan tidak valid\n";
    }
    clearQueue(q);
    clearMLL(l);
    clearGraph(g);
}
