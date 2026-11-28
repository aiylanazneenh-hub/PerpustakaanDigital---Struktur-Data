#include "mainwindow.h"
#include "tabdaftar.h"
#include "tabcari.h"
#include "tabgraf.h"
#include "tabtambah.h"
#include <QTabWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Perpustakaan Digital");
    resize(1000, 650);

    isiDataAwal();

    m_tabDaftar = new TabDaftar;
    m_tabCari   = new TabCari;
    m_tabGraf   = new TabGraf;
    m_tabTambah = new TabTambah;

    m_tab = new QTabWidget(this);
    m_tab->addTab(m_tabDaftar, "Daftar && Urutkan");
    m_tab->addTab(m_tabCari,   "Cari Buku");
    m_tab->addTab(m_tabGraf,   "Graf && Rekomendasi");
    m_tab->addTab(m_tabTambah, "Tambah Buku");
    setCentralWidget(m_tab);

    connect(m_tabTambah, &TabTambah::bukuBaru, this, &MainWindow::bukuBaruDitambah);

    segarkan();
}

void MainWindow::isiDataAwal()
{
    m_buku = {
        {1,  "Laskar Pelangi",            "Andrea Hirata",     "Novel",     2005, 4.7},
        {2,  "Sang Pemimpi",              "Andrea Hirata",     "Novel",     2006, 4.6},
        {3,  "Bumi",                      "Tere Liye",         "Fantasi",   2014, 4.5},
        {4,  "Bulan",                     "Tere Liye",         "Fantasi",   2015, 4.4},
        {5,  "Pulang",                    "Tere Liye",         "Novel",     2015, 4.6},
        {6,  "Algoritma dan Pemrograman", "Rinaldi Munir",     "Teknologi", 2016, 4.3},
        {7,  "Struktur Data C++",         "Budi Raharjo",      "Teknologi", 2018, 4.1},
        {8,  "Dasar Basis Data",          "Budi Raharjo",      "Teknologi", 2019, 4.0},
        {9,  "Filosofi Teras",            "Henry Manampiring", "Self-Help", 2018, 4.5},
        {10, "Atomic Habits",             "James Clear",       "Self-Help", 2018, 4.8},
        {11, "Sejarah Nusantara",         "Slamet Muljana",    "Sejarah",   2008, 4.2},
        };
}

void MainWindow::bukuBaruDitambah(const Buku &b)
{
    m_buku.append(b);
    segarkan();
}

void MainWindow::segarkan()
{
    m_graf.bangun(m_buku);   // graf dibangun ulang dari awal (tanpa simpul duplikat)

    m_tabDaftar->perbarui(m_buku);
    m_tabCari->perbarui(m_buku);
    m_tabGraf->perbarui(m_graf);
    m_tabTambah->perbarui(m_buku);
}
