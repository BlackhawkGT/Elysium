#pragma once
// The renderer's own thread. What the game hands it runs there in order while the game goes on with the next
// frame.
#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>

class DrawingThread {
public:
    DrawingThread() = default;
    DrawingThread(const DrawingThread&) = delete;
    DrawingThread& operator=(const DrawingThread&) = delete;
    ~DrawingThread() { stop(); }

    void start();
    // Runs what is left, then ends the thread; work handed over after that runs at once
    void stop();
    // True when called from another thread while this one runs
    bool outside() const { return thread_.joinable() && std::this_thread::get_id() != thread_.get_id(); }
    // Runs `task` after everything handed over before it; at once when not called from outside
    void post(std::function<void()> task);
    // Returns once everything handed over has run
    void wait();
    // How long the thread's work took since the last call, in milliseconds, counting work still running. Called on
    // the thread itself.
    double take_busy_ms();

private:
    void serve();

    std::thread thread_;
    std::mutex mutex_;
    std::condition_variable wake_, idle_;
    std::deque<std::function<void()>> tasks_;
    bool busy_ = false;
    bool stopping_ = false;
    std::chrono::steady_clock::duration busy_time_{};
    std::chrono::steady_clock::time_point counted_until_;  // where the running work's time is counted from
};
