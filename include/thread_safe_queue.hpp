#ifndef SENSOR_PIPELINE_THREAD_SAFE_QUEUE_HPP
#define SENSOR_PIPELINE_THREAD_SAFE_QUEUE_HPP

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <atomic>

template<typename T>
class ThreadSafeQueue {
public:
    void push(T item)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(item));
        cv_.notify_one();
    }

    [[nodiscard]] std::optional<T> wait_and_pop(std::atomic<bool>& stop_flag, int timeout_ms = 100)
    {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait_for(lock, std::chrono::milliseconds(timeout_ms), [this, &stop_flag]{
            return !queue_.empty() || stop_flag.load();
        });
        if (queue_.empty()) return std::nullopt;
        T item = std::move(queue_.front());
        queue_.pop();
        return item;
    }

    [[nodiscard]] std::optional<T> try_pop()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if(queue_.empty()) return std::nullopt;
        T item = std::move(queue_.front());
        queue_.pop();
        return item;
    }

    [[nodiscard]] size_t size() const{
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
};

#endif //SENSOR_PIPELINE_THREAD_SAFE_QUEUE_HPP
