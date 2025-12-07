#ifndef HISTORY_H
#define HISTORY_H

#include <QObject>
#include <QStringList>

class History : public QObject
{
    Q_OBJECT
    // Это свойство Qt, которое позволяет привязывать данные к UI
    Q_PROPERTY(QStringList entries READ entries NOTIFY historyChanged)

public:
    // Метод для получения единственного экземпляра класса (паттерн Singleton)
    static History* GetInstance(QObject *parent = nullptr);

    // Запрещаем копирование и присваивание для защиты Singleton
    History(History &other) = delete;
    void operator=(const History &) = delete;

    // Геттер для получения списка записей истории
    QStringList entries() const;

    void addEntry(const QString &entry);

    void clearHistory();

signals:
    // Сигнал, который испускается при изменении истории
    // (добавлении или удалении записей)
    void historyChanged();

private:
    // Приватный конструктор - нельзя создать экземпляр напрямую
    explicit History(QObject *parent = nullptr);

    // Статический указатель на единственный экземпляр класса
    static History* instance_;

    // Список строк, который хранит все записи истории
    // Например: ["2 + 2 = 4", "√(9) = 3", "1/2 = 0.5"]
    QStringList historyEntries;
};

#endif // HISTORY_H
