#pragma once
#include <QWidget>
#include <QVector>
#include "buku.h"

class QComboBox;
class QTableWidget;
class QLabel;

class TabDaftar : public QWidget {
    Q_OBJECT
public:
    explicit TabDaftar(QWidget *parent = nullptr);
    void perbarui(const QVector<Buku> &data);

private slots:
    void terapkanUrutan();

private:
    static void mergeSort(QVector<Buku> &a, QVector<Buku> &bantu, int kiri, int kanan,
                          bool (*lebihDulu)(const Buku &, const Buku &));

    QVector<Buku> m_data;
    QComboBox *m_cbUrut;
    QTableWidget *m_tabel;
    QLabel *m_lblTotal;
};
