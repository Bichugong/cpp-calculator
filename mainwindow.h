#pragma once

#include <QMainWindow>
#include <QString>
#include <memory>

#include "calculator.h"

namespace Ui {
class MainWindow;
}

enum class Operation {
    NO_OPERATION,
    ADDITION,
    SUBTRACTION,
    MULTIPLICATION,
    DIVISION,
    POWER
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void SetText(const QString& text);
    void AddText(const QString& suffix);
    void SetOperation(Operation op);
    void Calculate();

    std::unique_ptr<Ui::MainWindow> ui_;
    Calculator calculator_{};
    QString input_number_{};
    double active_number_{};
    Operation current_operation_{Operation::NO_OPERATION};
    double memory_number_{};
    bool has_memory_{};
};