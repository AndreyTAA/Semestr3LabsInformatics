#pragma execution_character_set("utf-8")
#include <QFile>
#include <cmath>
#include <algorithm>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include "TestsCSV/TestsHashTable.h"
#include <QScrollArea>
#include <QtCharts/QLogValueAxis>
#include <QApplication>
#include "mainwindow.h"
#include "TestsCSV/CSVHandler.h"
#include "Core/Histogram.h"
#include "DataStructures/AVLTree.h"
#include <QHeaderView>
#include <random>
#include <QDateTime>
#include <QThread>
#include <QtCharts/QChart>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include "TestsCSV/TestRunner.h"
class QtStreamBuf : public std::streambuf {
public:
    QtStreamBuf(QTextEdit* textEdit) : textEdit_(textEdit) {}
protected:
    virtual int overflow(int c) override {
        if (c != EOF) {
            textEdit_->moveCursor(QTextCursor::End);
            textEdit_->insertPlainText(QString(QChar(c)));
            textEdit_->moveCursor(QTextCursor::End);
        }
        return c;
    }
private:
    QTextEdit* textEdit_;
};
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    setWindowTitle("Лабораторная работа №2 (Гистограмма)");
    resize(1000, 750);

    tabWidget = new QTabWidget(this);
    setCentralWidget(tabWidget);

    // ==================== Вкладка 1: Данные ====================
    QWidget* tab1 = new QWidget();
    QVBoxLayout* layout1 = new QVBoxLayout(tab1);

    QHBoxLayout* controls1 = new QHBoxLayout();
    spinGenerateCount = new QSpinBox();
    spinGenerateCount->setRange(1, 100000);
    spinGenerateCount->setValue(1000);

    btnGenerate = new QPushButton("Сгенерировать");
    btnAddPerson = new QPushButton("Добавить человека");
    btnDeletePerson = new QPushButton("Удалить по ФИО");
    btnSaveCSV = new QPushButton("Сохранить в CSV");
    btnLoadCSV = new QPushButton("Загрузить из CSV");
    btnClearPersons = new QPushButton("Очистить список людей");


    controls1->addWidget(new QLabel("Кол-во для генерации:"));
    controls1->addWidget(spinGenerateCount);
    controls1->addWidget(btnGenerate);
    controls1->addWidget(btnAddPerson);
    controls1->addWidget(btnDeletePerson);
    controls1->addWidget(btnSaveCSV);
    controls1->addWidget(btnLoadCSV);
    controls1->addStretch();
    controls1->addWidget(btnClearPersons);

    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Поиск по фамилии...");

    tablePersons = new QTableWidget();
    tablePersons->setColumnCount(5);
    tablePersons->setHorizontalHeaderLabels({"Фамилия", "Имя", "Отчество", "Возраст", "Зарплата"});
    tablePersons->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablePersons->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout1->addLayout(controls1);
    layout1->addWidget(searchEdit);
    layout1->addWidget(tablePersons);
    tabWidget->addTab(tab1, "Данные");

    // ==================== Вкладка 2: Гистограмма ====================
    QWidget* tab2 = new QWidget();
    QVBoxLayout* layout2 = new QVBoxLayout(tab2);

    QHBoxLayout* controls2 = new QHBoxLayout();
    comboMetric = new QComboBox();
    comboMetric->addItems({"Возраст", "Зарплата"});

    spinStep = new QSpinBox();
    spinStep->setRange(1, 100000);
    spinStep->setValue(10);

    btnBuildHist = new QPushButton("Построить гистограмму");
    btnToggleView = new QPushButton("Вид: График");
    rangesEdit = new QLineEdit();
    rangesEdit->setPlaceholderText("Левые Границы через запятую, например: 18, 26, 36, 46, 60");
    rangesEdit->setText("18, 26, 36, 46, 60");

    // ... в controls2 после comboMetric:
    controls2->addWidget(new QLabel("Диапазоны:"));
    controls2->addWidget(rangesEdit);

    controls2->addWidget(new QLabel("Группировать по:"));
    controls2->addWidget(comboMetric);
    controls2->addWidget(new QLabel("Шаг:"));
    controls2->addWidget(spinStep);
    controls2->addWidget(btnBuildHist);
    controls2->addWidget(btnToggleView);

    controls2->addStretch();


    tableHistogram = new QTableWidget();
    tableHistogram->setColumnCount(6);
    tableHistogram->setHorizontalHeaderLabels({"Диапазон", "Кол-во", "Среднее", "Мин", "Макс", "Отклонение"});
    tableHistogram->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    chartViewHist = new QChartView();
    chartViewHist->setMinimumHeight(350);
    chartViewHist->setRenderHint(QPainter::Antialiasing);

    stickmanView = new QGraphicsView();
    stickmanView->setMinimumHeight(350);
    stickmanView->setVisible(false); // По умолчанию скрыт

    layout2->addLayout(controls2);
    layout2->addWidget(tableHistogram);
    layout2->addWidget(chartViewHist);
    layout2->addWidget(stickmanView);
    tabWidget->addTab(tab2, "Гистограмма");


    // ==================== Вкладка 3: Сравнение и Файловый бенчмарк ====================

    QWidget* tab3Content = new QWidget();
    QVBoxLayout* layout3 = new QVBoxLayout(tab3Content);

    // Строка 1: старые кнопки
    QHBoxLayout* row1 = new QHBoxLayout();
    btnRunAsymptotic = new QPushButton("Анализ асимптотики (O(log N) vs O(1))");
    row1->addWidget(btnRunAsymptotic);
    btnRunBenchmark = new QPushButton("Быстрый тест (в памяти)");
    btnRunTests = new QPushButton("Запустить Unit-тесты");
    row1->addWidget(btnRunBenchmark);
    row1->addWidget(btnRunTests);
    row1->addStretch();
    layout3->addLayout(row1);

    // Строка 2: выбор файла
    QHBoxLayout* row2 = new QHBoxLayout();
    benchFilePath = new QLineEdit();
    benchFilePath->setPlaceholderText("Путь к CSV-файлу (например, D:/data.csv)...");
    btnBrowseBenchFile = new QPushButton("Обзор...");
    row2->addWidget(new QLabel("Файл:"));
    row2->addWidget(benchFilePath);
    row2->addWidget(btnBrowseBenchFile);
    layout3->addLayout(row2);

    // Строка 3: запуск + прогресс
    QHBoxLayout* row3 = new QHBoxLayout();
    btnRunFileBenchmark = new QPushButton("Запустить файловый бенчмарк");
    benchProgress = new QProgressBar();
    benchProgress->setRange(0, 100);
    benchProgress->setValue(0);
    benchStatus = new QLabel("Готов к запуску");
    row3->addWidget(btnRunFileBenchmark);
    row3->addWidget(benchProgress);
    row3->addWidget(benchStatus);
    layout3->addLayout(row3);

    // График
    chartViewBench = new QChartView();
    chartViewBench->setMinimumHeight(280);
    chartViewBench->setRenderHint(QPainter::Antialiasing);
    layout3->addWidget(chartViewBench);

    // Логи в два столбца
    QHBoxLayout* logsRow = new QHBoxLayout();
    QVBoxLayout* testLogBox = new QVBoxLayout();
    testLogBox->addWidget(new QLabel("Результаты тестов:"));
    testlog = new QTextEdit();
    testlog->setReadOnly(true);
    testLogBox->addWidget(testlog);

    QVBoxLayout* benchLogBox = new QVBoxLayout();
    benchLogBox->addWidget(new QLabel("Результаты бенчмарка:"));
    benchLog = new QTextEdit();
    benchLog->setReadOnly(true);
    benchLogBox->addWidget(benchLog);

    logsRow->addLayout(testLogBox);
    logsRow->addLayout(benchLogBox);
    layout3->addLayout(logsRow);
    // === Секция анализа асимптотики ===
    QVBoxLayout* asymBox = new QVBoxLayout();
    asymBox->addWidget(new QLabel("Анализ асимптотики — среднее время на операцию vs N:"));
    asymptoticChart = new QChartView();
    asymptoticChart->setMinimumHeight(280);
    asymptoticChart->setRenderHint(QPainter::Antialiasing);
    asymBox->addWidget(asymptoticChart);

    asymptoticTable = new QTableWidget();
    asymptoticTable->setColumnCount(5);
    asymptoticTable->setHorizontalHeaderLabels({"N", "AVL (мкс/оп)", "Hash (мкс/оп)", "AVL/Hash", "Теор. рост AVL"});
    asymptoticTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    asymptoticTable->setMaximumHeight(200);
    asymBox->addWidget(asymptoticTable);

    layout3->addLayout(asymBox);

    QScrollArea* tab3Scroll = new QScrollArea();
    tab3Scroll->setWidgetResizable(true);
    tab3Scroll->setWidget(tab3Content);
    tabWidget->addTab(tab3Scroll, "Сравнение");

    // Подключение сигналов
    connect(btnGenerate, &QPushButton::clicked, this, &MainWindow::on_btnGenerate_clicked);
    connect(btnAddPerson, &QPushButton::clicked, this, &MainWindow::on_btnAddPerson_clicked);
    connect(btnDeletePerson, &QPushButton::clicked, this, &MainWindow::on_btnDeletePerson_clicked);
    connect(btnSaveCSV, &QPushButton::clicked, this, &MainWindow::on_btnSaveCSV_clicked);
    connect(btnLoadCSV, &QPushButton::clicked, this, &MainWindow::on_btnLoadCSV_clicked);
    connect(btnClearPersons, &QPushButton::clicked, this, &MainWindow::on_btnClearPersons_clicked);
    connect(btnBuildHist, &QPushButton::clicked, this, &MainWindow::on_btnBuildHist_clicked);
    connect(btnToggleView, &QPushButton::clicked, this, &MainWindow::on_btnToggleView_clicked);
    connect(btnRunBenchmark, &QPushButton::clicked, this, &MainWindow::on_btnRunBenchmark_clicked);
    connect(btnRunTests, &QPushButton::clicked, this, &MainWindow::on_btnRunTests_clicked);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::on_searchEdit_textChanged);
    connect(btnBrowseBenchFile, &QPushButton::clicked, this, &MainWindow::on_btnBrowseBenchFile_clicked);
    connect(btnRunFileBenchmark, &QPushButton::clicked, this, &MainWindow::on_btnRunFileBenchmark_clicked);
    connect(btnRunAsymptotic, &QPushButton::clicked, this, &MainWindow::on_btnRunAsymptotic_clicked);
    connect(comboMetric, &QComboBox::currentIndexChanged, this, [this](int idx) {
        if (idx == 0) rangesEdit->setText("18, 26, 36, 46, 60");
        else          rangesEdit->setText("30000, 50000, 80000, 120000");
    });
    qRegisterMetaType<AsymptoticResult>("AsymptoticResult");
}
void MainWindow::on_btnRunFileBenchmark_clicked() {
    QString path = benchFilePath->text().trimmed();
    if (path.isEmpty()) {
        ErrorDialog err("Сначала выберите CSV-файл!", this); err.exec(); return;
    }
    if (!QFile::exists(path)) {
        ErrorDialog err("Файл не найден:\n" + path, this); err.exec(); return;
    }

    btnRunFileBenchmark->setEnabled(false);
    btnBrowseBenchFile->setEnabled(false);
    benchProgress->setValue(0);
    benchStatus->setText("Инициализация...");
    benchLog->clear();
    chartViewBench->setChart(new QChart());

    QThread* thread = new QThread;
    FileBenchmarkWorker* worker = new FileBenchmarkWorker(path);
    worker->moveToThread(thread);

    connect(thread, &QThread::started, worker, &FileBenchmarkWorker::doWork);
    connect(worker, &FileBenchmarkWorker::progressUpdate, this, [this](int pct, long long rows) {
        benchProgress->setValue(pct);
        benchStatus->setText(QString("Строк: %1 (%2%)").arg(rows).arg(pct));
    });
    connect(worker, &FileBenchmarkWorker::finished, this, &MainWindow::onFileBenchmarkFinished);
    connect(worker, &FileBenchmarkWorker::error, this, &MainWindow::onFileBenchmarkError);
    connect(worker, &FileBenchmarkWorker::finished, thread, &QThread::quit);
    connect(worker, &FileBenchmarkWorker::error, thread, &QThread::quit);
    connect(thread, &QThread::finished, worker, &QObject::deleteLater);
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);

    thread->start();
}
void MainWindow::onFileBenchmarkFinished(double avlTime, double hashTime, long long rows, long long sizeBytes) {
    benchProgress->setValue(100);
    benchStatus->setText("Готово!");
    btnRunFileBenchmark->setEnabled(true);
    btnBrowseBenchFile->setEnabled(true);

    double sizeMB = sizeBytes / (1024.0 * 1024.0);
    double avlPerRow = (rows > 0) ? (avlTime / rows * 1000.0) : 0;
    double hashPerRow = (rows > 0) ? (hashTime / rows * 1000.0) : 0;
    double speedup = (hashTime > 0) ? (avlTime / hashTime) : 0;

    QString log;
    log += QString("Размер файла: %1 МБ\n").arg(sizeMB, 0, 'f', 2);
    log += QString("Строк обработано: %1\n").arg(rows);
    log += QString("AVLTree:  %1 мс  (%2 мкс/строка)\n").arg(avlTime, 0, 'f', 1).arg(avlPerRow, 0, 'f', 3);
    log += QString("HashTable: %1 мс  (%2 мкс/строка)\n").arg(hashTime, 0, 'f', 1).arg(hashPerRow, 0, 'f', 3);
    if (speedup >= 1.0) log += QString("HashTable быстрее в %1 раз\n").arg(speedup, 0, 'f', 2);
    else                log += QString("AVLTree быстрее в %1 раз\n").arg(1.0 / speedup, 0, 'f', 2);
    benchLog->append(log);

    // Столбчатая диаграмма
    QBarSet* avlSet = new QBarSet("AVLTree");
    *avlSet << avlTime << 0;
    avlSet->setColor(QColor(200, 60, 60));

    QBarSet* hashSet = new QBarSet("HashTable");
    *hashSet << 0 << hashTime;
    hashSet->setColor(QColor(60, 160, 60));

    QBarSeries* series = new QBarSeries();
    series->append(avlSet);
    series->append(hashSet);

    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Вставка из файла: AVL vs HashTable");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis* axisX = new QBarCategoryAxis();
    axisX->append({"AVLTree", "HashTable"});
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis* axisY = new QValueAxis();
    axisY->setTitleText("Время (мс)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chartViewBench->setChart(chart);
}

void MainWindow::onFileBenchmarkError(QString message) {
    btnRunFileBenchmark->setEnabled(true);
    btnBrowseBenchFile->setEnabled(true);
    benchProgress->setValue(0);
    benchStatus->setText("Ошибка!");
    ErrorDialog err(message, this);
    err.exec();
}

void MainWindow::on_btnBrowseBenchFile_clicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Выберите CSV-файл", "",
                                                    "CSV files (*.csv);;All files (*.*)");
    if (!fileName.isEmpty()) benchFilePath->setText(fileName);
}

void MainWindow::updateTablePersons() {
    tablePersons->setRowCount(persons_.GetLength());
    for (int i = 0; i < persons_.GetLength(); ++i) {
        Person p = persons_.Get(i);

        QTableWidgetItem* itemLN = new QTableWidgetItem(QString::fromStdString(p.getLastName()));
        // Прячем настоящий индекс в невидимое свойство!
        itemLN->setData(Qt::UserRole, i);

        tablePersons->setItem(i, 0, itemLN);
        tablePersons->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(p.getFirstName())));
        tablePersons->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(p.getMiddleName())));
        tablePersons->setItem(i, 3, new QTableWidgetItem(QString::number(p.getAge())));
        tablePersons->setItem(i, 4, new QTableWidgetItem(QString::number(p.getSalary())));
    }
}

void MainWindow::on_btnDeletePerson_clicked() {
    int selectedRow = tablePersons->currentRow();

    // Если ничего не выделено (или выделена скрытая строка)
    if (selectedRow < 0 || tablePersons->isRowHidden(selectedRow)) {
        ErrorDialog err("Сначала найдите и выберите человека в таблице!", this);
        err.exec();
        return;
    }

    // Достаем настоящий индекс из нашей "заначки"
    int originalIndex = tablePersons->item(selectedRow, 0)->data(Qt::UserRole).toInt();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение",
                                  "Вы уверены, что хотите удалить этого человека?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Удаляем по настоящему индексу
        persons_.RemoveAt(originalIndex);

        // Очищаем поиск, чтобы таблица отобразилась целиком заново
        searchEdit->clear();
        updateTablePersons();

        QMessageBox::information(this, "Успех", "Человек удален.");
    }
}
void MainWindow::on_btnClearPersons_clicked() {
    if (persons_.GetLength() == 0) return;
    persons_ = ArraySequence<Person>(); // Очищаем
    updateTablePersons();
    tableHistogram->setRowCount(0); // Чистим и гистограмму на всякий случай
    stickmanView->setScene(new QGraphicsScene()); // Чистим человечков
    QMessageBox::information(this, "Готово", "Список людей очищен.");
}

void MainWindow::on_btnToggleView_clicked() {
    bool isChartVisible = chartViewHist->isVisible();
    chartViewHist->setVisible(!isChartVisible);
    stickmanView->setVisible(isChartVisible);
    btnToggleView->setText(isChartVisible ? "Вид: Человечки" : "Вид: График");
}

void MainWindow::on_btnGenerate_clicked() {
    int count = spinGenerateCount->value();
    std::mt19937 gen(QDateTime::currentMSecsSinceEpoch());
    std::uniform_int_distribution<int> ageDist(18, 65);
    std::uniform_real_distribution<double> salaryDist(30000, 150000);

    QStringList lastNames = {"Ivanov", "Petrov", "Sidorov", "Smirnov", "Kuznetsov", "Popov", "Vasiliev", "Sokolov", "Mikhailov"};
    QStringList firstNames = {"Ivan", "Petr", "Alex", "Dmitry", "Sergey", "Andrey", "Maxim", "Egor"};
    QStringList middleNames = {"Ivanovich", "Petrovich", "Alexeevich", "Dmitrievich", "Sergeevich", "Andreevich"};

    for (int i = 0; i < count; ++i) {
        std::string ln = lastNames[gen() % lastNames.size()].toStdString();
        std::string fn = firstNames[gen() % firstNames.size()].toStdString();
        std::string mn = middleNames[gen() % middleNames.size()].toStdString();
        persons_.Append(Person(ln, fn, mn, ageDist(gen), salaryDist(gen)));
    }
    updateTablePersons();
    QMessageBox::information(this, "Готово", QString("Сгенерировано %1 человек").arg(count));
}

void MainWindow::on_btnBuildHist_clicked() {
    if (persons_.GetLength() == 0) {
        ErrorDialog err("Сначала сгенерируйте или добавьте людей!", this); err.exec(); return;
    }

    // 1. Парсим диапазоны
    // 1. Парсим границы (числа через запятую)
    std::string rangesStr = rangesEdit->text().toStdString();
    ArraySequence<double> boundaries;
    std::istringstream ss(rangesStr);
    std::string token;
    while (std::getline(ss, token, ',')) {
        // обрезаем пробелы по краям
        size_t b = token.find_first_not_of(" \t");
        size_t e = token.find_last_not_of(" \t");
        if (b == std::string::npos) continue;
        token = token.substr(b, e - b + 1);
        try {
            boundaries.Append(std::stod(token));
        } catch (...) { /* пропускаем мусор */ }
    }

    if (boundaries.GetLength() == 0) {
        ErrorDialog err("Не удалось распарсить границы. Пример: 18, 40, 65", this);
        err.exec(); return;
    }

    // 2. Создаём Histogram
    bool isAge = (comboMetric->currentIndex() == 0);
    AVLTree<std::string, GroupStats> tree;
    Histogram<Person, double> hist;
    hist.setData(persons_);
    hist.setRanges(boundaries);
    if (isAge) hist.setMetric([](const Person& p) { return (double)p.getAge(); });
    else       hist.setMetric([](const Person& p) { return p.getSalary(); });

    // 3. Регистрируем метрики
    hist.addMetric<int>("Count", [](const ArraySequence<Person>& g) {
        return g.GetLength();
    });
    hist.addMetric<double>("Mean Age", [](const ArraySequence<Person>& g) {
        if (g.GetLength() == 0) return 0.0;
        double s = 0; for (int i = 0; i < g.GetLength(); ++i) s += g.Get(i).getAge();
        return s / g.GetLength();
    });
    hist.addMetric<double>("Mean Salary", [](const ArraySequence<Person>& g) {
        if (g.GetLength() == 0) return 0.0;
        double s = 0; for (int i = 0; i < g.GetLength(); ++i) s += g.Get(i).getSalary();
        return s / g.GetLength();
    });
    hist.addMetric<int>("Min Age", [](const ArraySequence<Person>& g) {
        if (g.GetLength() == 0) return 0;
        int m = g.Get(0).getAge();
        for (int i = 1; i < g.GetLength(); ++i) if (g.Get(i).getAge() < m) m = g.Get(i).getAge();
        return m;
    });
    hist.addMetric<int>("Max Age", [](const ArraySequence<Person>& g) {
        if (g.GetLength() == 0) return 0;
        int m = g.Get(0).getAge();
        for (int i = 1; i < g.GetLength(); ++i) if (g.Get(i).getAge() > m) m = g.Get(i).getAge();
        return m;
    });
    hist.addMetric<double>("StdDev Age", [](const ArraySequence<Person>& g) {
        if (g.GetLength() == 0) return 0.0;
        double sum = 0, sumSq = 0;
        for (int i = 0; i < g.GetLength(); ++i) {
            double v = g.Get(i).getAge();
            sum += v; sumSq += v * v;
        }
        double n = g.GetLength(), mean = sum / n;
        return std::sqrt(std::abs(sumSq / n - mean * mean));
    });

    // 4. Build
    std::string error;
    if (!hist.build(&tree, error)) {
        ErrorDialog err(QString::fromStdString(error), this); err.exec(); return;
    }

    // 5. Собираем строки
    struct Row { std::string key; int count; ArraySequence<ShrdPtr<IStatistics>> stats; };
    std::vector<Row> rows;
    tree.traverse(TraversalOrder::LKR, [&](const std::string& k, const GroupStats& gs) {
        rows.push_back({k, gs.count, gs.stats});
    });

    // 6. Динамическая таблица
    int numMetrics = rows.empty() ? 0 : rows[0].stats.GetLength();
    tableHistogram->setColumnCount(1 + numMetrics);
    QStringList headers;
    headers << "Диапазон";
    if (!rows.empty()) {
        for (int m = 0; m < rows[0].stats.GetLength(); ++m)
            headers << QString::fromStdString(rows[0].stats.Get(m)->getName());
    }
    tableHistogram->setHorizontalHeaderLabels(headers);
    tableHistogram->setRowCount(0);

    for (int r = 0; r < (int)rows.size(); ++r) {
        tableHistogram->insertRow(r);
        tableHistogram->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(rows[r].key)));
        for (int m = 0; m < rows[r].stats.GetLength(); ++m) {
            tableHistogram->setItem(r, 1 + m,
                                    new QTableWidgetItem(QString::fromStdString(rows[r].stats.Get(m)->computeAsString())));
        }
    }

    // 7. График
    QBarSet* set = new QBarSet("Количество человек");
    QStringList categories;
    for (auto& row : rows) {
        *set << row.count;
        categories << QString::fromStdString(row.key);
    }
    QBarSeries* series = new QBarSeries();
    series->append(set);
    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(isAge ? "Распределение по возрасту" : "Распределение по зарплате");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    QBarCategoryAxis* axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    QValueAxis* axisY = new QValueAxis();
    axisY->setTitleText("Количество людей");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    chartViewHist->setChart(chart);

    // 8. Человечки (с обрезкой сверху)
    if (stickmanView->isVisible()) {
        QGraphicsScene* scene = new QGraphicsScene(this);
        stickmanView->setScene(scene);
        int total = persons_.GetLength();
        double xPos = 30;

        for (auto& row : rows) {
            double percent = (total > 0) ? (double)row.count / total : 0.0;

            StickmanItem* item = new StickmanItem(3.0, percent);  // 3x размер = 60x120px
            item->setPos(xPos, 200);
            scene->addItem(item);

            QGraphicsTextItem* text = scene->addText(
                QString::fromStdString(row.key) + " (" + QString::number(row.count) + ")");
            text->setPos(xPos - 20, 340);

            xPos += 120;
        }
    }
}

void MainWindow::on_btnAddPerson_clicked() {
    QDialog dialog(this);
    dialog.setWindowTitle("Добавить человека");
    QFormLayout form(&dialog);

    QLineEdit* editLastName = new QLineEdit(&dialog);
    QLineEdit* editFirstName = new QLineEdit(&dialog);
    QLineEdit* editMiddleName = new QLineEdit(&dialog);
    QSpinBox* spinAge = new QSpinBox(&dialog);
    spinAge->setRange(1, 120);
    QDoubleSpinBox* spinSalary = new QDoubleSpinBox(&dialog);
    spinSalary->setRange(0, 1000000);
    spinSalary->setValue(50000);

    form.addRow("Фамилия:", editLastName);
    form.addRow("Имя:", editFirstName);
    form.addRow("Отчество:", editMiddleName);
    form.addRow("Возраст:", spinAge);
    form.addRow("Зарплата:", spinSalary);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);
    QObject::connect(&buttonBox, SIGNAL(accepted()), &dialog, SLOT(accept()));
    QObject::connect(&buttonBox, SIGNAL(rejected()), &dialog, SLOT(reject()));

    if (dialog.exec() == QDialog::Accepted) {
        std::string ln = editLastName->text().toStdString();
        std::string fn = editFirstName->text().toStdString();
        std::string mn = editMiddleName->text().toStdString();
        int age = spinAge->value();
        double salary = spinSalary->value();

        if (ln.empty() || fn.empty()) {
            ErrorDialog err("Фамилия и Имя не могут быть пустыми!", this);
            err.exec();
            return;
        }

        persons_.Append(Person(ln, fn, mn, age, salary));
        updateTablePersons();
    }
}

void MainWindow::on_btnSaveCSV_clicked() {
    if (persons_.GetLength() == 0) {
        ErrorDialog err("Нет данных для сохранения!", this);
        err.exec();
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить в CSV", "", "CSV файлы (*.csv)");
    if (fileName.isEmpty()) return;

    try {
        CSVHandler::savePersonsToCSV(fileName.toStdString(), persons_, ';');
        QMessageBox::information(this, "Успех", "Данные успешно сохранены!");
    } catch (const std::exception& e) {
        ErrorDialog err(QString::fromStdString(e.what()), this);
        err.exec();
    }
}

void MainWindow::on_btnLoadCSV_clicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Загрузить из CSV", "", "CSV файлы (*.csv)");
    if (fileName.isEmpty()) return;

    try {
        ArraySequence<Person> loaded = CSVHandler::loadPersonsFromCSV(fileName.toStdString(), ';');
        int addedCount = 0;

        for (int i = 0; i < loaded.GetLength(); ++i) {
            Person newP = loaded.Get(i);
            bool exists = false;
            for (int j = 0; j < persons_.GetLength(); ++j) {
                if (persons_.Get(j) == newP) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                persons_.Append(newP);
                addedCount++;
            }
        }
        updateTablePersons();
        QMessageBox::information(this, "Успех", QString("Прочитано: %1. Добавлено новых: %2").arg(loaded.GetLength()).arg(addedCount));
    } catch (const std::exception& e) {
        ErrorDialog err(QString::fromStdString(e.what()), this);
        err.exec();
    }
}

void MainWindow::on_btnRunBenchmark_clicked() {
    chartViewBench->setChart(new QChart()); // Очищаем старый
    QApplication::setOverrideCursor(Qt::WaitCursor); // Меняем курсор

    QLineSeries *seriesAVL = new QLineSeries();
    seriesAVL->setName("AVLTree");
    QLineSeries *seriesHash = new QLineSeries();
    seriesHash->setName("HashTable");

    std::vector<int> sizes = {1000, 5000, 10000, 25000, 50000};

    for (int N : sizes) {
        std::mt19937 gen(42);
        std::uniform_int_distribution<int> dist(0, N * 10);

        // Тест AVLTree
        auto start = std::chrono::high_resolution_clock::now();
        AVLTree<int, int> tree;
        for (int i = 0; i < N; ++i) {
            int v = dist(gen);
            tree.insert(v, v);
        }
        auto end = std::chrono::high_resolution_clock::now();
        double timeAVL = std::chrono::duration<double, std::milli>(end - start).count();

        // Тест HashTable
        gen.seed(42); // Сбрасываем генератор для честности
        start = std::chrono::high_resolution_clock::now();
        HashTable<int, int> hash;
        for (int i = 0; i < N; ++i) {
            int v = dist(gen);
            hash.add(v, v);
        }
        end = std::chrono::high_resolution_clock::now();
        double timeHash = std::chrono::duration<double, std::milli>(end - start).count();

        seriesAVL->append(N, timeAVL);
        seriesHash->append(N, timeHash);
    }

    QChart *chart = new QChart();
    chart->addSeries(seriesAVL);
    chart->addSeries(seriesHash);
    chart->setTitle("Сравнение скорости вставки (AVL vs HashTable)");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("Количество элементов (N)");
    chart->addAxis(axisX, Qt::AlignBottom);
    seriesAVL->attachAxis(axisX);
    seriesHash->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Время (мс)");
    chart->addAxis(axisY, Qt::AlignLeft);
    seriesAVL->attachAxis(axisY);
    seriesHash->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    chartViewBench->setChart(chart);
    QApplication::restoreOverrideCursor(); // Возвращаем курсор
}
void MainWindow::on_btnRunTests_clicked() {
    testlog->clear();
    g_passed = 0; g_total = 0; g_nextNumber = 1;
    g_currentTestPassed = true; g_failedChecks.clear();

    // 1. Накопитель вывода
    std::ostringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf(buffer.rdbuf());

    try {
        runAllAVLTreeTests();
        runAllHashTableTests();
    } catch (const std::exception& e) {
        std::cout << "Критическая ошибка: " << e.what() << "\n";
    } catch (...) {
        std::cout << "Неизвестная критическая ошибка!\n";
    }

    std::cout.rdbuf(oldCout);

    // 2. Декодируем все накопленные байты как UTF-8
    testlog->setPlainText(QString::fromUtf8(buffer.str().c_str()));
    QString result = QString("\n\nИтого: %1 из %2 тестов пройдено.").arg(g_passed).arg(g_total);
    testlog->append(result);
}
void MainWindow::on_searchEdit_textChanged(const QString& text) {
    for (int i = 0; i < tablePersons->rowCount(); ++i) {
        // Берем все три части ФИО
        QString lastName = tablePersons->item(i, 0)->text();
        QString firstName = tablePersons->item(i, 1)->text();
        QString middleName = tablePersons->item(i, 2)->text();

        // Склеиваем их в одну строку через пробел (как в реальном ФИО)
        QString fullName = lastName + " " + firstName + " " + middleName;

        // Проверяем, содержится ли введенный текст в полном ФИО (без учета регистра)
        bool match = fullName.contains(text, Qt::CaseInsensitive);

        // Если не совпало — прячем строку
        tablePersons->setRowHidden(i, !match);
    }
}
void MainWindow::on_btnRunAsymptotic_clicked() {
    QString path = benchFilePath->text().trimmed();
    if (path.isEmpty()) { ErrorDialog err("Сначала выберите CSV-файл!", this); err.exec(); return; }
    if (!QFile::exists(path)) { ErrorDialog err("Файл не найден:\n" + path, this); err.exec(); return; }

    btnRunAsymptotic->setEnabled(false);
    btnRunFileBenchmark->setEnabled(false);
    btnBrowseBenchFile->setEnabled(false);
    benchProgress->setValue(0);
    benchStatus->setText("Анализ асимптотики — инициализация...");
    asymptoticTable->setRowCount(0);
    asymptoticChart->setChart(new QChart());

    QThread* thread = new QThread;
    AsymptoticWorker* worker = new AsymptoticWorker(path);
    worker->moveToThread(thread);

    connect(thread, &QThread::started, worker, &AsymptoticWorker::doWork);
    connect(worker, &AsymptoticWorker::progressUpdate, this, [this](int pct, long long rows) {
        benchProgress->setValue(pct);
        benchStatus->setText(QString("Анализ: %1 строк (%2%)").arg(rows).arg(pct));
    });
    connect(worker, &AsymptoticWorker::finished, this, &MainWindow::onAsymptoticFinished);
    connect(worker, &AsymptoticWorker::error, this, &MainWindow::onAsymptoticError);
    connect(worker, &AsymptoticWorker::finished, thread, &QThread::quit);
    connect(worker, &AsymptoticWorker::error, thread, &QThread::quit);
    connect(thread, &QThread::finished, worker, &QObject::deleteLater);
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    thread->start();
}

void MainWindow::onAsymptoticFinished(AsymptoticResult result) {
    btnRunAsymptotic->setEnabled(true);
    btnRunFileBenchmark->setEnabled(true);
    btnBrowseBenchFile->setEnabled(true);
    benchProgress->setValue(100);
    benchStatus->setText("Анализ асимптотики — готово!");

    if (result.checkpoints.empty()) {
        benchLog->append("\n=== Анализ асимптотики ===\nНет данных (файл пуст или слишком мал).");
        return;
    }

    long long Nmin = result.checkpoints.front().n;
    long long Nmax = result.checkpoints.back().n;
    double theoreticalGrowth = std::log2((double)Nmax) / std::log2((double)Nmin);

    QLineSeries* avlLine = new QLineSeries();
    avlLine->setName("AVLTree (O(log N))");
    avlLine->setColor(QColor(200, 60, 60));
    QLineSeries* hashLine = new QLineSeries();
    hashLine->setName("HashTable (O(1))");
    hashLine->setColor(QColor(60, 160, 60));

    asymptoticTable->setRowCount((int)result.checkpoints.size());

    // Считаем min/max для логарифмической оси
    double minY = 1e9, maxY = 1e-9;

    for (size_t i = 0; i < result.checkpoints.size(); ++i) {
        auto& cp = result.checkpoints[i];
        double avlPerOp  = cp.avlCumulativeMs  / cp.n * 1000.0;
        double hashPerOp = cp.hashCumulativeMs / cp.n * 1000.0;

        // Клампим снизу, чтобы log(0) не выстрелил
        double avlY  = std::max(0.001, avlPerOp);
        double hashY = std::max(0.001, hashPerOp);

        avlLine->append((double)cp.n, avlY);
        hashLine->append((double)cp.n, hashY);

        if (avlY  < minY) minY = avlY;
        if (hashY < minY) minY = hashY;
        if (avlY  > maxY) maxY = avlY;
        if (hashY > maxY) maxY = hashY;

        asymptoticTable->setItem((int)i, 0, new QTableWidgetItem(QString::number(cp.n)));
        asymptoticTable->setItem((int)i, 1, new QTableWidgetItem(QString::number(avlPerOp, 'f', 3)));
        asymptoticTable->setItem((int)i, 2, new QTableWidgetItem(QString::number(hashPerOp, 'f', 3)));
        asymptoticTable->setItem((int)i, 3, new QTableWidgetItem(QString::number(avlPerOp / hashPerOp, 'f', 2)));
        asymptoticTable->setItem((int)i, 4, new QTableWidgetItem(QString::number(theoreticalGrowth, 'f', 2)));
    }

    QChart* chart = new QChart();
    chart->addSeries(avlLine);
    chart->addSeries(hashLine);
    chart->setTitle("Среднее время на операцию вставки (мкс) vs N — лог/лог шкала");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QLogValueAxis* axisX = new QLogValueAxis();
    axisX->setBase(10);
    axisX->setTitleText("N (логарифмическая шкала)");
    chart->addAxis(axisX, Qt::AlignBottom);
    avlLine->attachAxis(axisX);
    hashLine->attachAxis(axisX);

    // Логарифмическая Y-ось — обе линии видны
    QLogValueAxis* axisY = new QLogValueAxis();
    axisY->setBase(10);
    axisY->setMin(std::max(0.001, minY * 0.5));
    axisY->setMax(maxY * 2.0);
    axisY->setTitleText("Время на операцию (мкс, лог. шкала)");
    chart->addAxis(axisY, Qt::AlignLeft);
    avlLine->attachAxis(axisY);
    hashLine->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    asymptoticChart->setChart(chart);


    // === Анализ и вывод ===
    double avlFirst = result.checkpoints.front().avlCumulativeMs / result.checkpoints.front().n * 1000.0;
    double avlLast  = result.checkpoints.back().avlCumulativeMs / result.checkpoints.back().n * 1000.0;
    double hashFirst = result.checkpoints.front().hashCumulativeMs / result.checkpoints.front().n * 1000.0;
    double hashLast  = result.checkpoints.back().hashCumulativeMs / result.checkpoints.back().n * 1000.0;
    double avlGrowth = avlLast / avlFirst;
    double hashGrowth = hashLast / hashFirst;

    benchLog->append("\n=== Анализ асимптотики ===");
    benchLog->append(QString("N: от %1 до %2 (рост в %3 раз)")
                         .arg(Nmin).arg(Nmax).arg((double)Nmax / Nmin, 0, 'f', 1));
    benchLog->append(QString("AVL (O(log N)): %1 → %2 мкс/оп, рост x%3 (теория x%4)")
                         .arg(avlFirst, 0, 'f', 3).arg(avlLast, 0, 'f', 3)
                         .arg(avlGrowth, 0, 'f', 2).arg(theoreticalGrowth, 0, 'f', 2));
    benchLog->append(QString("Hash (O(1)): %1 → %2 мкс/оп, рост x%3 (теория ≈ 1.0)")
                         .arg(hashFirst, 0, 'f', 3).arg(hashLast, 0, 'f', 3)
                         .arg(hashGrowth, 0, 'f', 2));

    benchLog->append("");
    if (avlGrowth >= theoreticalGrowth * 0.5 && avlGrowth <= theoreticalGrowth * 2.5)
        benchLog->append("✓ Рост AVL соответствует O(log N)");
    else if (avlGrowth > theoreticalGrowth * 2.5)
        benchLog->append("⚠ Рост AVL больше ожидаемого — cache-эффекты на больших N");
    else
        benchLog->append("? Рост AVL меньше ожидаемого — перепроверьте замеры");

    if (hashGrowth <= 1.5)
        benchLog->append("✓ Рост Hash близок к константе — O(1) подтверждён");
    else if (hashGrowth <= 3.0)
        benchLog->append("~ Рост Hash умеренный — возможны cache-эффекты");
    else
        benchLog->append("⚠ Рост Hash больше ожидаемого O(1) — возможны коллизии");
}

void MainWindow::onAsymptoticError(QString message) {
    btnRunAsymptotic->setEnabled(true);
    btnRunFileBenchmark->setEnabled(true);
    btnBrowseBenchFile->setEnabled(true);
    benchProgress->setValue(0);
    benchStatus->setText("Ошибка!");
    ErrorDialog err(message, this);
    err.exec();
}
