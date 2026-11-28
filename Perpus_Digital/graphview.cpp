#include "graphview.h"
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsSimpleTextItem>
#include <QtMath>

GrafView::GrafView(QWidget *parent) : QGraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    setScene(m_scene);
    setRenderHint(QPainter::Antialiasing);
}

void GrafView::gambar(const GrafBuku &graf, int asal, const QSet<int> &rekom)
{
    m_scene->clear();
    const int n = graf.jumlahSimpul();
    if (n == 0) return;

    // posisi simpul: melingkar
    const double R = 100.0 + n * 14.0;
    const double r = 20.0;
    QVector<QPointF> pos(n);
    for (int i = 0; i < n; i++) {
        double a = 2 * M_PI * i / n - M_PI / 2;
        pos[i] = QPointF(R * qCos(a), R * qSin(a));
    }

    // edge: makin besar bobot, makin tebal garisnya
    for (int i = 0; i < n; i++) {
        for (const Edge &e : graf.tetangga(i)) {
            if (e.tujuan < i) continue;   // gambar sekali saja
            QColor warna = e.bobot == 1 ? QColor(230, 145, 40) : QColor(60, 110, 200);
            QPen pen(warna, e.bobot == 3 ? 5 : (e.bobot == 2 ? 2.5 : 1.5));
            auto *garis = m_scene->addLine(QLineF(pos[i], pos[e.tujuan]), pen);
            garis->setZValue(0);
        }
    }

    // simpul
    for (int i = 0; i < n; i++) {
        QColor isi(235, 235, 235);
        if (i == asal) isi = QColor(230, 80, 80);
        else if (rekom.contains(i)) isi = QColor(90, 200, 110);

        auto *node = m_scene->addEllipse(pos[i].x() - r, pos[i].y() - r, 2 * r, 2 * r,
                                         QPen(Qt::black, 1.5), QBrush(isi));
        node->setZValue(1);
        node->setToolTip(QString("%1\n%2 (%3)")
                             .arg(graf.buku(i).judul, graf.buku(i).pengarang,
                                  graf.buku(i).kategori));

        auto *teks = m_scene->addSimpleText(QString::number(graf.buku(i).id));
        teks->setBrush(Qt::black);
        QRectF br = teks->boundingRect();
        teks->setPos(pos[i].x() - br.width() / 2, pos[i].y() - br.height() / 2);
        teks->setZValue(2);
    }
    m_scene->setSceneRect(m_scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    sesuaikan();
}

void GrafView::sesuaikan()
{
    fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
}

void GrafView::resizeEvent(QResizeEvent *e)
{
    QGraphicsView::resizeEvent(e);
    sesuaikan();
}

void GrafView::showEvent(QShowEvent *e)
{
    QGraphicsView::showEvent(e);
    sesuaikan();
}