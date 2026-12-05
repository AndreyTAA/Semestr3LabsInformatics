#include "mainwindow.h"
#include "TestRunner.h"
#include "GraphAlgorithms.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QLabel>
#include <QHeaderView>
#include <QApplication>
#include <QPolygonF>
#include <QPen>
#include <chrono>
#include <cmath>
using namespace graph_algo;
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), hasOrder(false) {
    setupUI();
    onGenerateGraph();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    setWindowTitle("Логистика: Графовые Алгоритмы");
    resize(1200, 800);

    mainTabs = new QTabWidget(this);
    setCentralWidget(mainTabs);

    // ================= ВКЛАДКА 1: СИМУЛЯТОР =================
    QWidget* simTab = new QWidget();
    QHBoxLayout* simLayout = new QHBoxLayout(simTab);

    QWidget* controlPanel = new QWidget();
    QVBoxLayout* controlLayout = new QVBoxLayout(controlPanel);
    controlLayout->setAlignment(Qt::AlignTop);

    QPushButton* btnGen = new QPushButton("Сгенерировать новый граф");
    connect(btnGen, &QPushButton::clicked, this, &MainWindow::onGenerateGraph);
    controlLayout->addWidget(btnGen);

    directedCheckBox = new QCheckBox("Ориентированный граф");
    directedCheckBox->setChecked(false);
    controlLayout->addWidget(directedCheckBox);

    roleSelector = new QComboBox();
    roleSelector->addItems({"Мэр", "Клиент", "Диспетчер"});
    connect(roleSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onRoleChanged);
    controlLayout->addWidget(new QLabel("<b>Текущая роль:</b>"));
    controlLayout->addWidget(roleSelector);

    rolePanels = new QStackedWidget();

    // Панель Мэра
    QWidget* mayorPanel = new QWidget();
    QVBoxLayout* mayorLayout = new QVBoxLayout(mayorPanel);
    mayorFromCombo = new QComboBox();
    mayorToCombo = new QComboBox();
    mayorWeightSpinBox = new QDoubleSpinBox();
    mayorWeightSpinBox->setRange(1.0, 100.0);
    mayorWeightSpinBox->setValue(15.0);
    mayorWeightSpinBox->setPrefix("Вес (мин): ");

    btnCloseRoad = new QPushButton("Закрыть дорогу (Ремонт)");
    btnOpenRoad = new QPushButton("Открыть дорогу");
    connect(btnCloseRoad, &QPushButton::clicked, this, &MainWindow::onMayorCloseRoad);
    connect(btnOpenRoad, &QPushButton::clicked, this, &MainWindow::onMayorOpenRoad);

    mayorLayout->addWidget(new QLabel("Откуда:")); mayorLayout->addWidget(mayorFromCombo);
    mayorLayout->addWidget(new QLabel("Куда:"));   mayorLayout->addWidget(mayorToCombo);
    mayorLayout->addWidget(mayorWeightSpinBox);
    mayorLayout->addWidget(btnCloseRoad);
    mayorLayout->addWidget(btnOpenRoad);
    rolePanels->addWidget(mayorPanel);

    // Панель Клиента
    QWidget* clientPanel = new QWidget();
    QVBoxLayout* clientLayout = new QVBoxLayout(clientPanel);
    clientDestinationCombo = new QComboBox();
    btnCreateOrder = new QPushButton("Сделать заказ");
    connect(btnCreateOrder, &QPushButton::clicked, this, &MainWindow::onCreateOrder);
    clientLayout->addWidget(new QLabel("Мой адрес (пункт назначения):"));
    clientLayout->addWidget(clientDestinationCombo);
    clientLayout->addWidget(btnCreateOrder);
    rolePanels->addWidget(clientPanel);

    // Панель Диспетчера
    QWidget* dispPanel = new QWidget();
    QVBoxLayout* dispLayout = new QVBoxLayout(dispPanel);
    dispStartCombo = new QComboBox();
    dispEndCombo = new QComboBox();
    timeSpinBox = new QDoubleSpinBox();
    timeSpinBox->setRange(0, 24);
    timeSpinBox->setValue(9.0);
    timeSpinBox->setPrefix("Час: ");

    btnDijkstra = new QPushButton("Найти кратчайший путь (Дейкстра)");
    btnMST      = new QPushButton("Построить остов (MST)");
    btnSCC      = new QPushButton("Найти SCC (Тарьян)");

    connect(btnDijkstra, &QPushButton::clicked, this, &MainWindow::onDispatcherRunDijkstra);
    connect(btnMST,      &QPushButton::clicked, this, &MainWindow::onDispatcherRunMST);
    connect(btnSCC,      &QPushButton::clicked, this, &MainWindow::onDispatcherRunSCC);

    dispLayout->addWidget(new QLabel("Откуда (Склад):")); dispLayout->addWidget(dispStartCombo);
    dispLayout->addWidget(new QLabel("Куда (Клиент):"));  dispLayout->addWidget(dispEndCombo);
    dispLayout->addWidget(new QLabel("Время выезда (для пробок):")); dispLayout->addWidget(timeSpinBox);
    dispLayout->addWidget(btnDijkstra);
    dispLayout->addWidget(btnMST);
    dispLayout->addWidget(btnSCC);

    dispatcherLog = new QTextEdit();
    dispatcherLog->setReadOnly(true);
    dispLayout->addWidget(new QLabel("Лог диспетчера:"));
    dispLayout->addWidget(dispatcherLog);
    rolePanels->addWidget(dispPanel);

    controlLayout->addWidget(rolePanels);
    simLayout->addWidget(controlPanel, 1);

    graphScene = new QGraphicsScene(this);
    graphView  = new QGraphicsView(graphScene);
    graphView->setRenderHint(QPainter::Antialiasing);
    simLayout->addWidget(graphView, 3);

    mainTabs->addTab(simTab, "Симулятор");

    // ================= ВКЛАДКА 2: ТЕСТЫ =================
    QWidget* testsTab = new QWidget();
    QVBoxLayout* testsLayout = new QVBoxLayout(testsTab);
    btnRunTests = new QPushButton("Запустить Unit-тесты");
    testsLog    = new QTextEdit();
    testsLog->setReadOnly(true);
    connect(btnRunTests, &QPushButton::clicked, this, &MainWindow::onRunTests);
    testsLayout->addWidget(btnRunTests);
    testsLayout->addWidget(testsLog);
    mainTabs->addTab(testsTab, "Тесты");

    // ================= ВКЛАДКА 3: БЕНЧМАРК =================
    QWidget* benchTab = new QWidget();
    QVBoxLayout* benchLayout = new QVBoxLayout(benchTab);
    btnRunBenchmark = new QPushButton("Запустить замеры");
    benchmarkTable  = new QTableWidget(0, 2);
    benchmarkTable->setHorizontalHeaderLabels({"N (узлы)", "Время (мс)"});
    benchmarkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    chartView = new QChartView(new QChart());
    chartView->setRenderHint(QPainter::Antialiasing);

    connect(btnRunBenchmark, &QPushButton::clicked, this, &MainWindow::onRunBenchmark);
    benchLayout->addWidget(btnRunBenchmark);
    benchLayout->addWidget(benchmarkTable, 1);
    benchLayout->addWidget(chartView, 1);
    mainTabs->addTab(benchTab, "Бенчмарк");

    onRoleChanged(0);
}

void MainWindow::onRoleChanged(int index) {
    rolePanels->setCurrentIndex(index);
}

void MainWindow::onGenerateGraph() {
    bool ok;
    int nodeCount = QInputDialog::getInt(this, "Генерация графа",
                                         "Введите количество вершин (от 5 до 50):",
                                         10, 5, 50, 1, &ok);
    if (!ok && currentGraph.getNodeCount() > 0) return;
    if (!ok) nodeCount = 10;

    bool isDirected = directedCheckBox->isChecked();
    currentGraph = generator.generateRandomGraph(nodeCount, 0.2, isDirected, true);
    clearHighlights();
    hasOrder = false;
    btnSCC->setEnabled(isDirected);

    nodePositions.clear();
    auto nodes = currentGraph.getAllNodes();
    double radius = 250;
    double cx = 350, cy = 350;

    for (int i = 0; i < nodes.GetLength(); ++i) {
        double angle = 2 * M_PI * i / nodes.GetLength();
        double x = cx + radius * cos(angle);
        double y = cy + radius * sin(angle);
        nodePositions[QString::fromStdString(nodes[i].first.toString())] = QPointF(x, y);
    }

    updateNodeComboBoxes();
    updateGraphVisualization();
    dispatcherLog->clear();
    log("Граф сгенерирован. Узлов: " + QString::number(nodeCount) +
        (isDirected ? " (Ориентированный)" : " (Неориентированный)"));
}

void MainWindow::updateNodeComboBoxes() {
    mayorFromCombo->clear(); mayorToCombo->clear();
    clientDestinationCombo->clear();
    dispStartCombo->clear(); dispEndCombo->clear();

    auto nodes = currentGraph.getAllNodes();
    for (int i = 0; i < nodes.GetLength(); ++i) {
        QString name = QString::fromStdString(nodes[i].second.name);
        QString id   = QString::fromStdString(nodes[i].first.toString());

        mayorFromCombo->addItem(name, id);
        mayorToCombo->addItem(name, id);
        clientDestinationCombo->addItem(name, id);
        dispStartCombo->addItem(name, id);
        dispEndCombo->addItem(name, id);
    }
}

void MainWindow::updateGraphVisualization() {
    graphScene->clear();
    auto edges = currentGraph.getAllEdges();
    auto nodes = currentGraph.getAllNodes();

    // --- Рисуем рёбра ---
    for (int i = 0; i < edges.GetLength(); ++i) {
        QString fromId = QString::fromStdString(std::get<0>(edges[i]).toString());
        QString toId   = QString::fromStdString(std::get<1>(edges[i]).toString());
        RoadAttributes edgeData = std::get<2>(edges[i]);

        if (!nodePositions.contains(fromId) || !nodePositions.contains(toId)) continue;

        QPointF p1 = nodePositions[fromId];
        QPointF p2 = nodePositions[toId];

        bool isHighlighted = highlightedEdges.contains(fromId + "-" + toId) ||
                             highlightedEdges.contains(toId + "-" + fromId);
        QColor edgeColor = isHighlighted ? Qt::red : Qt::gray;
        int edgeWidth    = isHighlighted ? 4 : 2;
        QPen pen(edgeColor, edgeWidth);

        QPointF dir = p2 - p1;
        double len = std::sqrt(dir.x()*dir.x() + dir.y()*dir.y());
        if (len < 1.0) continue;
        QPointF unit = dir / len;
        double nodeRadius = 15.0;

        if (currentGraph.isDirected()) {
            QPointF lineStart = p1 + unit * nodeRadius;
            QPointF lineEnd   = p2 - unit * nodeRadius;
            graphScene->addLine(QLineF(lineStart, lineEnd), pen);

            QPointF perp(-unit.y(), unit.x());
            double arrowSize = 12.0;
            QPointF tip   = lineEnd;
            QPointF base1 = tip - unit * arrowSize + perp * (arrowSize * 0.4);
            QPointF base2 = tip - unit * arrowSize - perp * (arrowSize * 0.4);

            QPolygonF arrowHead;
            arrowHead << tip << base1 << base2;
            graphScene->addPolygon(arrowHead, QPen(edgeColor, 1), QBrush(edgeColor));
        } else {
            graphScene->addLine(QLineF(p1, p2), pen);
        }

        // Вес ребра по центру
        QPointF mid = (p1 + p2) / 2.0;
        auto textWeight = graphScene->addText(
            QString::number(edgeData.getTime(0), 'f', 0) + "м");
        textWeight->setDefaultTextColor(Qt::darkRed);
        textWeight->setPos(mid.x() - 10, mid.y() - 15);
        QFont font = textWeight->font(); font.setPointSize(8);
        textWeight->setFont(font);
    }

    // --- Рисуем вершины ---
    for (int i = 0; i < nodes.GetLength(); ++i) {
        QString id = QString::fromStdString(nodes[i].first.toString());
        if (!nodePositions.contains(id)) continue;

        QPointF p = nodePositions[id];
        QColor color = Qt::blue;
        if (nodes[i].second.type == NodeType::Depot)  color = Qt::darkGreen;
        if (nodes[i].second.type == NodeType::Client) color = Qt::red;

        if (highlightedNodes.contains(id)) {
            color = highlightedNodes.value(id);
        }

        graphScene->addEllipse(p.x() - 15, p.y() - 15, 30, 30,
                               QPen(Qt::black, 2), QBrush(color));
        auto text = graphScene->addText(QString::fromStdString(nodes[i].second.name));
        text->setPos(p.x() - 15, p.y() + 15);
    }
}

void MainWindow::clearHighlights() {
    highlightedEdges.clear();
    highlightedNodes.clear();
    updateGraphVisualization();
}

// ==================== МЭР ====================

void MainWindow::onMayorCloseRoad() {
    if (mayorFromCombo->currentIndex() < 0) return;
    QString fromId = mayorFromCombo->currentData().toString();
    QString toId   = mayorToCombo->currentData().toString();

    auto res = currentGraph.removeEdge(GUID(fromId.toStdString()),
                                       GUID(toId.toStdString()));
    if (!res.has_value()) {
        QMessageBox::warning(this, "Ошибка", "Дорога не найдена!");
        return;
    }
    updateGraphVisualization();
    log("Мэр закрыл дорогу: " + mayorFromCombo->currentText() +
        " -> " + mayorToCombo->currentText());
}

void MainWindow::onMayorOpenRoad() {
    if (mayorFromCombo->currentIndex() < 0) return;
    QString fromId = mayorFromCombo->currentData().toString();
    QString toId   = mayorToCombo->currentData().toString();
    double weight  = mayorWeightSpinBox->value();

    auto res = currentGraph.addEdge(GUID(fromId.toStdString()),
                                    GUID(toId.toStdString()),
                                    RoadAttributes(weight, 100.0));
    if (!res.has_value()) {
        QMessageBox::warning(this, "Ошибка", "Дорога уже существует!");
        return;
    }
    updateGraphVisualization();
    log(QString("Мэр открыл дорогу: %1 -> %2 (Вес: %3)")
            .arg(mayorFromCombo->currentText())
            .arg(mayorToCombo->currentText())
            .arg(weight));
}

// ==================== КЛИЕНТ ====================

void MainWindow::onCreateOrder() {
    if (clientDestinationCombo->currentIndex() < 0) return;
    clientOrderNode = GUID(clientDestinationCombo->currentData().toString().toStdString());
    hasOrder = true;

    QString destName = clientDestinationCombo->currentText();
    log("Клиент сделал заказ в узел: " + destName);
    QMessageBox::information(this, "Заказ принят",
                             "Ваш заказ в пункт '" + destName + "' передан диспетчеру!");
}

// ==================== ДИСПЕТЧЕР ====================

void MainWindow::onDispatcherRunDijkstra() {
    if (dispStartCombo->currentIndex() < 0) return;
    QString fromId = dispStartCombo->currentData().toString();
    QString toIdStr = dispEndCombo->currentData().toString();
    double time = timeSpinBox->value();

    if (hasOrder && toIdStr != QString::fromStdString(clientOrderNode.toString())) {
        log("Ошибка: В узел (" + dispEndCombo->currentText() + ") не было заказов!");
        return;
    }

    clearHighlights();
    auto path = graph_algo::dijkstra(currentGraph,
                                     GUID(fromId.toStdString()),
                                     GUID(toIdStr.toStdString()),
                                     time);
    if (!path.has_value()) {
        log("Путь не найден! Возможно, дороги перекрыты.");
        return;
    }

    const PathResult& r = path.value();
    for (int i = 0; i < r.path.GetLength() - 1; ++i) {
        QString a = QString::fromStdString(r.path[i].toString());
        QString b = QString::fromStdString(r.path[i+1].toString());
        highlightedEdges.insert(a + "-" + b);
        if (!currentGraph.isDirected()) {
            highlightedEdges.insert(b + "-" + a);
        }
    }
    updateGraphVisualization();

    QString logMsg = QString("Путь найден! Время прибытия: %1 ч. Маршрут: ")
                         .arg(r.totalTime, 0, 'f', 1);
    for (int i = 0; i < r.path.GetLength(); ++i) {
        auto nOpt = currentGraph.getNode(r.path[i]);
        if (nOpt.has_value()) {
            logMsg += QString::fromStdString(nOpt.value().name);
            if (i < r.path.GetLength() - 1) logMsg += " -> ";
        }
    }
    log(logMsg);
}

void MainWindow::onDispatcherRunMST() {
    clearHighlights();
    auto mst = graph_algo::kruskalMST(currentGraph);
    if (!mst.has_value()) {
        log("Ошибка: граф несвязный (Мэр слишком много дорог сломал).");
        return;
    }

    const auto& edges = mst.value();
    for (int i = 0; i < edges.GetLength(); ++i) {
        QString a = QString::fromStdString(std::get<0>(edges[i]).toString());
        QString b = QString::fromStdString(std::get<1>(edges[i]).toString());
        highlightedEdges.insert(a + "-" + b);
        highlightedEdges.insert(b + "-" + a);
    }
    updateGraphVisualization();
    log("Минимальный остов построен. Включает рёбер: " +
        QString::number(edges.GetLength()));
}

void MainWindow::onDispatcherRunSCC() {
    clearHighlights();
    auto scc = graph_algo::tarjanSCC(currentGraph);
    if (scc.GetLength() == 0) {
        log("SCC не найдены (граф неориентированный).");
        return;
    }

    QList<QColor> sccColors = {
        QColor(255, 105, 180),  // Hot Pink
        QColor(0, 255, 255),    // Cyan
        QColor(255, 165, 0),    // Orange
        QColor(50, 205, 50),    // Lime Green
        QColor(148, 0, 211),    // Dark Violet
        QColor(255, 215, 0),    // Gold
        QColor(0, 191, 255)     // Deep Sky Blue
    };

    for (int i = 0; i < scc.GetLength(); ++i) {
        QColor color = sccColors[i % sccColors.size()];
        for (int j = 0; j < scc[i].GetLength(); ++j) {
            highlightedNodes.insert(
                QString::fromStdString(scc[i][j].toString()), color);
        }
    }
    updateGraphVisualization();
    log("Найдено компонент сильной связности: " +
        QString::number(scc.GetLength()) + " (раскрашены в разные цвета)");
}

void MainWindow::log(const QString& message) {
    dispatcherLog->append(message);
}

// ==================== ТЕСТЫ ====================

void MainWindow::onRunTests() {
    testsLog->clear();
    auto results = TestRunner::runAllTests();
    int passed = 0;

    for (const auto& res : results) {
        QString verdict = res.passed
                              ? "<font color='green'>[PASSED]</font>"
                              : "<font color='red'>[FAILED]</font>";
        if (res.passed) passed++;

        testsLog->append(QString("%1. %2\n   Вердикт: %3")
                             .arg(res.id).arg(res.description).arg(verdict));
        if (!res.passed) {
            testsLog->append(QString("   <font color='red'>Где упало: %1</font>")
                                 .arg(res.errorDetails));
        }
        testsLog->append("");
    }
    testsLog->append(QString("<b>Итого пройдено: %1 из %2</b>")
                         .arg(passed).arg(results.size()));
}

// ==================== БЕНЧМАРК ====================

void MainWindow::onRunBenchmark() {
    benchmarkTable->setRowCount(0);
    QLineSeries* series = new QLineSeries();
    series->setName("Время (мс)");

    std::vector<int> sizes = {50, 100, 150, 200, 250, 300};

    for (int N : sizes) {
        QApplication::processEvents();

        GuiGraph dag = generator.generateDAG(N, 0.05);
        auto start = std::chrono::high_resolution_clock::now();
        graph_algo::topologicalSort(dag);
        auto end = std::chrono::high_resolution_clock::now();
        double timeMs = std::chrono::duration<double, std::milli>(end - start).count();

        int row = benchmarkTable->rowCount();
        benchmarkTable->insertRow(row);
        benchmarkTable->setItem(row, 0, new QTableWidgetItem(QString::number(N)));
        benchmarkTable->setItem(row, 1, new QTableWidgetItem(QString::number(timeMs, 'f', 2)));
        series->append(N, timeMs);
    }

    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->createDefaultAxes();
    chart->setTitle("Зависимость времени топосортировки от размера графа (N)");
    chartView->setChart(chart);
    QMessageBox::information(this, "Бенчмарк", "Замеры завершены!");
}
