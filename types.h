#pragma once
#include <string>
struct Item {
    int id;
    std::string nama;
    int harga;
    bool secret;
};
struct Hero {
    int id;
    std::string nama;
    int gold, lokasi, jumlahItem = 0;
};
struct Request {
    int id, hero;
    Item item;
    std::string status = "Menunggu";
};
struct Courier {
    int lokasi = 0, level = 0, total = 0;
};
