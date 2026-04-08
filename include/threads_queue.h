#ifndef LAB8_UNICODE_THREADS_QUEUE_H
#define LAB8_UNICODE_THREADS_QUEUE_H

#include <mutex>
#include <stdexcept>
#include <deque>
#include <condition_variable>

// mini documentation
// this thread_queue has next features:
// 1. enque for both rvalue and lvalue;
// 2. deque returns bool to know whether we are trying to pop item from already closed queue;
// deque puts its result in lvalue from arguments;
// 3. method close is used as poison pill when we stop working with the queue
// so threads can be joined afterward and not idle;
// 4. queue also has capacity and two cv used for different purposes;
// when calling constructor you should pass the capacity (max size) of the queue.

template <typename T>
class ThreadsQueue {
private:
    std::deque<T> tasks;
    std::mutex mtx;
    std::condition_variable cv_not_empty;
    std::condition_variable cv_not_full;
    std::size_t capacity;
    bool queue_closed = false;
    bool input_closed = false;
    size_t active_mergers = 0;

public:
    explicit ThreadsQueue(std::size_t cap) : capacity(cap) {}

    void enque(const T& value) {
        std::unique_lock lock(mtx);

        cv_not_full.wait(lock, [&]() {
            return tasks.size() < capacity || queue_closed;
        });

        if (queue_closed) {
            throw std::runtime_error("Enqueue to closed queue");
        }

        tasks.push_back(value);
        cv_not_empty.notify_one();
    }

    void enque(T&& value) {
        std::unique_lock lock(mtx);

        cv_not_full.wait(lock, [&]() {
            return tasks.size() < capacity || queue_closed;
        });

        if (queue_closed) {
            throw std::runtime_error("Enqueue to closed queue");
        }

        tasks.push_back(std::move(value));
        cv_not_empty.notify_one();
    }

    bool deque(T& out) {
        std::unique_lock<std::mutex> lock(mtx);

        cv_not_empty.wait(lock, [&]() {
            return !tasks.empty() || queue_closed;
        });

        if (tasks.empty()) {
            return false;
        }

        out = std::move(tasks.front());
        tasks.pop_front();

        cv_not_full.notify_one();
        return true;
    }

    void close() {
        std::lock_guard lock(mtx);
        queue_closed = true;
        cv_not_empty.notify_all();
        cv_not_full.notify_all();
    }

    void enque_back(T&& value){
        std::unique_lock lock(mtx);

        cv_not_full.wait(lock, [&]() {
            return tasks.size() < capacity || queue_closed;
        });

        if (queue_closed) {
            throw std::runtime_error("Enqueue to closed queue");
        }
        --active_mergers;
        tasks.push_back(std::move(value));
        cv_not_empty.notify_all();
    }

    bool deque_two_for_merge(T& first, T& second){
        std::unique_lock<std::mutex> lock(mtx);

        cv_not_empty.wait(lock, [&] {
            return tasks.size() >= 2 ||
                   (input_closed && tasks.size() + active_mergers < 2);
        });

        if (tasks.size() < 2) {
            return false;
        }

        first = std::move(tasks.front());
        tasks.pop_front();

        second = std::move(tasks.front());
        tasks.pop_front();

        ++active_mergers;
        cv_not_full.notify_all();
        return true;
    }

    void close_input() {
        std::lock_guard lock(mtx);
        input_closed = true;
        cv_not_empty.notify_all();
        cv_not_full.notify_all();
    }

    bool try_deque_final(T& out) {
        std::unique_lock<std::mutex> lock(mtx);

        if (tasks.empty()) {
            return false;
        }

        out = std::move(tasks.front());
        tasks.pop_front();

        return true;
    }
};

#endif //LAB8_UNICODE_THREADS_QUEUE_H
