#ifndef STICKMANITEM_H
#define STICKMANITEM_H

#include <QGraphicsItem>
#include <QPainter>

class StickmanItem : public QGraphicsItem
{
public:
    StickmanItem(qreal scale = 1.0, double percent = 1.0);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    qreal scale_;
    double percent_;
};

#endif
