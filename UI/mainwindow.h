#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QtCharts/QChartView>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QMovie>
#include <QSoundEffect>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsTextItem>
#include <QtCharts/QLineSeries>
#include <QElapsedTimer>
#include <QTextEdit>
#include <QProgressBar>
#include "TestsCSV/Benchmark.h"
#include "Core/Person.h"
#include "DataStructures/ArraySequence.h"
#include "UI/stickmanitem.h"
#include "DataStructures/HashTable.h"
#include "TestsCSV/TestRunner.h"
#include "TestsCSV/TestsAVLTree.h"
#include <QMetaType>
#include <QtCharts/QLogValueAxis>
Q_DECLARE_METATYPE(AsymptoticResult)

class FileBenchmarkWorker : public QObject {
    Q_OBJECT
public:
    FileBenchmarkWorker(const QString& path) : path_(path) {}
public slots:
    void doWork() {
        try {
            auto result = FileBenchmark::run(path_.toStdString(),
                                             [this](double progress, long long rows) {
                                                 emit progressUpdate((int)(progress * 100), rows);
                                             });
            emit finished(result.avlTimeMs, result.hashTimeMs,
                          result.rowsProcessed, result.fileSizeBytes);
        } catch (const std::bad_alloc&) {
            emit error("Недостаточно памяти для файла такого размера. Попробуйте файл поменьше (100-300 МБ).");
        } catch (const std::exception& e) {
            emit error(QString::fromStdString(e.what()));
        }
    }
signals:
    void progressUpdate(int percent, long long rows);
    void finished(double avlTime, double hashTime, long long rows, long long size);
    void error(QString message);
private:
    QString path_;
};
// Наше кастомное окно ошибки
class ErrorDialog : public QDialog {
public:
    ErrorDialog(const QString& message, QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Ошибка!");
        setFixedSize(300, 350);
        QVBoxLayout* layout = new QVBoxLayout(this);

        QLabel* label = new QLabel(message, this);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("color: red; font-weight: bold; font-size: 14px;");
        layout->addWidget(label);

        QLabel* gifLabel = new QLabel(this);
        gifLabel->setAlignment(Qt::AlignCenter);
        QMovie* movie = new QMovie("C:/Users/tereh/Downloads/minions-minion.gif");
        if (movie->isValid()) {
            gifLabel->setMovie(movie);
            movie->start();
        } else {
            gifLabel->setText("(Тут будет GIF)");
        }
        layout->addWidget(gifLabel);

        QPushButton* btnOk = new QPushButton("Я понял", this);
        connect(btnOk, &QPushButton::clicked, this, &QDialog::accept);
        layout->addWidget(btnOk);

        QSoundEffect* effect = new QSoundEffect(this);
        effect->setSource(QUrl::fromLocalFile("C:/Users/tereh/Downloads/minions-short-laugh.wav"));
        effect->setVolume(0.5f);
        effect->play();
    }
};
class AsymptoticWorker : public QObject {
    Q_OBJECT
public:
    AsymptoticWorker(const QString& path) : path_(path) {}
public slots:
    void doWork() {
        try {
            std::vector<long long> checkpoints = {
                10'000LL, 50'000LL, 100'000LL, 500'000LL,
                1'000'000LL, 5'000'000LL, 10'000'000LL, 50'000'000LL
            };
            auto result = FileBenchmark::runAsymptotic(
                path_.toStdString(), checkpoints,
                [this](double progress, long long rows) {
                    emit progressUpdate((int)(progress * 100), rows);
                });
            emit finished(result);
        } catch (const std::bad_alloc&) {
            emit error("Недостаточно памяти для файла такого размера.");
        } catch (const std::exception& e) {
            emit error(QString::fromStdString(e.what()));
        }
    }
signals:
    void progressUpdate(int percent, long long rows);
    void finished(AsymptoticResult result);
    void error(QString message);
private:
    QString path_;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnGenerate_clicked();
    void on_btnAddPerson_clicked();
    void on_btnDeletePerson_clicked();
    void on_btnSaveCSV_clicked();
    void on_btnLoadCSV_clicked();
    void on_btnBuildHist_clicked();
    void on_btnRunBenchmark_clicked();
    void on_btnToggleView_clicked(); // НОВЫЙ СЛОТ
    void on_btnClearPersons_clicked();
    void on_btnRunTests_clicked();
    void on_searchEdit_textChanged(const QString& text);
    void on_btnBrowseBenchFile_clicked();
    void on_btnRunFileBenchmark_clicked();
    void onFileBenchmarkFinished(double avlTime, double hashTime, long long rows, long long size);
    void onFileBenchmarkError(QString message);
    void on_btnRunAsymptotic_clicked();
    void onAsymptoticFinished(AsymptoticResult result);
    void onAsymptoticError(QString message);

private:
    QTabWidget* tabWidget;

    // Вкладка 1
    QTableWidget* tablePersons;
    QSpinBox* spinGenerateCount;
    QPushButton* btnGenerate;
    QPushButton* btnAddPerson;
    QPushButton* btnDeletePerson;
    QPushButton* btnSaveCSV;
    QPushButton* btnLoadCSV;
    QPushButton* btnClearPersons;
    QLineEdit* searchEdit;

    // Вкладка 2
    QComboBox* comboMetric;
    QLineEdit* rangesEdit;
    QSpinBox* spinStep;
    QPushButton* btnBuildHist;
    QPushButton* btnToggleView; // НОВАЯ КНОПКА
    QTableWidget* tableHistogram;
    QChartView* chartViewHist;
    QGraphicsView* stickmanView; // НОВОЕ ПОЛЕ ДЛЯ ЧЕЛОВЕЧКОВ

    // Вкладка 3
    QPushButton* btnRunBenchmark;
    QPushButton* btnRunTests;
    QChartView* chartViewBench;
    QTextEdit* testlog;
    QLineEdit* benchFilePath;
    QPushButton* btnBrowseBenchFile;
    QPushButton* btnRunFileBenchmark;
    QProgressBar* benchProgress;
    QLabel* benchStatus;
    QTextEdit* benchLog;
    QPushButton* btnRunAsymptotic;
    QChartView* asymptoticChart;
    QTableWidget* asymptoticTable;

    ArraySequence<Person> persons_;

    void updateTablePersons();
    void setupUI();
};

#endif // MAINWINDOW_H
