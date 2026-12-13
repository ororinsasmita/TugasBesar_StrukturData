# Courier Delivery System
Simulasi console C++17 berdasarkan laporan kelompok 8. Queue FIFO, MLL parent-child, graph adjacency list berbobot dua arah, Dijkstra manual.

## Build (terminal VS Code / Git Bash)
```
g++ -std=c++17 -Wall -Wextra main.cpp queue.cpp mll.cpp graph.cpp courier.cpp -o courier.exe
./courier.exe
```
Mulai dengan menu 1 untuk menambah hero. Lokasi 0 Fountain, 1 Secret Shop, 2 Top Lane, 3 Mid Lane, 4 Bot Lane, 5 Jungle.

## Asumsi tambahan
Gold awal dimasukkan pengguna. Upgrade 1000 gold, maksimal sekali, waktu dibagi dua. Jual item mengembalikan 50% harga (pembulatan ke bawah); buang tanpa refund. Magic Stick 200 gold adalah tambahan katalog. Hero dengan request aktif tidak dapat dihapus. Pengiriman gagal karena slot penuh mengembalikan gold dan tidak memindahkan courier. Request selesai/gagal ditampilkan langsung, tidak disimpan sebagai riwayat. Data hanya di memori. Pencarian hero menggunakan ID. Tidak ada stash terpisah. Semua angka simulasi bukan angka resmi game.

## Modul
- types: data bentukan
- queue: antrean linked list
- mll: hero dan inventory
- graph: peta dan Dijkstra O(V²+E)
- courier: transaksi dan integrasi
- main: menu console
