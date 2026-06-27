#ifndef SHARED_BALLOON_QUEUE_HPP
#define SHARED_BALLOON_QUEUE_HPP

#include <queue>
#include <memory>
#include <mutex>
#include <condition_variable>
#include "ballon.hpp"

class SharedBalloonQueue {
public:
    void push(std::shared_ptr<Balloon> balloon) {
        std::lock_guard<std::mutex> lock(mtx_);
        queue_.push(balloon);
        cv_.notify_one();
    }

    std::shared_ptr<Balloon> pop() {
        std::unique_lock<std::mutex> lock(mtx_);
        cv_.wait(lock, [this]() { return !queue_.empty(); });
        auto b = queue_.front();
        queue_.pop();
        return b;
    }

    bool empty() {
        std::lock_guard<std::mutex> lock(mtx_);
        return queue_.empty();
    }

private:
    std::queue<std::shared_ptr<Balloon>> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
};

#endif
