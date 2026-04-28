#include "ThreadPool.h"
#include <iostream>

ThreadPool::ThreadPool(size_t threadCount) {
    if (threadCount == 0) {
        threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0) threadCount = 4;  // 保底至少4个线程
    }
    threads_.reserve(threadCount);
}

ThreadPool::~ThreadPool() {
    stop();
}

void ThreadPool::start() {
    if (running_) return;

    running_ = true;
    stopped_ = false;

    for (size_t i = 0; i < threads_.capacity(); ++i) {
        threads_.emplace_back([this] { workerThread(); });
    }

    std::cout << "ThreadPool started with " << threads_.size() << " threads." << std::endl;
}

void ThreadPool::stop() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (stopped_ || !running_) return;
        running_ = false;
    }

    cond_.notify_all();   // 唤醒所有等待的线程

    for (auto& thread : threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    threads_.clear();
    stopped_ = true;
    std::cout << "ThreadPool stopped." << std::endl;
}

void ThreadPool::run(Task task) {
    if (!task || !running_ || stopped_) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        tasks_.push(std::move(task));
    }
    cond_.notify_one();   // 通知一个线程有新任务
}

void ThreadPool::workerThread() {
    while (running_) {
        Task task;

        {
            std::unique_lock<std::mutex> lock(mutex_);

            cond_.wait(lock, [this]() {
                return !running_ || !tasks_.empty();
            });

            if (!running_ && tasks_.empty()) {
                break;
            }

            if (!tasks_.empty()) {
                task = std::move(tasks_.front());
                tasks_.pop();
            }
        }

        // 执行任务（在工作线程中）
        if (task) {
            try {
                task();
            } catch (const std::exception& e) {
                std::cerr << "Exception in thread pool task: " << e.what() << std::endl;
            } catch (...) {
                std::cerr << "Unknown exception in thread pool task" << std::endl;
            }
        }
    }
}