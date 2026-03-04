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
    Blist<T>* newh = new Blist<T>{d, h, h->prev};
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
        delete h;
        return nullptr;
    }
    Blist<T>* subh = h->next;
    h->prev->next = subh;
    subh->prev = h->prev;
    delete h;
    return subh;
}

template <class T>
Blist<T>* erase(Blist<T>* n) noexcept
{
    if (!n) return nullptr;
    if (n->next == n) {
        return nullptr;
    }
    return cut(n->next);
}

template <class T>
Blist<T>* clear(Blist<T>* b, Blist<T>* e) noexcept
{
    if (!b) return nullptr;
    if (b == e) {
        if (b->next == b) {
            delete b;
            return nullptr;
        }
        Blist<T>* last = b->prev;
        last->next = nullptr;
        Blist<T>* cur = b;
        while (cur) {
            Blist<T>* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
        return nullptr;
    }

    Blist<T>* bef = b->prev;
    while (b != e) {
        Blist<T>* tmp = b->next;
        delete b;
        b = tmp;
    }
    if (bef && b) {
        bef->next = b;
        b->prev = bef;
    }
    return b;
}

template <class T, class F>
F traverse(F f, Blist<T>* b, Blist<T>* e)
{
    if (!b) return f;

    if (b == e) {
        Blist<T>* start = b;
        for (; ; b = b->next) {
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

template <class T>
Blist<T>* convert(const T* arr, size_t size)
{
    if (!arr || size == 0) {
        return nullptr;
    }

    Blist<T>* head = nullptr;
    try {
        head = create(arr[0]);
        for (size_t i = 1; i < size; ++i) {
            head = add(head, arr[i]);
        }
        return head;
    }
    catch (...) {
        clear(head, head);
        throw;
    }
}

#endif
