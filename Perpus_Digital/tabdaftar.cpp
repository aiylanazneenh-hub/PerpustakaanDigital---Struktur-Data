#include "tabdaftar.h"
#include "tabelbuku.h"
#include <QComboBox>
#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

// ---------- pembanding untuk sorting ----------
static bool idNaik(const Buku &a, const Buku &b)      { return a.id < b.id; }
static bool tahunNaik(const Buku &a, const Buku &b)   { return a.tahun < b.tahun; }
static bool tahunTurun(const Buku &a, const Buku &b)  { return a.tahun > b.tahun; }
static bool ratingNaik(const Buku &a, const Buku &b)  { return a.rating < b.rating; }
static bool ratingTurun(const Buku &a, const Buku &b) { return a.rating > b.rating; }

// ---------- merge sort ----------
static void gabung(QVector<Buku> &a, QVector<Buku> &bantu, int kiri, int tengah, int kanan,
                   bool (*lebihDulu)(const Buku &, const Buku &))
{
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        if (lebihDulu(a[j], a[i])) bantu[k++] = a[j++];
        else                       bantu[k++] = a[i++];
    }
    while (i <= tengah) bantu[k++] = a[i++];
    while (j <= kanan)  bantu[k++] = a[j++];
    for (k = kiri; k <= kanan; k++) a[k] = bantu[k];
}

void TabDaftar::mergeSort(QVector<Buku> &a, QVector<Buku> &bantu, int kiri, int kanan,
                          bool (*lebihDulu)(const Buku &, const Buku &))
{
    if (kiri >= kanan) return;
    int tengah = (kiri + kanan) / 2;
    mergeSort(a, bantu, kiri, tengah, lebihDulu);
    mergeSort(a, bantu, tengah + 1, kanan, lebihDulu);
    gabung(a, bantu, kiri, tengah, kanan, lebihDulu);
}

// ---------- tampilan ----------
TabDaftar::TabDaftar(QWidget *parent) : QWidget(parent)
{
    auto *lay = new QVBoxLayout(this);

    auto *atas = new QHBoxLayout;
    atas->addWidget(new QLabel("Urutkan (Merge Sort):"));
    m_cbUrut = new QComboBox;
    m_cbUrut->addItems({"Default (urutan ID)",
                        "Tahun terbit (terlama -> terbaru)",
                        "Tahun terbit (terbaru -> terlama)",
                        "Rating (terendah -> tertinggi)",
                        "Rating (tertinggi -> terendah)"});
    atas->addWidget(m_cbUrut, 1);
    lay->addLayout(atas);

    m_tabel = buatTabelBuku(this);
    lay->addWidget(m_tabel, 1);

    m_lblTotal = new QLabel;
    lay->addWidget(m_lblTotal);

    connect(m_cbUrut, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &TabDaftar::terapkanUrutan);
}

void TabDaftar::perbarui(const QVector<Buku> &data)
{
    m_data = data;
    terapkanUrutan();
}

void TabDaftar::terapkanUrutan()
{
    QVector<Buku> salinan = m_data;   // urutkan salinan, data asli tidak berubah
    QVector<Buku> bantu(salinan.size());

    bool (*cmp)(const Buku &, const Buku &) = idNaik;
    switch (m_cbUrut->currentIndex()) {
    case 1: cmp = tahunNaik;   break;
    case 2: cmp = tahunTurun;  break;
    case 3: cmp = ratingNaik;  break;
    case 4: cmp = ratingTurun; break;
    default: break;
    }
    if (!salinan.isEmpty()) mergeSort(salinan, bantu, 0, salinan.size() - 1, cmp);

    isiTabelBuku(m_tabel, salinan);
    m_lblTotal->setText(QString("Total: %1 buku").arg(m_data.size()));
}
