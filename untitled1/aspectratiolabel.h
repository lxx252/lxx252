// aspectratiolabel.h
#ifndef ASPECTRATIOLABEL_H
#define ASPECTRATIOLABEL_H

#include <QLabel>

class AspectRatioLabel : public QLabel {
    Q_OBJECT
public:
    explicit AspectRatioLabel(QWidget *parent = nullptr);
    void setPixmap(const QPixmap &pixmap);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    QPixmap originalPixmap;
};

#endif // ASPECTRATIOLABEL_H

