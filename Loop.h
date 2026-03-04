#ifndef LOOP_H
#define LOOP_H

#include <cstddef>

template <class T>
struct Blist {
    T data;
    Blist<T>* next;
    Blist<T>* prev;
};

template <class T>
Blist<T>* create(const T& d)
{
    // Выделение памяти и вызов конструктора
    Blist<T>* h = new Blist<T>{d, nullptr, nullptr}; 
    h->next = h;
    h->prev = h;
    return h;
}

template <class T>
Blist<T>* add(Blist<T>* h, const T& d)
{
    if (!h) {
        return create(d);
    }
    // Выделение памяти и вызов конструктора
    Blist<T>* newh = new Blist<T>{d, h, h->prev};
    
    // Оператор копирующего присваивания (обновляем связь следующего узла с новым)
    h->prev->next = newh;
    h->prev = newh;
    return newh;
}

template <class T>
Blist<T>* insert(Blist<T>* n, const T& d)
{
    if (!n) return nullptr;
    return add(n->next, d);
}

template <class T>
Blist<T>* cut(Blist<T>* h) noexcept
{
    if (!h) return nullptr;
    if (h->next == h) {
        // Вызов деструктора
        delete h;
        return nullptr;
    }
    Blist<T>* subh = h->next;
    
    // Оператор копирующего присваивания (обновляем связь следующего узла с новым)
    h->prev->next = subh;
    subh->prev = h->prev;
    
    // Вызов деструктора
    delete h;
    return subh;
}


template <class T, class F>
F traverse(F f, Blist<T>* b, Blist<T>* e)
{
    if (!b) return f;

    if (b == e) {
        Blist<T>* start = b;
        for (; ; b = b->next) {
            // Использование функционального объекта
            f(b->data); 
            if (b->next == start) break;
        }
        return f;
    }

    for (; b != e; b = b->next) {
        f(b->data);
    }
    return f;
}

#endif