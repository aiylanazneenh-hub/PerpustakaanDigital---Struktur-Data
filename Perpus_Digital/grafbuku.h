#pragma once
#include <QVector>
#include "buku.h"

struct Edge {
    int tujuan;
    int bobot;
};

struct HasilRekomendasi {
    int indeks;   // indeks simpul
    int jarak;    // jumlah langkah dari buku asal
};

// Graf tak berarah berbobot (adjacency list).
// Bobot: kategori sama = +2, pengarang sama = +1.
class GrafBuku {
public:
    void bangun(const QVector<Buku> &data);

    int jumlahSimpul() const { return m_simpul.size(); }
    int jumlahEdge() const;
    const Buku &buku(int i) const { return m_simpul[i]; }
    const QVector<Edge> &tetangga(int i) const { return m_adj[i]; }
    int cariIndeksById(int id) const;

    // BFS dari buku idAsal, maksimal 'maks' hasil
    QVector<HasilRekomendasi> rekomendasi(int idAsal, int maks) const;

private:
    static int hitungBobot(const Buku &a, const Buku &b);
    void urutkanTetangga(int v);

    QVector<Buku> m_simpul;
    QVector<QVector<Edge>> m_adj;
};

