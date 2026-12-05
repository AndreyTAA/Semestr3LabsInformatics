#include "stickmanitem.h"

StickmanItem::StickmanItem(qreal scale, double percent)
    : scale_(scale), percent_(percent) {}

QRectF StickmanItem::boundingRect() const {
    return QRectF(0, 0, 20 * scale_, 40 * scale_);
}

void StickmanItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QRectF r = boundingRect();
    double clipHeight = r.height() * percent_;

    if (clipHeight < 0.5) return;  // 0% — ничего не рисуем

    // Обрезаем сверху: рисуем только нижнюю часть
    painter->setClipRect(QRectF(r.left(), r.bottom() - clipHeight, r.width(), clipHeight));

    painter->setPen(QPen(QColor(41, 128, 185), 2 * scale_));
    painter->setBrush(QBrush(QColor(52, 152, 219)));

    // Голова
    painter->drawEllipse(QPointF(10 * scale_, 6 * scale_), 6 * scale_, 6 * scale_);
    // Тело
    painter->drawLine(QPointF(10 * scale_, 12 * scale_), QPointF(10 * scale_, 25 * scale_));
    // Руки
    painter->drawLine(QPointF(10 * scale_, 15 * scale_), QPointF(2 * scale_, 22 * scale_));
    painter->drawLine(QPointF(10 * scale_, 15 * scale_), QPointF(18 * scale_, 22 * scale_));
    // Ноги
    painter->drawLine(QPointF(10 * scale_, 25 * scale_), QPointF(2 * scale_, 38 * scale_));
    painter->drawLine(QPointF(10 * scale_, 25 * scale_), QPointF(18 * scale_, 38 * scale_));

    painter->setClipping(false);
}
