#include <iostream>
#include "Loop.h"

static void print_int(const int& v)
{
    std::cout << v << " ";
}

static void count_inc(size_t &cnt, const int&)
{
    ++cnt;
}

int* read_reverse_array(size_t n)
{
    int* arr = nullptr;
    if (n == 0) return nullptr;
    arr = new int[n];
    for (size_t i = 0; i < n; ++i) {
        if (!(std::cin >> arr[n - i - 1])) {
            delete[] arr;
            return nullptr;
        }
    }
    return arr;
}

void dump(const char* msg, Blist<int>* h)
{
    std::cout << msg;
    traverse(print_int, h, h);
    std::cout << "\n";
}

size_t count_nodes(Blist<int>* h)
{
    size_t cnt = 0;
    auto counter = [&cnt](const int& v) { count_inc(cnt, v); };
    traverse(counter, h, h);
    return cnt;
}


int main()
{
    size_t size = 0;
    Blist<int>* list = nullptr;
    int* arr = nullptr;
    if (!(std::cin >> size))
        return 1;

    arr = read_reverse_array(size);
    if (size && !arr) {
        std::cerr << "input error\n";
        return 3;
    }

    try {
        list = convert(arr, size);
    } catch (...) {
        std::cerr << "conversion failed\n";
        delete[] arr;
        return 2;
    }

    dump("Список: ", list);
    std::cout << "Кол-во элементов: " << count_nodes(list) << "\n";

    list = add(list, 0);
    list = add(list, 7);
    dump("после add(): ", list);

    
    insert(list->next, 3);
    dump("после insert(): ", list);

    list = cut(list);
    dump("после cut(): ", list);

    erase(list->next->next);
    dump("после erase(): ", list);

    list = clear(list, list);
    delete[] arr;

    return 0;
}
