#ifndef THREAD_POOL_HPP
#define THREAD_POOL_HPP

#include <thread>
#include <vector>
#include <queue>
  
namespace Parallel {

  typedef std::function<void(void)> Task;

  class ThreadPool {
  private:
    std::queue<Task> queue;
    std::vector<std::thread> threads;
    std::mutex queue_mutex;
    std::condition_variable condition;
    std::atomic<bool> stop;
    
    void execute();
  public:
    ThreadPool(size_t n_workers);

    void enqueue_task(Task t);

    ~ThreadPool();
  };
}
#endif