#include "ThreadPool/ThreadPool.hpp"

Parallel::ThreadPool::ThreadPool(size_t n_workers) {
  for (int i = 1; i <= n_workers; i++) {
    threads.emplace_back(&ThreadPool::execute, this);
  }
}

void Parallel::ThreadPool::enqueue_task(Parallel::Task t) {
  {
    std::unique_lock<std::mutex> lock(queue_mutex);
    queue.emplace(std::move(t));
  }
  condition.notify_one();
}

void Parallel::ThreadPool::execute() {
  while (true) {
    Task task;
    {
      std::unique_lock<std::mutex> lock(queue_mutex);
      condition.wait(lock, [this] {
        return stop || !queue.empty();
      });

      if (stop && queue.empty()) return;

      task = std::move(queue.front());
      queue.pop();
    }
    task();
  }
}

Parallel::ThreadPool::~ThreadPool() {
  {
    std::unique_lock<std::mutex> lock(queue_mutex);
    stop = true;
  }
  condition.notify_all();
  for (std::thread &thread : threads) {
    if (thread.joinable()) thread.join();
  }
}