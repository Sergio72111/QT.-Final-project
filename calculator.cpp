#include "Calculator.h"
#include <QtMath>
#include <QDebug>

Calculator* Calculator::calculat_ = nullptr;

Calculator* Calculator::GetInstance(QObject *parent)
{
    if(calculat_ == nullptr){
        calculat_ = new Calculator(parent);
    }
    return calculat_;
}


Calculator::Calculator(QObject *parent)
    : QObject(parent)
    , displayString("0")
    , firstNumber(0)
    , waitingForSecond(false)
    , Calculated(false)
    , currentExpression("")
{
    historyManager = History::GetInstance(this);//Получаем единственный экземпляр History
        // "this" передается как родитель для управления памятью
    connect(historyManager, &History::historyChanged, this, &Calculator::historyTextChanged);//Подключаем сигнал от historyManager к нашему сигналу
    // Когда история меняется (добавляется или очищается запись),
    // historyManager испускает historyChanged(),
    // а калькулятор в ответ испускает historyTextChanged(),
    // что заставит UI обновиться
}

QString Calculator::display() const
{
    return displayString;
}

void Calculator::setDisplay(const QString &value)
{
    if (displayString != value)
    {
        displayString = value;
        emit displayChanged(displayString);
    }
}

QString Calculator::historyText() const
{
    return historyManager->entries().join("\n");
}
// Метод добавления записи в историю
void Calculator::addToHistory(const QString &expression, const QString &result)
// Формируем красивую запись: "выражение = результат"
{
    QString entry = QString("%1 = %2").arg(expression, result);
    // Передаем сформированную запись в historyManager
    historyManager->addEntry(entry);
}

void Calculator::clearAll()
{
    displayString = "0";
    firstNumber = 0;
    pendingOp.clear();
    waitingForSecond = false;
    Calculated = false;
    currentExpression = "";
    emit displayChanged(displayString);
}

void Calculator::backspace()
{
    if (Calculated)
    {
        clearAll();
        return;
    }

    if (displayString.length() <= 1 || displayString == "-")
        displayString = "0";
    else
        displayString.chop(1);

    emit displayChanged(displayString);
}

void Calculator::appendDigit(QString digit)
{
    if (Calculated)
    {
        displayString = "0";
        pendingOp.clear();
        currentExpression = "";
        Calculated = false;
    }

    if (waitingForSecond)
    {
        displayString = "0";
        waitingForSecond = false;
        currentExpression = QString("%1 %2 ").arg(QString::number(firstNumber), pendingOp);
    }

    if (displayString == "0" && digit != "0")
        displayString = digit;
    else if (displayString != "0")
        displayString += digit;

    emit displayChanged(displayString);
}

void Calculator::appendDot()
{
    if (Calculated)
    {
        displayString = "0";
        pendingOp.clear();
        currentExpression = "";
        Calculated = false;
    }

    if (waitingForSecond)
    {
        displayString = "0";
        waitingForSecond = false;
        currentExpression = QString("%1 %2 ").arg(QString::number(firstNumber), pendingOp);
    }

    if (!displayString.contains("."))
    {
        if (displayString == "0")
            displayString = "0.";
        else
            displayString += ".";
    }

    emit displayChanged(displayString);
}

void Calculator::toggleSign()
{
    if (displayString == "0") return;

    if (displayString.startsWith("-"))
        displayString.remove(0, 1);
    else
        displayString.prepend("-");

    emit displayChanged(displayString);
}

QString Calculator::computeBinary(double a, const QString &op, double b)
{
    if (op == "+") return QString::number(a + b);
    if (op == "-") return QString::number(a - b);
    if (op == "*") return QString::number(a * b);
    if (op == "/")
    {
        if (b == 0)
            return "Error";
        return QString::number(a / b);
    }
    return "Error";
}

void Calculator::setOperation(QString op)
{
    if (!pendingOp.isEmpty() && !waitingForSecond && !Calculated)
    {
        double result = computeBinary(firstNumber, pendingOp, displayString.toDouble()).toDouble();
        displayString = QString::number(result);
        emit displayChanged(displayString);
        firstNumber = result;
        pendingOp = op;
        waitingForSecond = true;
        Calculated = false;
        currentExpression = QString("%1 %2 ").arg(QString::number(firstNumber), pendingOp);
        return;
    }

    firstNumber = displayString.toDouble();
    pendingOp = op;
    waitingForSecond = true;
    Calculated = false;
    currentExpression = QString("%1 %2 ").arg(QString::number(firstNumber), pendingOp);
}

void Calculator::pressEquals()
{
    if (pendingOp.isEmpty())
        return;

    QString result = computeBinary(firstNumber, pendingOp, displayString.toDouble());
    // В методе pressEquals() (когда нажимаем "="):
    if (result != "Error") {
        // Формируем полное выражение из первого числа, операции и второго числа
        // Пример: "2 + 2" или "10 / 5"
        QString expression = QString("%1 %2 %3").arg(QString::number(firstNumber), pendingOp, displayString);
        // Добавляем выражение и результат в историю
        addToHistory(expression, result);
    }

    displayString = result;
    emit displayChanged(displayString);

    pendingOp.clear();
    waitingForSecond = false;
    Calculated = true;
    currentExpression = "";
}

void Calculator::applyUnary(QString op)
{
    double x = displayString.toDouble();
    QString result = "Error";
    QString operationSymbol;

    if (op == "%") {
        result = QString::number(x / 100.0);
        operationSymbol = "%";
    }
    else if (op == "1/x") {
        if (x == 0) {
            result = "Error";
        } else {
            result = QString::number(1.0 / x);
            operationSymbol = "1/";
        }
    }
    else if (op == "x^2") {
        result = QString::number(x * x);
        operationSymbol = "²";
    }
    else if (op == "sqrt") {
        if (x < 0) {
            result = "Error";
        } else {
            result = QString::number(qSqrt(x));
            operationSymbol = "√";
        }
    }
    // В методе applyUnary() (для унарных операций вроде √, ², %):
    if (result != "Error") {
        QString expression;
        if (op == "sqrt") {
            // Для корня: √(число)
            expression = QString("%1(%2)").arg(operationSymbol, QString::number(x));
        } else {
            // Для других операций: символ + число
            // Примеры: %50, ²5, 1/4
            expression = QString("%1%2").arg(operationSymbol, QString::number(x));
        }
        // Добавляем в историю
        addToHistory(expression, result);
    }

    displayString = result;
    emit displayChanged(displayString);
}
// Метод очистки истории (вызывается при нажатии кнопки)
void Calculator::clearHistory()
{
    // Просто делегируем очистку historyManager
    historyManager->clearHistory();
}
