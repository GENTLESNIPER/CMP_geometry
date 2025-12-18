#include "mainwindow.h"

#include "task1widget.h"
#include "task3widget.h"
#include "task5widget.h"
#include "task6widget.h"
#include "task789widget.h"
#include "task10widget.h"
#include "task11widget.h"
#include "task12widget.h"  // добавлено

#include <QTabWidget>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_tabWidget(new QTabWidget(this))
    , m_task1Widget(new DrawWidget(this))
    , m_task3Widget(new Task3Widget(this))
    , m_task5Widget(new Task5Widget(this))
    , m_task6Widget(new Task6Widget(this))
    , m_task789Widget(new Task789Widget(this))
    , m_task10Widget(new Task10Widget(this))
    , m_task11Widget(new Task11Widget(this))
    , m_task12Widget(new Task12Widget(this)) // добавлено
{
    setCentralWidget(m_tabWidget);

    // добавляем вкладки
    m_tabWidget->addTab(m_task1Widget, tr("Задача 1"));
    m_tabWidget->addTab(m_task3Widget, tr("Задача 3"));
    m_tabWidget->addTab(m_task5Widget, tr("Задача 5"));
    m_tabWidget->addTab(m_task6Widget, tr("Задача 6"));
    m_tabWidget->addTab(m_task789Widget, tr("Задачи 789"));
    m_tabWidget->addTab(m_task10Widget, tr("Задача 10"));
    m_tabWidget->addTab(m_task11Widget, tr("Задача 11"));
    m_tabWidget->addTab(m_task12Widget, tr("Задача 12")); // добавлено

    statusBar()->showMessage("Задача 1");

    // обновление статуса для задачи 1
    connect(m_task1Widget, &DrawWidget::positionComputed,
            this, [this](int pos) {
                statusBar()->showMessage(QString("Задача 1: %1").arg(pos));
            });

    // обновление статуса при смене вкладок
    connect(m_tabWidget, &QTabWidget::currentChanged,
            this, [this](int index) {
                switch (index) {
                case 0: statusBar()->showMessage("Задача 1"); break;
                case 1: statusBar()->showMessage("Задача 3"); break;
                case 2: statusBar()->showMessage("Задача 5"); break;
                case 3: statusBar()->showMessage("Задача 6"); break;
                case 4: statusBar()->showMessage("Задачи 789"); break;
                case 5: statusBar()->showMessage("Задача 10"); break;
                case 6: statusBar()->showMessage("Задача 11"); break;
                case 7: statusBar()->showMessage("Задача 12"); break; // добавлено
                default: statusBar()->clearMessage(); break;
                }
            });
}

MainWindow::~MainWindow() = default;
