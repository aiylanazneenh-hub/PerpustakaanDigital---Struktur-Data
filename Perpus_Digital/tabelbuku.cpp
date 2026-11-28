#include "tabelbuku.h"
#include <QTableWidget>
#include <QHeaderView>

QTableWidget *buatTabelBuku(QWidget *parent)
{
    auto *t = new QTableWidget(parent);
    t->setColumnCount(6);
    t->setHorizontalHeaderLabels({"ID", "Judul", "Pengarang", "Kategori", "Tahun", "Rating"});
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setAlternatingRowColors(true);
    t->verticalHeader()->setVisible(false);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    t->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    t->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    return t;
}

void isiTabelBuku(QTableWidget *t, const QVector<Buku> &data)
{
    t->setRowCount(data.size());
    for (int r = 0; r < data.size(); r++) {
        const Buku &b = data[r];
        const QStringList sel = {
            QString::number(b.id), b.judul, b.pengarang, b.kategori,
            QString::number(b.tahun), QString::number(b.rating, 'f', 1)
        };
        for (int c = 0; c < sel.size(); c++) {
            auto *item = new QTableWidgetItem(sel[c]);
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            if (c == 0 || c >= 4) item->setTextAlignment(Qt::AlignCenter);
            t->setItem(r, c, item);
        }
    }
}
