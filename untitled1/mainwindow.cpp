#include "radar.h"
#include <QtWidgets>
#include <QtCharts>
#include <QRandomGenerator>
#include <QThread>
#include<QLabel>

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

Radar::Radar(QWidget *parent)
    : QMainWindow(parent)
{
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        QMessageBox::critical(this, "驱动不可用", "QMYSQL 驱动不可用");
        return;
    }
    setupDatabase();
    setupUI();               // 设置界面
    setupModel();             // 初始化表格模型
    setWindowTitle("雷达干扰回波数据处理系统");
    setWindowIcon(QIcon(":/res/3dd4f1f3-6065-4fd4-95a7-1f223473e55a.png.png"));
    setMinimumSize(2000, 1200);
    statusBar()->showMessage("就绪");
}


void Radar::setupUI()
{
    // 主布局
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // 左侧控制面板
    QWidget *controlPanel = new QWidget;
    QVBoxLayout *controlLayout = new QVBoxLayout(controlPanel);
    controlLayout->setContentsMargins(10, 10, 10, 10);

    // 地区选择
    QGroupBox *regionGroup = new QGroupBox("地区查询");
    QVBoxLayout *regionLayout = new QVBoxLayout(regionGroup);
    regionComboBox = new QComboBox;
    regionLayout->addWidget(regionComboBox);

    // 日期范围
    QGroupBox *dateGroup = new QGroupBox("日期范围");
    QVBoxLayout *dateLayout = new QVBoxLayout(dateGroup);
    startDateEdit = new QDateTimeEdit(QDateTime::currentDateTime().addDays(-7));
    startDateEdit->setCalendarPopup(true);
    endDateEdit = new QDateTimeEdit(QDateTime::currentDateTime());
    endDateEdit->setCalendarPopup(true);
    dateLayout->addWidget(new QLabel("开始日期:"));
    dateLayout->addWidget(startDateEdit);
    dateLayout->addWidget(new QLabel("结束日期:"));
    dateLayout->addWidget(endDateEdit);

    // 操作按钮
    QGroupBox *actionGroup = new QGroupBox("操作");
    QVBoxLayout *actionLayout = new QVBoxLayout(actionGroup);
    searchButton = new QPushButton("查询数据");
    processButton = new QPushButton("解回波处理");
    analyzeButton = new QPushButton("干扰分析");
    exportButton = new QPushButton("导出数据");
    actionLayout->addWidget(searchButton);
    actionLayout->addWidget(processButton);
    actionLayout->addWidget(analyzeButton);
    actionLayout->addWidget(exportButton);

    // 进度条
    progressBar = new QProgressBar;
    progressBar->setVisible(false);

    // 添加到控制面板
    controlLayout->addWidget(regionGroup);
    controlLayout->addWidget(dateGroup);
    controlLayout->addWidget(actionGroup);
    controlLayout->addWidget(progressBar);
    controlLayout->addStretch();

    // 中间数据区域
    QWidget *dataPanel = new QWidget;
    QVBoxLayout *dataLayout = new QVBoxLayout(dataPanel);

    // 数据表格（使用自带滚动条）
    tableView = new QTableView;
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSelectionMode(QAbstractItemView::MultiSelection);
    tableView->setSortingEnabled(true);

    // 图表区域
    QGroupBox *chartGroup = new QGroupBox("分析图表");
    chartLayout = new QVBoxLayout(chartGroup);

    // 添加到数据面板
    dataLayout->addWidget(chartGroup, 2);
    dataLayout->addWidget(tableView, 1);


    // ================== 地图图片展示区 ==================
    QWidget *imagePanel = new QWidget;
    QVBoxLayout *imageLayout = new QVBoxLayout(imagePanel);

    QLabel *imageTitle = new QLabel("雷达干扰覆盖区域");
    imageTitle->setAlignment(Qt::AlignCenter);
    imageTitle->setStyleSheet("font-weight: bold; font-size: 5px; margin-bottom: 5px;");
    imageLayout->addWidget(imageTitle);

    // 创建滚动区域 - 改为垂直滚动
    QScrollArea *scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    // 创建图片容器（网格布局）
    QWidget *imageContainer = new QWidget;
    QGridLayout *containerLayout = new QGridLayout(imageContainer);
    containerLayout->setAlignment(Qt::AlignTop);
    containerLayout->setSpacing(20);
    containerLayout->setColumnStretch(0, 1);
    containerLayout->setColumnStretch(1, 1);

    // 添加地区图片
    QStringList regionImages = {
        ":/res/keshenmier.png", ":/res/japan.jpg", ":/res/japan.jpg",
        ":/res/keshenmier.png", ":/res/keshenmier.png", ":/res/japan.jpg"
        ":/res/keshenmier.png", ":/res/japan.jpg", ":/res/japan.jpg",
        ":/res/keshenmier.png", ":/res/keshenmier.png", ":/res/japan.jpg"
    };

    int row = 0, col = 0;
    foreach (const QString &imagePath, regionImages) {  // 修正变量名：region.images -> regionImages
        // 创建可点击的图片标签（自定义类）
        ClickableLabel *imageLabel = new ClickableLabel;
        QPixmap pixmap(imagePath);
        if (!pixmap.isNull()) {
            // 存储原始图片用于放大
            imageLabel->setPixmap(pixmap.scaled(350, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            imageLabel->setProperty("originalPixmap", QVariant::fromValue(pixmap));
        }
        imageLabel->setAlignment(Qt::AlignCenter);
        imageLabel->setStyleSheet(  // 修正方法名：setStylesheet -> setStyleSheet
            "QLabel {"
            "   margin: 10px;"
            "   border: 1px solid #ccc;"
            "   border-radius: 5px;"
            "   background-color: white;"
            "}"
            "QLabel:hover {"
            "   border: 2px solid #1E90FF;"  // 修正颜色值：L->1
            "   background-color: #F0F8FF;"
            "}"  // 移除了多余的 }
            );
        imageLabel->setCursor(Qt::PointingHandCursor);

        // 连接点击事件
        connect(imageLabel, &ClickableLabel::clicked, [this, imageLabel]() {
            showEnlargedImage(imageLabel);
        });

        // 获取地区名称
        QString regionName = QFileInfo(imagePath).baseName();
        QLabel *nameLabel = new QLabel(regionName);
        nameLabel->setAlignment(Qt::AlignCenter);
        nameLabel->setStyleSheet("font-weight: bold; margin-bottom: 5px;");

        QVBoxLayout *itemLayout = new QVBoxLayout;
        itemLayout->setSpacing(5);
        itemLayout->addWidget(nameLabel);
        itemLayout->addWidget(imageLabel);

        QWidget *imageItem = new QWidget;
        imageItem->setLayout(itemLayout);

        // 添加到网格布局
        containerLayout->addWidget(imageItem, row, col);

        // 更新行列位置
        col++;
        if (col > 1) {
            col = 0;
            row++;
        }
    }

    scrollArea->setWidget(imageContainer);
    imageLayout->addWidget(scrollArea);
    // 分割布局
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(controlPanel);
    splitter->addWidget(dataPanel);
    splitter->addWidget(imagePanel);
    splitter->setSizes({200, 600, 400});

    mainLayout->addWidget(splitter);
    setCentralWidget(centralWidget);
}

void Radar::updateImageScrollRange()
{
}

// 重写resize事件处理函数
void Radar::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    // 更新图片滚动范围
    updateImageScrollRange();
}

//加载数据库
void Radar::loadDataFromDatabase()
{
    QSqlDatabase db = QSqlDatabase::database(); // 获取当前数据库连接

    if (!db.isOpen()) {
        QMessageBox::critical(this, "数据库未连接", "数据库连接未成功打开！");
        return;
    }

    QSqlQuery query;

    // 执行 SQL 查询，获取 'file_info' 表中的所有数据
    bool success = query.exec("SELECT * FROM file_info");

    if (!success) {
        QMessageBox::critical(this, "数据加载失败", "无法加载数据: " + query.lastError().text());
        return;
    }

    // 清空表格模型
    model->removeRows(0, model->rowCount());

    // 检查是否有数据
    if (!query.next()) {
        QMessageBox::information(this, "数据加载", "没有找到符合条件的数据");
        return;
    }

    // 遍历查询结果并填充表格
    do {
        QList<QStandardItem*> rowItems;

        // 获取每一行的数据并添加到表格中
        rowItems << new QStandardItem(query.value("开始时间").toString());
        rowItems << new QStandardItem(query.value("结束时间").toString());
        rowItems << new QStandardItem(query.value("文件名").toString());
        rowItems << new QStandardItem(query.value("文件路径").toString());
        rowItems << new QStandardItem(query.value("文件格式").toString());

        // 将数据添加到表格模型中
        model->appendRow(rowItems);
    } while (query.next());

    statusBar()->showMessage("数据加载完成");
}

void Radar::setupModel()
{
    model = new QStandardItemModel(0, 5, this);  // 5列：开始时间、结束时间、文件名、文件路径、文件格式
    model->setHorizontalHeaderLabels({"开始时间", "结束时间", "文件名", "文件路径", "文件格式"});

    tableView->setModel(model);  // 设置表格的模型
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tableView->setColumnWidth(0, 180);
    tableView->setColumnWidth(1, 180);
    tableView->setColumnWidth(2, 200);
    tableView->setColumnWidth(3, 300);
    tableView->setColumnWidth(4, 100);

    // 加载数据库中的数据
    loadDataFromDatabase();  // 加载数据库数据
}

void Radar::showEnlargedImage(ClickableLabel *imageLabel)
{
    // 获取原始图片
    QPixmap originalPixmap = imageLabel->property("originalPixmap").value<QPixmap>();
    if (originalPixmap.isNull()) return;

    // 创建对话框
    QDialog *imageDialog = new QDialog(this);
    imageDialog->setWindowTitle("雷达覆盖图详情");
    imageDialog->setWindowFlags(Qt::Window | Qt::WindowCloseButtonHint);
    imageDialog->setMinimumSize(800, 600);

    QVBoxLayout *dialogLayout = new QVBoxLayout(imageDialog);

    // 创建可缩放图片标签
    QLabel *enlargedLabel = new QLabel;
    enlargedLabel->setPixmap(originalPixmap.scaled(
        800, 600, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    enlargedLabel->setAlignment(Qt::AlignCenter);

    // 添加关闭按钮
    QPushButton *closeButton = new QPushButton("关闭");
    closeButton->setFixedWidth(100);

    dialogLayout->addWidget(enlargedLabel, 1);
    dialogLayout->addWidget(closeButton, 0, Qt::AlignCenter);

    // 连接关闭按钮
    connect(closeButton, &QPushButton::clicked, imageDialog, &QDialog::accept);

    imageDialog->exec();
    delete imageDialog;
}

void Radar::setupDatabase()
{
    创建 MySQL 数据库连接
        QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", "conn_localhost"); // 使用自定义连接名

    // 配置连接参数
    db.setHostName("127.0.0.1");
    db.setPort(3307);
    db.setDatabaseName("sys");
    db.setUserName("root");
    db.setPassword("123456");

    // 打开数据库连接
    if (!db.open()) {
        QMessageBox::critical(this, "数据库连接失败", "无法连接到数据库: " + db.lastError().text());
        return;
    }

    // 检查是否连接成功
    if (db.isOpen()) {
        statusBar()->showMessage("数据库连接成功");
    } else {
        QMessageBox::critical(this, "数据库连接失败", "无法打开数据库连接");
        return;
    }

    // 测试查询
    QSqlQuery query("SELECT 1", db);
    if (!query.exec()) {
        QMessageBox::critical(this, "数据库查询失败", "无法执行查询: " + query.lastError().text());
        return;
    }


}
