#pragma once
#include <QString>

// Kapasitas maksimal koleksi buku
constexpr int MAX_BUKU = 100;

struct Buku {
    int id = 0;
    QString judul;
    QString pengarang;
    QString kategori;
    int tahun = 0;
    double rating = 0.0;
};