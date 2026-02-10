#pragma once
#include <QImage>
#include <QQuickPaintedItem>

class AlbumArtImage : public QQuickPaintedItem {
    Q_OBJECT
    Q_PROPERTY(QImage image READ image WRITE setImage NOTIFY imageChanged);

public:
    AlbumArtImage(QQuickItem* parent = nullptr);

    QImage image() const;
    void setImage(const QImage& image);

    void paint(QPainter* painter) override;
signals:
    void imageChanged();

private:
    QImage m_image;
};
