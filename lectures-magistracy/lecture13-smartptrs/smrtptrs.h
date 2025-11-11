#pragma once

#include <iostream>
#include <utility>

using std::forward;

template <typename T> class SHAIIPtr {
    T *ptr_;

public:
    // SHAIIPtr(T *ptr = nullptr) : ptr_(ptr) {} //не выполнено rule of five
    // нетривиально определен деструктор => должно быть нетривиально определены
    // все остальное rule of zero - предоставляем интерфейс к управлению ресурсами
    ~SHAIIPtr() { delete ptr_; }
    T operator*() const { return *ptr_; }
    T *operator->() const { return ptr_; }
    SHAIIPtr(const SHAIIPtr &) = delete; // копирование по умолчанию
    // Проблема двойного владения
    SHAIIPtr &operator=(const SHAIIPtr &) = delete;

    template <typename... Args>
    SHAIIPtr(Args &&...args)
    : ptr_(new T(forward<Args>(args)...)) {
    } // чтобы сделать move если rvalue или copy если lvalue
};
