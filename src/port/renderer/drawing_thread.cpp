#include "renderer/drawing_thread.h"

void DrawingThread::start()
{
    if (!thread_.joinable()) {
        thread_ = std::thread([this] { serve(); });
    }
}

void DrawingThread::stop()
{
    if (!thread_.joinable()) {
        return;
    }
    {
        std::lock_guard lock(mutex_);
        stopping_ = true;
    }
    wake_.notify_one();
    thread_.join();
    stopping_ = false;
}

void DrawingThread::post(std::function<void()> task)
{
    if (!outside()) {
        task();
        return;
    }
    {
        std::lock_guard lock(mutex_);
        tasks_.push_back(std::move(task));
    }
    wake_.notify_one();
}

void DrawingThread::wait()
{
    if (!outside()) {
        return;
    }
    std::unique_lock lock(mutex_);
    idle_.wait(lock, [this] { return tasks_.empty() && !busy_; });
}

double DrawingThread::take_busy_ms()
{
    const auto now = std::chrono::steady_clock::now();
    const double ms = std::chrono::duration<double, std::milli>(busy_time_ + (now - counted_until_)).count();
    busy_time_ = {};
    counted_until_ = now;
    return ms;
}

void DrawingThread::serve()
{
    std::unique_lock lock(mutex_);
    for (;;) {
        wake_.wait(lock, [this] { return stopping_ || !tasks_.empty(); });
        if (tasks_.empty()) {
            return;
        }
        std::function<void()> task = std::move(tasks_.front());
        tasks_.pop_front();
        busy_ = true;
        lock.unlock();
        counted_until_ = std::chrono::steady_clock::now();
        task();
        task = nullptr;  // what it holds goes before the thread counts as idle
        busy_time_ += std::chrono::steady_clock::now() - counted_until_;
        lock.lock();
        busy_ = false;
        if (tasks_.empty()) {
            idle_.notify_all();
        }
    }
}
