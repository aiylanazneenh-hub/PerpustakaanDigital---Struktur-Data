#pragma once
#include <QWidget>
#include <QVector>
#include "buku.h"

class QLineEdit;
class QComboBox;
class QSpinBox;
class QDoubleSpinBox;
class QPushButton;
class QLabel;
class QStringListModel;
class QCompleter;

// Tab "Tambah Buku": form input buku baru.
// Setelah data valid, tab ini hanya memancarkan sinyal bukuBaru();
// MainWindow yang menambah ke koleksi dan memperbarui semua tab.
class TabTambah : public QWidget {
    Q_OBJECT
public:
    explicit TabTambah(QWidget *parent = nullptr);

    // Dipanggil MainWindow::segarkan() setiap koleksi berubah
    void perbarui(const QVector<Buku> &data);

signals:
    void bukuBaru(const Buku &b);

private slots:
    void simpan();
    void kosongkanForm();

private:
    QVector<Buku> m_data;      // salinan koleksi (untuk cek duplikat)
    int m_idBerikut = 1;       // ID otomatis untuk buku berikutnya

    QLabel *m_lblId;
    QLineEdit *m_edJudul;
    QLineEdit *m_edPengarang;
    QComboBox *m_cbKategori;
    QSpinBox *m_spTahun;
    QDoubleSpinBox *m_spRating;
    QPushButton *m_btnSimpan;
    QLabel *m_lblTotal;
    QLabel *m_lblStatus;

    QStringListModel *m_modelPengarang;
    QCompleter *m_completer;
};