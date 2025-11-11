#include <iostream>

#define shared_ptr std::shared_ptr

struct Node : enable_shared_from_this<Node> {
    shared_ptr<Node> getspn() { return shared_from_this(); }

    template <typename... T> static shared_ptr<Node> create(T &&...t) {
        return shared_ptr<Node>(new Node(forward<T>(t)...));
    }

private:
    some_ptr control_block_pointer;
    Node(node args);
};





///////////////

template <typename T> class dumb_ptr {
    T *ptr_;

public:
    dumb_ptr(T *ptr = nullptr) : ptr_(ptr) {}
    ~dumb_ptr() { delete ptr_; }
    T operator*() const { return *ptr_; }
    T *operator->() const { return ptr_; }
};

// есть проблема
// компилятор сгенерировал
template <typename T> class dumb_ptr {
    T *ptr_;

public:
    dumb_ptr(T *ptr = nullptr) : ptr_(ptr) {} // не выполнено rule of five
    // нетривиально определен деструктор => должно быть нетривиально определены
    // все остальное rule of zero - предоставляем интерфейс к управлению ресурсами
    ~dumb_ptr() { delete ptr_; }
    T operator*() const { return *ptr_; }
    T *operator->() const { return ptr_; }
    dumb_ptr(const dumb_ptr &) = default; // копирование по умолчанию
    // Проблема двойного владения
    dumb_ptr &operator=(const dumb_ptr &) = default;
};

// самый простой вариант
// scoped pointer или boost::scoped_ptr

template <typename T> class SHAIIPtr {

    SHAIIPtr(const SHAIIPtr &) = delete; // запрещаем конструктор копирования
    SHAIIPtr &
    operator=(const SHAIIPtr &) = delete; // запрещаем оператор присваивания
};

// можно сделать с помощью пробрасывания

scoped_ptr<MyRes> res(new MyRes(x, y));
scoped_ptr<MyRes> res(x, y);

template <typename T> class scoped_ptr {
    // тут все то же самое
    template <typename... Args>
    scoped_ptr(Args &&...args) : ptr_(new T(forward<Args>(args)...)) {}
};

// проблема - нет выхода ресурса из скоупа
// сделаем выход:

template <typename T> class auto_ptr {
    T *ptr_;

public:
    auto_ptr(T *ptr = nullptr) : ptr_(ptr) {}
    ~auto_ptr() { delete ptr_; }
    auto_ptr(auto_ptr &rhs) : ptr_(rhs.ptr_) { rhs.ptr_ = nullptr; }
    // проблема: делаем копирование! не перемещение!
    auto_ptr &operator=(auto_ptr rhs) {
        swap(*this, rhs);
        return *this;
    }
    T operator*() const { return *ptr_; }
};

// проблема - слишком тихое копирование

template <typename T> class Brittle {
    T working_, reserve;

public:
    Brittle(T val) : working_(val), reserve(working_) {}
    // работа с working
};

// что будет если:
Brittle<auto_ptr<int>> b(auto_ptr<int>(new int(42))); // Ouch!

// такой brittle - любой stl контейнер

// идиома COAP - container of auto-ptr - зло

// до 2011 года - умные указатели = зло
// их можно было использовать или внутри скоупа или он портит код

// в 2011 появилась move-семантика
