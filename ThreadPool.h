#pragma once

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ThreadPool {
public:
    using Task = std::function<void()>;

    explicit ThreadPool(size_t threadCount = 0);  // 0 表示使用硬件并发数
    ~ThreadPool();

    void start();
    void stop();

    // 提交任务到线程池
    void run(Task task);

    // 获取线程池中线程数量
    size_t threadCount() const { return threads_.size(); }

private:
    void workerThread();   // 每个工作线程执行的函数

    std::vector<std::thread> threads_;
    std::queue<Task> tasks_;

    mutable std::mutex mutex_;
    std::condition_variable cond_;
    std::atomic<bool> running_{false};
    std::atomic<bool> stopped_{false};
};