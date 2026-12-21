#include "mainwindow.h"
#include "ui_mainwindow.h"

namespace {

constexpr int kDisplayPrecision = 15;

QString NormalizeNumber(QString text) {
    const bool negative = text.startsWith('-');
    if (negative) {
        text.remove(0, 1);
    }
    qsizetype first_digit{};
    while (first_digit < text.size() && text[first_digit] == '0') {
        ++first_digit;
    }
    text.remove(0, first_digit);
    if (text.isEmpty() || text.startsWith('.')) {
        text.prepend('0');
    }
    if (negative) {
        text.prepend('-');
    }
    return text;
}

QString OpToString(Operation op) {
    switch (op) {
        case Operation::ADDITION:
            return "+";
        case Operation::SUBTRACTION:
            return QStringLiteral("−");
        case Operation::MULTIPLICATION:
            return QStringLiteral("×");
        case Operation::DIVISION:
            return QStringLiteral("÷");
        case Operation::POWER:
            return "^";
        case Operation::NO_OPERATION:
            return {};
    }
    return {};
}

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui_(std::make_unique<Ui::MainWindow>()) {
    ui_->setupUi(this);

    for (auto* button : {ui_->btn_zero, ui_->btn_one, ui_->btn_two, ui_->btn_three,
                         ui_->btn_four, ui_->btn_five, ui_->btn_six, ui_->btn_seven,
                         ui_->btn_eight, ui_->btn_nine}) {
        connect(button, &QPushButton::clicked, this, [this, button] {
            AddText(button->text());
        });
    }

    connect(ui_->btn_decimal, &QPushButton::clicked, this, [this] {
        if (!input_number_.contains('.')) {
            AddText(".");
        }
    });
    connect(ui_->btn_sign, &QPushButton::clicked, this, [this] {
        if (input_number_.isEmpty()) {
            return;
        }
        SetText(input_number_.startsWith('-') ? input_number_.mid(1) : "-" + input_number_);
    });
    connect(ui_->btn_backspace, &QPushButton::clicked, this, [this] {
        if (!input_number_.isEmpty()) {
            input_number_.chop(1);
            const QString text = NormalizeNumber(input_number_);
            SetText(text == "-0" ? QStringLiteral("0") : text);
        }
    });

    connect(ui_->btn_add, &QPushButton::clicked, this, [this] {
        SetOperation(Operation::ADDITION);
    });
    connect(ui_->btn_subtract, &QPushButton::clicked, this, [this] {
        SetOperation(Operation::SUBTRACTION);
    });
    connect(ui_->btn_multiply, &QPushButton::clicked, this, [this] {
        SetOperation(Operation::MULTIPLICATION);
    });
    connect(ui_->btn_divide, &QPushButton::clicked, this, [this] {
        SetOperation(Operation::DIVISION);
    });
    connect(ui_->btn_power, &QPushButton::clicked, this, [this] {
        SetOperation(Operation::POWER);
    });
    connect(ui_->btn_equals, &QPushButton::clicked, this, &MainWindow::Calculate);
    connect(ui_->btn_clear, &QPushButton::clicked, this, [this] {
        current_operation_ = Operation::NO_OPERATION;
        ui_->l_formula->clear();
        SetText("0");
    });

    connect(ui_->btn_save_memory, &QPushButton::clicked, this, [this] {
        memory_number_ = active_number_;
        has_memory_ = true;
        ui_->l_memory->setText("M");
    });
    connect(ui_->btn_clear_memory, &QPushButton::clicked, this, [this] {
        has_memory_ = false;
        ui_->l_memory->clear();
    });
    connect(ui_->btn_read_memory, &QPushButton::clicked, this, [this] {
        if (has_memory_) {
            active_number_ = memory_number_;
            ui_->l_result->setText(QString::number(active_number_, 'g', kDisplayPrecision));
            input_number_.clear();
        }
    });

    SetText("0");
}

MainWindow::~MainWindow() = default;

void MainWindow::SetText(const QString& text) {
    if (current_operation_ == Operation::NO_OPERATION) {
        ui_->l_formula->clear();
    }
    input_number_ = NormalizeNumber(text);
    active_number_ = input_number_.toDouble();
    ui_->l_result->setText(input_number_);
}

void MainWindow::AddText(const QString& suffix) {
    SetText(input_number_ + suffix);
}

void MainWindow::SetOperation(Operation op) {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
    }
    current_operation_ = op;
    ui_->l_formula->setText(QStringLiteral("%1 %2").arg(calculator_.GetNumber(), 0, 'g', kDisplayPrecision).arg(OpToString(op)));
    input_number_.clear();
}

void MainWindow::Calculate() {
    if (current_operation_ == Operation::NO_OPERATION) {
        return;
    }
    ui_->l_formula->setText(QStringLiteral("%1 %2 %3 =")
                                .arg(calculator_.GetNumber(), 0, 'g', kDisplayPrecision)
                                .arg(OpToString(current_operation_))
                                .arg(active_number_, 0, 'g', kDisplayPrecision));
    switch (current_operation_) {
        case Operation::ADDITION:
            calculator_.Add(active_number_);
            break;
        case Operation::SUBTRACTION:
            calculator_.Sub(active_number_);
            break;
        case Operation::MULTIPLICATION:
            calculator_.Mul(active_number_);
            break;
        case Operation::DIVISION:
            calculator_.Div(active_number_);
            break;
        case Operation::POWER:
            calculator_.Pow(active_number_);
            break;
        case Operation::NO_OPERATION:
            break;
    }
    active_number_ = calculator_.GetNumber();
    ui_->l_result->setText(QString::number(active_number_, 'g', kDisplayPrecision));
    input_number_.clear();
    current_operation_ = Operation::NO_OPERATION;
}