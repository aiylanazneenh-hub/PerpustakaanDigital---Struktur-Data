#include "grafbuku.h"
#include <QQueue>

int GrafBuku::hitungBobot(const Buku &a, const Buku &b)
{
    int skor = 0;
    if (a.kategori.compare(b.kategori, Qt::CaseInsensitive) == 0)   skor += 2;
    if (a.pengarang.compare(b.pengarang, Qt::CaseInsensitive) == 0) skor += 1;
    return skor;
}

void GrafBuku::urutkanTetangga(int v)
{
    // insertion sort: bobot terbesar lebih dulu (stabil)
    QVector<Edge> &e = m_adj[v];
    for (int i = 1; i < e.size(); i++) {
        Edge kunci = e[i];
        int j = i - 1;
        while (j >= 0 && e[j].bobot < kunci.bobot) {
            e[j + 1] = e[j];
            j--;
        }
        e[j + 1] = kunci;
    }
}

void GrafBuku::bangun(const QVector<Buku> &data)
{
    m_simpul = data;
    m_adj.clear();
    m_adj.resize(m_simpul.size());

    for (int i = 0; i < m_simpul.size(); i++) {
        for (int j = i + 1; j < m_simpul.size(); j++) {
            int w = hitungBobot(m_simpul[i], m_simpul[j]);
            if (w > 0) {
                m_adj[i].append({j, w});
                m_adj[j].append({i, w});
            }
        }
    }
    for (int i = 0; i < m_simpul.size(); i++) urutkanTetangga(i);
}

int GrafBuku::jumlahEdge() const
{
    int total = 0;
    for (const auto &e : m_adj) total += e.size();
    return total / 2;
}

int GrafBuku::cariIndeksById(int id) const
{
    for (int i = 0; i < m_simpul.size(); i++)
        if (m_simpul[i].id == id) return i;
    return -1;
}

QVector<HasilRekomendasi> GrafBuku::rekomendasi(int idAsal, int maks) const
{
    QVector<HasilRekomendasi> hasil;
    int awal = cariIndeksById(idAsal);
    if (awal == -1) return hasil;

    QVector<int> level(m_simpul.size(), -1);
    QQueue<int> antrian;
    antrian.enqueue(awal);
    level[awal] = 0;

    while (!antrian.isEmpty() && hasil.size() < maks) {
        int u = antrian.dequeue();
        if (u != awal) hasil.append({u, level[u]});
        for (const Edge &e : m_adj[u]) {
            if (level[e.tujuan] == -1) {
                level[e.tujuan] = level[u] + 1;
                antrian.enqueue(e.tujuan);
            }
        }
    }
    return hasil;
}




