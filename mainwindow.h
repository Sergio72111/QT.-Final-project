#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "calculator.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDigitClicked();
    void onOperationClicked();
    void onUnaryOperationClicked();
    void onEqualsClicked();
    void onClearClicked();
    void onBackspaceClicked();
    void onDotClicked();
    void onToggleSignClicked();
    void updateDisplay(const QString& value);
    void updateHistory();

private:
    Ui::MainWindow *ui;
    Calculator* calculator;
};
#endif // MAINWINDOW_H
