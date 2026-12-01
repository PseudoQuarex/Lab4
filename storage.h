#pragma once
// Собственный контейнер из Л.Р.3: динамический массив указателей.
// Снаружи ведёт себя как массив (count / get / add / removeAt),
// внутри данные хранятся в приватном массиве. Контейнер владеет объектами.

template <typename T>
class Storage
{
public:
    Storage() = default;
    ~Storage() { clear(); }

    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

    int count() const { return m_count; }

    T* get(int index) const { return m_items[index]; }

    void add(T* object)
    {
        if (m_count == m_capacity)
            grow();
        m_items[m_count++] = object;
    }

    // Удаляет объект из контейнера и уничтожает его
    void removeAt(int index)
    {
        delete m_items[index];
        for (int i = index; i < m_count - 1; ++i)
            m_items[i] = m_items[i + 1];
        --m_count;
    }

    void clear()
    {
        for (int i = 0; i < m_count; ++i)
            delete m_items[i];
        delete[] m_items;
        m_items = nullptr;
        m_count = 0;
        m_capacity = 0;
    }

private:
    void grow()
    {
        const int newCapacity = (m_capacity == 0) ? 8 : m_capacity * 2;
        T** newItems = new T*[newCapacity];
        for (int i = 0; i < m_count; ++i)
            newItems[i] = m_items[i];
        delete[] m_items;
        m_items = newItems;
        m_capacity = newCapacity;
    }

    T** m_items = nullptr;
    int m_count = 0;
    int m_capacity = 0;
};
