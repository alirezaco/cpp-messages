#include "thread-pool.hpp"

ThreadPool::ThreadPool(size_t numThreads) : stop(false)
{
  for (size_t i = 0; i < numThreads; ++i)
  {
    workers.emplace_back([this]
                         { this->worker(); });
  }
}

void ThreadPool::worker()
{
  while (!stop)
  {
    std::function<void()> task;
    {
      std::unique_lock<std::mutex> lock(queueMutex);
      condition.wait(lock, [this]
                     { return stop || !tasks.empty(); });

      if (stop && tasks.empty())
        return;

      task = std::move(tasks.front());
      tasks.pop();
    }
    task();
  }
}

ThreadPool::~ThreadPool()
{
  stop = true;
  condition.notify_all();

  for (std::thread &worker : workers)
  {
    if (worker.joinable())
    {
      worker.join();
    }
  }
}

void ThreadPool::enqueue(std::function<void(char *)> task, char *buffer)
{
  // Wrap the task to capture the buffer
  auto wrappedTask = [task, buffer]
  {
    task(buffer);
  };

  // Move the wrapped task into the queue
  std::function<void()> taskToEnqueue = std::move(wrappedTask);

  {
    std::unique_lock<std::mutex> lock(queueMutex);
    tasks.emplace(std::move(taskToEnqueue));
  }
  condition.notify_one();
}