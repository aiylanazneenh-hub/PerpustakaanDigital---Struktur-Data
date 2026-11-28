#pragma once
#include <QWidget>
#include <QVector>
#include "buku.h"

class QLineEdit;
class QComboBox;
class QTableWidget;
class QLabel;

// Tab "Cari Buku": pencarian judul / pengarang secara langsung
class TabCari : public QWidget {
    Q_OBJECT
public:
    explicit TabCari(QWidget *parent = nullptr);
    void perbarui(const QVector<Buku> &data);

private slots:
    void cari();

private:
    QVector<Buku> m_data;
    QLineEdit *m_edCari;
    QComboBox *m_cbCari;
    QTableWidget *m_tabel;
    QLabel *m_lblHasil;
};
