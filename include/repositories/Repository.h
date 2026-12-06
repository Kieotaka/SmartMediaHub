
#ifndef SMART_MEDIA_HUB_REPOSITORY_H
#define SMART_MEDIA_HUB_REPOSITORY_H

#include <vector>
#include <cstddef>
#include <stdexcept>
#include <algorithm>

template <typename T>
class Repository
{
private:
    std::vector<T> items;

public:
    // Добавление объекта
    void add(const T &item)
    {
        items.push_back(item);
    }

    // Удаление объекта по индексу
    bool remove(std::size_t index)
    {
        if (index >= items.size())
        {
            return false;
        }

        items.erase(items.begin() + index);
        return true;
    }

    // Получение объекта по индексу
    T &get(std::size_t index)
    {
        return items.at(index);
    }

    // Константная версия получения объекта
    const T &get(std::size_t index) const
    {
        return items.at(index);
    }

    // Получение всех объектов
    const std::vector<T> &getAll() const
    {
        return items;
    }

    // Поиск объекта по условию
    template <typename Predicate>
    T *find(Predicate predicate)
    {
        auto it = std::find_if(
            items.begin(),
            items.end(),
            predicate);

        if (it == items.end())
        {
            return nullptr;
        }

        return &(*it);
    }

    // Константная версия поиска
    template <typename Predicate>
    const T *find(Predicate predicate) const
    {
        auto it = std::find_if(
            items.begin(),
            items.end(),
            predicate);

        if (it == items.end())
        {
            return nullptr;
        }

        return &(*it);
    }

    // Количество объектов
    std::size_t getCount() const
    {
        return items.size();
    }

    // Проверка пустоты
    bool isEmpty() const
    {
        return items.empty();
    }

    // Очистка хранилища
    void clear()
    {
        items.clear();
    }

    // Перегрузка оператора []
    T &operator[](std::size_t index)
    {
        return items.at(index);
    }

    const T &operator[](std::size_t index) const
    {
        return items.at(index);
    }
};

#endif
