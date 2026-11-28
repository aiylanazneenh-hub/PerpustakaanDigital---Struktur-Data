#pragma once
#include <QGraphicsView>
#include <QSet>
#include "grafbuku.h"

class QGraphicsScene;

// Widget yang menggambar graf buku (simpul melingkar + garis edge berbobot)
class GrafView : public QGraphicsView {
    Q_OBJECT
public:
    explicit GrafView(QWidget *parent = nullptr);

    // asal = indeks buku asal (merah), rekom = indeks hasil rekomendasi (hijau)
    void gambar(const GrafBuku &graf, int asal, const QSet<int> &rekom);

protected:
    void resizeEvent(QResizeEvent *e) override;
    void showEvent(QShowEvent *e) override;

private:
    void sesuaikan();

    QGraphicsScene *m_scene;
};
