#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QObject>
#include "history.h"

class Calculator : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString display READ display WRITE setDisplay NOTIFY displayChanged)
    Q_PROPERTY(QString historyText READ historyText NOTIFY historyTextChanged)// historyText() - метод для чтения истории // historyTextChanged() - сигнал при изменении истории

public:
    static Calculator* GetInstance(QObject *parent = nullptr);
    Calculator(Calculator &other) = delete;
    void operator=(const Calculator &) = delete;

    QString display() const;
    void setDisplay(const QString &value);
    QString historyText() const;// Новый геттер Метод, который возвращает историю в виде одной строки

signals:
    void displayChanged(QString value);
    void historyTextChanged();// Новый сигнал Сигнал, который испускается когда меняется история

public slots:
    void clearAll();
    void backspace();
    void appendDigit(QString digit);
    void appendDot();
    void toggleSign();
    void setOperation(QString op);
    void pressEquals();
    void applyUnary(QString op);
    void clearHistory();

private:
    explicit Calculator(QObject *parent = nullptr);
    static Calculator* calculat_;

    QString displayString;
    double firstNumber;
    QString pendingOp;
    bool waitingForSecond;
    bool Calculated;

    History* historyManager;// Новый указатель на менеджер истории
    QString currentExpression;// Новая переменная для текущего выражения

    QString computeBinary(double a, const QString &op, double b);
    void addToHistory(const QString &expression, const QString &result);// Новый метод Вспомогательный метод для добавления выражения в историю
    // Принимает выражение (например "2 + 2") и результат ("4")
    // Формирует запись вида "2 + 2 = 4" и передает в historyManager
};

#endif // CALCULATOR_H
