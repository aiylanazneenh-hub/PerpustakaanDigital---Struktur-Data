#include "tabcari.h"
#include "tabelbuku.h"
#include <QLineEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

TabCari::TabCari(QWidget *parent) : QWidget(parent)
{
    auto *lay = new QVBoxLayout(this);

    auto *atas = new QHBoxLayout;
    m_cbCari = new QComboBox;
    m_cbCari->addItems({"Judul", "Pengarang"});
    m_edCari = new QLineEdit;
    m_edCari->setPlaceholderText("Ketik kata kunci...");
    m_edCari->setClearButtonEnabled(true);
    atas->addWidget(new QLabel("Cari berdasarkan:"));
    atas->addWidget(m_cbCari);
    atas->addWidget(m_edCari, 1);
    lay->addLayout(atas);

    m_tabel = buatTabelBuku(this);
    lay->addWidget(m_tabel, 1);

    m_lblHasil = new QLabel;
    lay->addWidget(m_lblHasil);

    // pencarian dijalankan setiap teks / pilihan berubah
    connect(m_edCari, &QLineEdit::textChanged, this, &TabCari::cari);
    connect(m_cbCari, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &TabCari::cari);
}

void TabCari::perbarui(const QVector<Buku> &data)
{
    m_data = data;
    cari();
}

void TabCari::cari()
{
    const QString kata = m_edCari->text().trimmed();
    const bool byJudul = (m_cbCari->currentIndex() == 0);

    QVector<Buku> hasil;
    for (const Buku &b : m_data) {
        const QString &target = byJudul ? b.judul : b.pengarang;
        if (kata.isEmpty() || target.contains(kata, Qt::CaseInsensitive))
            hasil.append(b);
    }
    isiTabelBuku(m_tabel, hasil);
    m_lblHasil->setText(hasil.isEmpty() ? "Buku tidak ditemukan."
                                        : QString("%1 buku ditemukan.").arg(hasil.size()));
}
