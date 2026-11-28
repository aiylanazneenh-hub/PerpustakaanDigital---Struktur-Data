#include "tabtambah.h"
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QFormLayout>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QCompleter>
#include <QStringListModel>
#include <QStringList>
#include <QDate>

TabTambah::TabTambah(QWidget *parent) : QWidget(parent)
{
    m_lblId = new QLabel("1");

    m_edJudul = new QLineEdit;
    m_edJudul->setPlaceholderText("Contoh: Laskar Pelangi");
    m_edJudul->setMaxLength(100);

    m_edPengarang = new QLineEdit;
    m_edPengarang->setPlaceholderText("Contoh: Andrea Hirata");
    m_edPengarang->setMaxLength(60);
    m_modelPengarang = new QStringListModel(this);
    m_completer = new QCompleter(m_modelPengarang, this);
    m_completer->setCaseSensitivity(Qt::CaseInsensitive);
    m_edPengarang->setCompleter(m_completer);

    // Kategori: bisa memilih yang sudah ada atau mengetik kategori baru
    m_cbKategori = new QComboBox;
    m_cbKategori->setEditable(true);
    m_cbKategori->setInsertPolicy(QComboBox::NoInsert);
    m_cbKategori->lineEdit()->setPlaceholderText("Pilih atau ketik kategori baru");

    m_spTahun = new QSpinBox;
    m_spTahun->setRange(1000, QDate::currentDate().year());

    m_spRating = new QDoubleSpinBox;
    m_spRating->setRange(0.0, 5.0);
    m_spRating->setDecimals(1);
    m_spRating->setSingleStep(0.1);

    auto *form = new QFormLayout;
    form->addRow("ID (otomatis):", m_lblId);
    form->addRow("Judul:", m_edJudul);
    form->addRow("Pengarang:", m_edPengarang);
    form->addRow("Kategori:", m_cbKategori);
    form->addRow("Tahun terbit:", m_spTahun);
    form->addRow("Rating (0 - 5):", m_spRating);

    auto *grup = new QGroupBox("Data Buku Baru");
    grup->setLayout(form);

    m_btnSimpan = new QPushButton("Simpan Buku");
    auto *btnKosong = new QPushButton("Kosongkan Form");
    auto *barisTombol = new QHBoxLayout;
    barisTombol->addWidget(m_btnSimpan);
    barisTombol->addWidget(btnKosong);
    barisTombol->addStretch();

    m_lblTotal = new QLabel;
    m_lblStatus = new QLabel;

    auto *utama = new QVBoxLayout(this);
    utama->addWidget(grup);
    utama->addLayout(barisTombol);
    utama->addWidget(m_lblStatus);
    utama->addWidget(m_lblTotal);
    utama->addStretch();

    connect(m_btnSimpan, &QPushButton::clicked, this, &TabTambah::simpan);
    connect(btnKosong, &QPushButton::clicked, this, &TabTambah::kosongkanForm);

    kosongkanForm();
}

void TabTambah::perbarui(const QVector<Buku> &data)
{
    m_data = data;

    int idTerbesar = 0;
    QStringList daftarKategori, daftarPengarang;
    for (const Buku &b : data) {
        if (b.id > idTerbesar) idTerbesar = b.id;
        if (!daftarKategori.contains(b.kategori, Qt::CaseInsensitive))
            daftarKategori << b.kategori;
        if (!daftarPengarang.contains(b.pengarang, Qt::CaseInsensitive))
            daftarPengarang << b.pengarang;
    }
    daftarKategori.sort(Qt::CaseInsensitive);
    daftarPengarang.sort(Qt::CaseInsensitive);

    m_idBerikut = idTerbesar + 1;
    m_lblId->setText(QString::number(m_idBerikut));

    // isi ulang daftar kategori tanpa menghilangkan teks yang sedang diketik
    const QString teksKategori = m_cbKategori->currentText();
    m_cbKategori->clear();
    m_cbKategori->addItems(daftarKategori);
    m_cbKategori->setCurrentIndex(-1);
    m_cbKategori->setEditText(teksKategori);

    m_modelPengarang->setStringList(daftarPengarang);

    const bool penuh = data.size() >= MAX_BUKU;
    m_btnSimpan->setEnabled(!penuh);
    m_lblTotal->setText(penuh
                            ? QString("Kapasitas penuh (%1 buku).").arg(MAX_BUKU)
                            : QString("Total buku saat ini: %1 dari maksimal %2").arg(data.size()).arg(MAX_BUKU));
}

void TabTambah::simpan()
{
    if (m_data.size() >= MAX_BUKU) {
        QMessageBox::warning(this, "Kapasitas penuh",
                             "Koleksi sudah mencapai batas maksimal buku.");
        return;
    }

    Buku b;
    b.id        = m_idBerikut;
    b.judul     = m_edJudul->text().simplified();
    b.pengarang = m_edPengarang->text().simplified();
    b.kategori  = m_cbKategori->currentText().simplified();
    b.tahun     = m_spTahun->value();
    b.rating    = m_spRating->value();

    // ---- validasi ----
    if (b.judul.isEmpty()) {
        QMessageBox::warning(this, "Data belum lengkap", "Judul buku tidak boleh kosong.");
        m_edJudul->setFocus();
        return;
    }
    if (b.pengarang.isEmpty()) {
        QMessageBox::warning(this, "Data belum lengkap", "Pengarang tidak boleh kosong.");
        m_edPengarang->setFocus();
        return;
    }
    if (b.kategori.isEmpty()) {
        QMessageBox::warning(this, "Data belum lengkap", "Kategori tidak boleh kosong.");
        m_cbKategori->setFocus();
        return;
    }
    for (const Buku &x : m_data) {
        if (x.judul.compare(b.judul, Qt::CaseInsensitive) == 0 &&
            x.pengarang.compare(b.pengarang, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Buku sudah ada",
                                 "Buku dengan judul dan pengarang yang sama sudah ada di koleksi.");
            m_edJudul->setFocus();
            return;
        }
    }

    // ---- kirim ke MainWindow (graf dan semua tab diperbarui di sana) ----
    const int idBaru = b.id;
    const QString judulBaru = b.judul;
    emit bukuBaru(b);

    m_lblStatus->setText(QString("Buku \"%1\" berhasil ditambahkan dengan ID %2.")
                             .arg(judulBaru).arg(idBaru));
    kosongkanForm();
}

void TabTambah::kosongkanForm()
{
    m_edJudul->clear();
    m_edPengarang->clear();
    m_cbKategori->setCurrentIndex(-1);
    m_cbKategori->setEditText(QString());
    m_spTahun->setValue(QDate::currentDate().year());
    m_spRating->setValue(4.0);
    m_edJudul->setFocus();
}