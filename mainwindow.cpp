#include "mainwindow.h"

#include "ui_mainwindow.h"

#include <array>
#include <utility>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui_(new Ui::MainWindow) {
    ui_->setupUi(this);

    const std::array digits{ui_->btn_zero, ui_->btn_one, ui_->btn_two, ui_->btn_three,
                            ui_->btn_four, ui_->btn_five, ui_->btn_six, ui_->btn_seven,
                            ui_->btn_eight, ui_->btn_nine};
    for (int digit = 0; digit < static_cast<int>(digits.size()); ++digit) {
        connect(digits[digit], &QPushButton::clicked, this, [this, digit] {
            if (digit_callback_) {
                digit_callback_(digit);
            }
        });
    }

    const auto bind_operation = [this](QPushButton* button, Operation operation) {
        connect(button, &QPushButton::clicked, this, [this, operation] {
            if (operation_callback_) {
                operation_callback_(operation);
            }
        });
    };
    bind_operation(ui_->btn_add, Operation::ADDITION);
    bind_operation(ui_->btn_subtract, Operation::SUBTRACTION);
    bind_operation(ui_->btn_multiply, Operation::MULTIPLICATION);
    bind_operation(ui_->btn_divide, Operation::DIVISION);
    bind_operation(ui_->btn_power, Operation::POWER);

    const auto bind_control = [this](QPushButton* button, ControlKey key) {
        connect(button, &QPushButton::clicked, this, [this, key] {
            if (control_callback_) {
                control_callback_(key);
            }
        });
    };
    bind_control(ui_->btn_equals, ControlKey::EQUALS);
    bind_control(ui_->btn_clear, ControlKey::CLEAR);
    bind_control(ui_->btn_save_memory, ControlKey::MEM_SAVE);
    bind_control(ui_->btn_read_memory, ControlKey::MEM_LOAD);
    bind_control(ui_->btn_clear_memory, ControlKey::MEM_CLEAR);
    bind_control(ui_->btn_sign, ControlKey::PLUS_MINUS);
    bind_control(ui_->btn_backspace, ControlKey::BACKSPACE);
    bind_control(ui_->tb_extra, ControlKey::EXTRA_KEY);

    connect(ui_->cmb_controller, &QComboBox::currentIndexChanged, this, [this](int index) {
        constexpr std::array types{ControllerType::DOUBLE, ControllerType::FLOAT,
                                   ControllerType::UINT8_T, ControllerType::INT,
                                   ControllerType::INT64_T, ControllerType::SIZE_T,
                                   ControllerType::RATIONAL};
        if (controller_callback_ && index >= 0 && index < static_cast<int>(types.size())) {
            controller_callback_(types[index]);
        }
    });
}

MainWindow::~MainWindow() {
    delete ui_;
}

void MainWindow::SetInputText(const std::string& text) {
    ui_->l_result->setStyleSheet("");
    ui_->l_result->setText(QString::fromStdString(text));
}

void MainWindow::SetErrorText(const std::string& text) {
    ui_->l_result->setStyleSheet("color: red;");
    ui_->l_result->setText(QString::fromStdString(text));
}

void MainWindow::SetFormulaText(const std::string& text) {
    ui_->l_formula->setText(QString::fromStdString(text));
}

void MainWindow::SetMemText(const std::string& text) {
    ui_->l_memory->setText(QString::fromStdString(text));
}

void MainWindow::SetExtraKey(const std::optional<std::string>& key) {
    ui_->tb_extra->setVisible(key.has_value());
    if (key) {
        ui_->tb_extra->setText(QString::fromStdString(*key));
    }
}

void MainWindow::SetDigitKeyCallback(std::function<void(int)> cb) {
    digit_callback_ = std::move(cb);
}

void MainWindow::SetProcessOperationKeyCallback(std::function<void(Operation)> cb) {
    operation_callback_ = std::move(cb);
}

void MainWindow::SetProcessControlKeyCallback(std::function<void(ControlKey)> cb) {
    control_callback_ = std::move(cb);
}

void MainWindow::SetControllerCallback(std::function<void(ControllerType)> cb) {
    controller_callback_ = std::move(cb);
}
