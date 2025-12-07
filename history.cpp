#include "history.h"

// Инициализируем статический указатель значением nullptr
// Это означает, что экземпляр еще не создан
History* History::instance_ = nullptr;

// Метод получения единственного экземпляра класса
History* History::GetInstance(QObject *parent)
{
    // Проверяем, был ли уже создан экземпляр
    if (instance_ == nullptr) {
        // Если нет - создаем новый экземпляр
        instance_ = new History(parent);
    }
    // Возвращаем существующий или только что созданный экземпляр
    return instance_;
}

// Приватный конструктор
History::History(QObject *parent)
    : QObject(parent)  // Вызываем конструктор базового класса QObject
{
    // Здесь historyEntries инициализируется пустым списком автоматически
}

// Возвращает копию списка записей истории
QStringList History::entries() const
{
    return historyEntries;
}

// Добавляет новую запись в историю
void History::addEntry(const QString &entry)
{
    // Добавляем запись в НАЧАЛО списка (prepend)
    // Это нужно, чтобы новые вычисления показывались сверху
    historyEntries.prepend(entry);

    // Ограничиваем историю 20 записями
    if (historyEntries.size() > 20) {
        // Удаляем самую старую запись (последнюю в списке)
        historyEntries.removeLast();
    }

    // Испускаем сигнал, что история изменилась
    // UI автоматически обновится благодаря этому сигналу
    emit historyChanged();
}

// Очищает всю историю
void History::clearHistory()
{
    // Удаляем все записи из списка
    historyEntries.clear();

    // Испускаем сигнал об изменении
    emit historyChanged();
}
