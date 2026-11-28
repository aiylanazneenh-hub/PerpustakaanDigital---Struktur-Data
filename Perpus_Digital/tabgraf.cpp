#include "tabgraf.h"
#include "graphview.h"
#include <QSet>
#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace {
constexpr int MAKS_REKOMENDASI = 5;   // jumlah rekomendasi maksimal (sama seperti versi konsol)
}

TabGraf::TabGraf(QWidget *parent) : QWidget(parent)
{
    m_lblGraf = new QLabel("Graf belum dimuat");
    m_lblGraf->setWordWrap(true);   // supaya legenda panjang tidak melebarkan kolom kiri

    m_view = new GrafView;

    m_cbBukuAsal = new QComboBox;
    m_cbBukuAsal->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_cbBukuAsal->setMinimumContentsLength(24);

    auto *btnCari = new QPushButton("Tampilkan Rekomendasi");

    m_tblRekom = new QTableWidget(0, 5);
    m_tblRekom->setHorizontalHeaderLabels({"ID", "Judul", "Kategori", "Pengarang", "Jarak"});
    m_tblRekom->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblRekom->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tblRekom->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tblRekom->verticalHeader()->setVisible(false);
    m_tblRekom->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tblRekom->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    // kiri: gambar graf
    auto *kiri = new QVBoxLayout;
    kiri->addWidget(m_lblGraf);
    kiri->addWidget(m_view, 1);

    // kanan: pilihan buku acuan + tabel rekomendasi
    auto *baris = new QHBoxLayout;
    baris->addWidget(new QLabel("Buku acuan:"));
    baris->addWidget(m_cbBukuAsal, 1);

    auto *kanan = new QVBoxLayout;
    kanan->addLayout(baris);
    kanan->addWidget(btnCari);
    kanan->addWidget(new QLabel("Buku sejenis (hasil BFS):"));
    kanan->addWidget(m_tblRekom, 1);

    auto *utama = new QHBoxLayout(this);
    utama->addLayout(kiri, 1);
    utama->addLayout(kanan, 1);

    connect(btnCari, &QPushButton::clicked, this, &TabGraf::tampilkanRekomendasi);
    connect(m_cbBukuAsal, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() { tampilkanRekomendasi(); });
}

void TabGraf::perbarui(const GrafBuku &graf)
{
    m_graf = &graf;
    isiComboBuku();

    m_lblGraf->setText(QString("Graf buku: %1 simpul, %2 edge\n"
                               "Merah = buku acuan, hijau = rekomendasi, garis lebih tebal = lebih mirip")
                           .arg(graf.jumlahSimpul()).arg(graf.jumlahEdge()));

    tampilkanRekomendasi();   // sekaligus menggambar ulang graf
}

void TabGraf::isiComboBuku()
{
    // simpan pilihan sebelumnya agar tidak berpindah buku saat data diperbarui
    const int idSebelumnya = (m_cbBukuAsal->currentIndex() >= 0)
                                 ? m_cbBukuAsal->currentData().toInt() : -1;

    m_cbBukuAsal->blockSignals(true);
    m_cbBukuAsal->clear();
    if (m_graf) {
        for (int i = 0; i < m_graf->jumlahSimpul(); i++) {
            const Buku &b = m_graf->buku(i);
            m_cbBukuAsal->addItem(QString("[%1] %2").arg(b.id).arg(b.judul), b.id);
        }
    }
    int posisi = m_cbBukuAsal->findData(idSebelumnya);
    if (posisi < 0 && m_cbBukuAsal->count() > 0) posisi = 0;
    m_cbBukuAsal->setCurrentIndex(posisi);
    m_cbBukuAsal->blockSignals(false);
}

void TabGraf::tampilkanRekomendasi()
{
    m_tblRekom->clearSpans();
    m_tblRekom->clearContents();
    m_tblRekom->setRowCount(0);

    if (!m_graf) return;
    if (m_cbBukuAsal->currentIndex() < 0) {       // belum ada buku
        m_view->gambar(*m_graf, -1, QSet<int>());
        return;
    }

    const int idAsal = m_cbBukuAsal->currentData().toInt();
    const int indeksAsal = m_graf->cariIndeksById(idAsal);
    const QVector<HasilRekomendasi> hasil = m_graf->rekomendasi(idAsal, MAKS_REKOMENDASI);

    // gambar graf: asal = merah, hasil rekomendasi = hijau
    QSet<int> indeksHasil;
    for (const HasilRekomendasi &h : hasil) indeksHasil.insert(h.indeks);
    m_view->gambar(*m_graf, indeksAsal, indeksHasil);

    if (hasil.isEmpty()) {
        m_tblRekom->setRowCount(1);
        auto *item = new QTableWidgetItem("Tidak ada buku sejenis untuk buku ini");
        item->setTextAlignment(Qt::AlignCenter);
        m_tblRekom->setItem(0, 0, item);
        m_tblRekom->setSpan(0, 0, 1, m_tblRekom->columnCount());
        return;
    }

    m_tblRekom->setRowCount(hasil.size());
    for (int r = 0; r < hasil.size(); r++) {
        const Buku &b = m_graf->buku(hasil[r].indeks);

        auto buatItem = [](const QString &teks, bool tengah) {
            auto *it = new QTableWidgetItem(teks);
            if (tengah) it->setTextAlignment(Qt::AlignCenter);
            return it;
        };
        m_tblRekom->setItem(r, 0, buatItem(QString::number(b.id), true));
        m_tblRekom->setItem(r, 1, buatItem(b.judul, false));
        m_tblRekom->setItem(r, 2, buatItem(b.kategori, false));
        m_tblRekom->setItem(r, 3, buatItem(b.pengarang, false));
        m_tblRekom->setItem(r, 4, buatItem(QString("%1 langkah").arg(hasil[r].jarak), true));
    }
}