#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , calculator(Calculator::GetInstance(this))
{
    ui->setupUi(this);
    setFixedSize(352, 681);
    //чтобы поместить виджет истории

    connect(calculator, &Calculator::displayChanged, this, &MainWindow::updateDisplay);
    connect(calculator, &Calculator::historyTextChanged, this, &MainWindow::updateHistory);
    //Подключаем сигнал изменения истории от калькулятора
    // К нашему слоту updateHistory(), который обновит отображение

    QList<QPushButton*> digitButtons = {
        ui->pushButton_3,
        ui->pushButton_9,
        ui->pushButton_21,
        ui->pushButton_4,
        ui->pushButton_10,
        ui->pushButton_22,
        ui->pushButton_5,
        ui->pushButton_11,
        ui->pushButton_23,
        ui->pushButton_12
    };

    for (QPushButton* button : digitButtons) {
        connect(button, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    }

    connect(ui->pushButton_14, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->pushButton_15, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->pushButton_16, &QPushButton::clicked, this, &MainWindow::onOperationClicked);
    connect(ui->pushButton_17, &QPushButton::clicked, this, &MainWindow::onOperationClicked);

    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onUnaryOperationClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onUnaryOperationClicked);
    connect(ui->pushButton_8, &QPushButton::clicked, this, &MainWindow::onUnaryOperationClicked);
    connect(ui->pushButton_20, &QPushButton::clicked, this, &MainWindow::onUnaryOperationClicked);

    connect(ui->pushButton_24, &QPushButton::clicked, this, &MainWindow::onEqualsClicked);
    connect(ui->pushButton_19, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->pushButton_7, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->pushButton_13, &QPushButton::clicked, this, &MainWindow::onBackspaceClicked);
    connect(ui->pushButton_18, &QPushButton::clicked, this, &MainWindow::onDotClicked);
    connect(ui->pushButton_6, &QPushButton::clicked, this, &MainWindow::onToggleSignClicked);

    connect(ui->clearHistoryButton, &QPushButton::clicked, calculator, &Calculator::clearHistory);
    //Подключаем кнопку "Очистить историю" к методу калькулятора
    // При нажатии кнопки будет вызван clearHistory()


    updateDisplay(calculator->display());
    updateHistory();//Вызываем при старте, чтобы отобразить начальное состояние истории

}
// Слот для обновления отображения истории
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateDisplay(const QString& value)
{
    QString html = QString("<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">"
                           "<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">"
                           "p, li { white-space: pre-wrap; }"
                           "hr { height: 1px; border-width: 0; }"
                           "li.unchecked::marker { content: \"\\2610\"; }"
                           "li.checked::marker { content: \"\\2612\"; }"
                           "</style></head><body style=\" font-family:'Segoe UI'; font-size:28px; font-weight:400; font-style:normal;\">"
                           "<p align=\"right\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">"
                           "<span style=\" font-size:28pt;\">%1</span></p></body></html>").arg(value);

    ui->textEdit->setHtml(html);
}

void MainWindow::updateHistory()
{
    QString historyText = calculator->historyText();    // Получаем историю из калькулятора
    // Если история пустая, показываем сообщение
    if (historyText.isEmpty()) {
        historyText = "История вычислений пуста";
    }
    // Устанавливаем текст в QTextBrowser
    ui->historyBrowser->setPlainText(historyText);
}

void MainWindow::onDigitClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (button) {
        calculator->appendDigit(button->text());
    }
}

void MainWindow::onOperationClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (button) {
        calculator->setOperation(button->text());
    }
}

void MainWindow::onUnaryOperationClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (button) {
        QString op;
        if (button == ui->pushButton) op = "%";
        else if (button == ui->pushButton_2) op = "1/x";
        else if (button == ui->pushButton_8) op = "x^2";
        else if (button == ui->pushButton_20) op = "sqrt";

        calculator->applyUnary(op);
    }
}

void MainWindow::onEqualsClicked()
{
    calculator->pressEquals();
}

void MainWindow::onClearClicked()
{
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (button) {
        calculator->clearAll();
    }
}

void MainWindow::onBackspaceClicked()
{
    calculator->backspace();
}

void MainWindow::onDotClicked()
{
    calculator->appendDot();
}

void MainWindow::onToggleSignClicked()
{
    calculator->toggleSign();
}
