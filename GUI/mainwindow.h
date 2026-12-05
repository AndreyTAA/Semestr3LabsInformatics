#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTextEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QStackedWidget>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QMap>
#include <QSet>
#include <QString>
#include <QPointF>
#include <QColor>

// Qt Charts (Qt6)
#include <QChartView>
#include <QLineSeries>
#include <QChart>

#include "Graph.h"
#include "GraphGenerator.h"
#include "Entities.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onRoleChanged(int index);
    void onGenerateGraph();
    void onMayorCloseRoad();
    void onMayorOpenRoad();
    void onCreateOrder();
    void onDispatcherRunDijkstra();
    void onDispatcherRunMST();
    void onDispatcherRunSCC();
    void onRunTests();
    void onRunBenchmark();

private:
    void setupUI();
    void updateGraphVisualization();
    void updateNodeComboBoxes();
    void log(const QString& message);
    void clearHighlights();

    // ====== Состояние ======
    Graph<NodeData, RoadAttributes> currentGraph;
    GraphGenerator generator;
    QMap<QString, QPointF> nodePositions;
    QSet<QString> highlightedEdges;
    QMap<QString, QColor> highlightedNodes;
    GUID clientOrderNode;
    bool hasOrder;

    // ====== UI Элементы ======
    QTabWidget* mainTabs;

    // Симулятор
    QCheckBox* directedCheckBox;
    QComboBox* roleSelector;
    QStackedWidget* rolePanels;

    // Мэр
    QComboBox* mayorFromCombo;
    QComboBox* mayorToCombo;
    QDoubleSpinBox* mayorWeightSpinBox;
    QPushButton* btnCloseRoad;
    QPushButton* btnOpenRoad;

    // Клиент
    QComboBox* clientDestinationCombo;
    QPushButton* btnCreateOrder;

    // Диспетчер
    QComboBox* dispStartCombo;
    QComboBox* dispEndCombo;
    QDoubleSpinBox* timeSpinBox;
    QPushButton* btnDijkstra;
    QPushButton* btnMST;
    QPushButton* btnSCC;
    QTextEdit* dispatcherLog;

    // Граф
    QGraphicsScene* graphScene;
    QGraphicsView* graphView;

    // Тесты
    QPushButton* btnRunTests;
    QTextEdit* testsLog;

    // Бенчмарк
    QPushButton* btnRunBenchmark;
    QTableWidget* benchmarkTable;
    QChartView* chartView;
};

#endif // MAINWINDOW_H
