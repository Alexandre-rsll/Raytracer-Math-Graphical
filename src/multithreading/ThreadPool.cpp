/*
** EPITECH PROJECT, 2026
** G-OOP-400-PAR-4-1-raytracer-9
** File description:
** ThreadPool
*/

#include "multithreading/ThreadPool.hpp"

ThreadPool::ThreadPool(size_t numThreads) : _workers(numThreads)
{
    for (size_t i = 0; i < numThreads; i++)
        _threads.emplace_back(&ThreadPool::workerLoop, this, i);
}

ThreadPool::~ThreadPool()
{
    _running = false;
    _sleepCv.notify_all();
    for (auto &t : _threads)
        if (t.joinable()) t.join();
}

void ThreadPool::submit(Task task)
{
    static std::atomic<size_t> next{0};
    size_t id = next.fetch_add(1) % _workers.size();

    {
        std::lock_guard<std::mutex> lock(_workers[id].mtx);
        _workers[id].queue.push_back(std::move(task));
    }
    _pending++;
    _sleepCv.notify_one();
}

void ThreadPool::wait()
{
    std::unique_lock<std::mutex> lock(_doneMtx);
    _doneCv.wait(lock, [this] { return _pending.load() == 0; });
}

bool ThreadPool::popLocal(size_t id, Task &out)
{
    std::lock_guard<std::mutex> lock(_workers[id].mtx);
    if (_workers[id].queue.empty()) return false;
    out = std::move(_workers[id].queue.back());
    _workers[id].queue.pop_back();
    return true;
}

bool ThreadPool::stealTask(size_t id, Task &out)
{
    for (size_t i = 0; i < _workers.size(); i++) {
        if (i == id)
            continue;
        std::lock_guard<std::mutex> lock(_workers[i].mtx);
        if (!_workers[i].queue.empty()) {
            out = std::move(_workers[i].queue.front());
            _workers[i].queue.pop_front();
            return true;
        }
    }
    return false;
}

void ThreadPool::workerLoop(size_t id)
{
    while (_running) {
        Task task;
        if (popLocal(id, task) || stealTask(id, task)) {
            task.render(task.tile);
            if (--_pending == 0)
                _doneCv.notify_all();
        } else {
            std::unique_lock<std::mutex> lock(_sleepMtx);
            _sleepCv.wait_for(lock, std::chrono::milliseconds(5));
        }
    }
}
