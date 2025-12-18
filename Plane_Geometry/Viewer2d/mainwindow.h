#pragma once

#include <QMainWindow>

class QTabWidget;

class DrawWidget;
class Task3Widget;
class Task5Widget;
class Task6Widget;
class Task789Widget;
class Task10Widget;
class Task11Widget;
class Task12Widget;  // добавлено

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    QTabWidget* m_tabWidget;

    DrawWidget* m_task1Widget;
    Task3Widget* m_task3Widget;
    Task5Widget* m_task5Widget;
    Task6Widget* m_task6Widget;
    Task789Widget* m_task789Widget;
    Task10Widget* m_task10Widget;
    Task11Widget* m_task11Widget;
    Task12Widget* m_task12Widget; // добавлено
};
