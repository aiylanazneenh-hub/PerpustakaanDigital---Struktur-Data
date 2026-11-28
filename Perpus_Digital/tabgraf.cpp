#include "tabgraf.h"
#include "graphview.h"
#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

TabGraf::TabGraf(QWidget *parent) : QWidget(parent)
{
    auto *lay = new QHBoxLayout(this);

    // kiri: visualisasi graf
    auto *kiri = new QVBoxLayout;
    m_view = new GrafView;
    kiri->addWidget(m_view, 1);
    m_lblGraf = new QLabel;
    kiri->addWidget(m_lblGraf);
    auto *legenda = new QLabel(
        "Garis tebal biru = kategori sama + pengarang sama (bobot 3) | "
        "biru = kategori sama (2) | oranye = pengarang sama (1)\n"
        "Merah = buku asal, hijau = hasil rekomendasi");
    legenda->setWordWrap(true);
    kiri->addWidget(legenda);
    lay->addLayout(kiri, 3);

    // kanan: rekomendasi
    auto *kanan = new QVBoxLayout;
    kanan->addWidget(new QLabel("Rekomendasi buku sejenis (BFS):"));
    m_cbBukuAsal = new QComboBox;
    kanan->addWidget(m_cbBukuAsal);

    m_tblRekom = new QTableWidget;
    m_tblRekom->setColumnCount(4);
    m_tblRekom->setHorizontalHeaderLabels({"ID", "Judul", "Kategori", "Jarak"});
    m_tblRekom->verticalHeader()->setVisible(false);
    m_tblRekom->setAlternatingRowColors(true);
    m_tblRekom->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblRekom->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_tblRekom->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    kanan->addWidget(m_tblRekom, 1);
    lay->addLayout(kanan, 2);

    connect(m_cbBukuAsal, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &TabGraf::tampilkanRekomendasi);
}

void TabGraf::perbarui(const GrafBuku &graf)
{
    m_graf = &graf;
    isiComboBuku();
    tampilkanRekomendasi();
}

void TabGraf::isiComboBuku()
{
    const QVariant terpilih = m_cbBukuAsal->currentData();
    m_cbBukuAsal->blockSignals(true);
    m_cbBukuAsal->clear();
    for (int i = 0; i < m_graf->jumlahSimpul(); i++) {
        const Buku &b = m_graf->buku(i);
        m_cbBukuAsal->addItem(QString("[%1] %2").arg(b.id).arg(b.judul), b.id);
    }
    int idx = terpilih.isValid() ? m_cbBukuAsal->findData(terpilih) : 0;
    m_cbBukuAsal->setCurrentIndex(idx < 0 ? 0 : idx);
    m_cbBukuAsal->blockSignals(false);
}

void TabGraf::tampilkanRekomendasi()
{
    m_tblRekom->setRowCount(0);
    if (!m_graf || m_cbBukuAsal->currentIndex() < 0) return;

    const int id = m_cbBukuAsal->currentData().toInt();
    const int asal = m_graf->cariIndeksById(id);
    const auto hasil = m_graf->rekomendasi(id, 5);   // BFS, maksimal 5 hasil

    QSet<int> rekom;
    m_tblRekom->setRowCount(hasil.size());
    for (int r = 0; r < hasil.size(); r++) {
        const Buku &b = m_graf->buku(hasil[r].indeks);
        rekom.insert(hasil[r].indeks);
        const QStringList sel = {QString::number(b.id), b.judul, b.kategori,
                                 QString("%1 langkah").arg(hasil[r].jarak)};
        for (int c = 0; c < sel.size(); c++) {
            auto *item = new QTableWidgetItem(sel[c]);
            if (c != 1) item->setTextAlignment(Qt::AlignCenter);
            m_tblRekom->setItem(r, c, item);
        }
    }
    if (hasil.isEmpty()) {
        m_tblRekom->setRowCount(1);
        m_tblRekom->setItem(0, 1, new QTableWidgetItem("Tidak ada buku sejenis."));
    }

    m_lblGraf->setText(QString("Jumlah simpul: %1, jumlah edge: %2")
                           .arg(m_graf->jumlahSimpul()).arg(m_graf->jumlahEdge()));
    m_view->gambar(*m_graf, asal, rekom);
}