#pragma once
#include <QMainWindow>
#include <QVector>
#include "buku.h"
#include "grafbuku.h"

class QTabWidget;
class TabDaftar;
class TabCari;
class TabGraf;
class TabTambah;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void bukuBaruDitambah(const Buku &b);

private:
    void isiDataAwal();
    void segarkan();   // bangun ulang graf lalu perbarui semua tab

    QVector<Buku> m_buku;
    GrafBuku m_graf;

    QTabWidget *m_tab;
    TabDaftar *m_tabDaftar;
    TabCari *m_tabCari;
    TabGraf *m_tabGraf;
    TabTambah *m_tabTambah;
};
