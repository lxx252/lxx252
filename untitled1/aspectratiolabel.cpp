// aspectratiolabel.cpp
#include "aspectratiolabel.h"
#include <QResizeEvent>


AspectRatioLabel::AspectRatioLabel(QWidget *parent) : QLabel(parent) {
    setAlignment(Qt::AlignCenter);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void AspectRatioLabel::setPixmap(const QPixmap &pixmap) {
    originalPixmap = pixmap;
    QLabel::setPixmap(originalPixmap.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void AspectRatioLabel::resizeEvent(QResizeEvent *event) {
    QLabel::resizeEvent(event);
    if (!originalPixmap.isNull()) {
        QLabel::setPixmap(originalPixmap.scaled(event->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}


