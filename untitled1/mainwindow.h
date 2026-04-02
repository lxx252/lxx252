#ifndef RADAR_H
#define RADAR_H

#include <QMainWindow>
#include <QVector>
#include <QDateTime>
#include <QStandardItemModel>
#include <QChartView>
#include<QLabel>
#include<QSqlDatabase>

//数据库连接

// 雷达干扰数据结构
struct RadarInterferenceData {
    QString region;
    QDateTime dateTime;
    QString type;
    int intensity;
    bool processed;
    QString analysis;
};

QT_BEGIN_NAMESPACE
class QComboBox;
class QDateTimeEdit;
class QPushButton;
class QTableView;
class QProgressBar;
class QVBoxLayout;
QT_END_NAMESPACE
class ClickableLabel : public QLabel
{
    Q_OBJECT
public:
    using QLabel::QLabel;
signals:
    void clicked();
protected:
    void mousePressEvent(QMouseEvent* event) override {
        QLabel::mousePressEvent(event);
        emit clicked();
    }
};
class Radar : public QMainWindow
{
    Q_OBJECT

public:
    Radar(QWidget *parent = nullptr);

private slots:


private:
    void setupUI();


    void updateTable(const QVector<RadarInterferenceData> &data);

    void updateImageScrollRange();
    void resizeEvent(QResizeEvent *event);

    void showEnlargedImage(ClickableLabel *imageLabel);
    void setupDatabase();//创建数据库连接
    void loadDataFromDatabase();  //加载数据库文件
    void setupModel();//表格列头
    QColor getColorForRegion(const QString &region);
    QColor getColorForType(const QString &type);

    // UI组件

    QSqlDatabase db;
    QComboBox *regionComboBox;
    QDateTimeEdit *startDateEdit;
    QDateTimeEdit *endDateEdit;
    QPushButton *searchButton;
    QPushButton *processButton;
    QPushButton *analyzeButton;
    QPushButton *exportButton;
    QTableView *tableView;
    QStandardItemModel *model;
    QChartView *chartView;
    QVBoxLayout *chartLayout;
    QProgressBar *progressBar;
    QWidget *imageContainer;
    QScrollArea *scrollArea;
    QStringList regionImages;
    QScrollBar *imageVerticalScroll;



    // 数据
    QVector<RadarInterferenceData> radarData;
    QStringList regions;
};
//图片缩放

#endif // RADAR_H
