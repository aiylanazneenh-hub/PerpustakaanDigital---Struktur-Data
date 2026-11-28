#pragma once
#include <QVector>
#include "buku.h"

class QTableWidget;
class QWidget;

// Membuat tabel 6 kolom (ID, Judul, Pengarang, Kategori, Tahun, Rating)
QTableWidget *buatTabelBuku(QWidget *parent);

// Mengisi tabel dengan daftar buku
void isiTabelBuku(QTableWidget *t, const QVector<Buku> &data);
