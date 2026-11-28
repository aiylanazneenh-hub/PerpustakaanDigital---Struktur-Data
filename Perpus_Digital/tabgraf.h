#pragma once
#include <QWidget>
#include "grafbuku.h"

class QComboBox;
class QTableWidget;
class QLabel;
class GrafView;

// Tab "Graf & Rekomendasi": gambar graf + tabel rekomendasi BFS
class TabGraf : public QWidget {
    Q_OBJECT
public:
    explicit TabGraf(QWidget *parent = nullptr);
    void perbarui(const GrafBuku &graf);

private slots:
    void tampilkanRekomendasi();

private:
    void isiComboBuku();

    const GrafBuku *m_graf = nullptr;   // dimiliki oleh MainWindow
    QComboBox *m_cbBukuAsal;
    QTableWidget *m_tblRekom;
    QLabel *m_lblGraf;
    GrafView *m_view;
};

