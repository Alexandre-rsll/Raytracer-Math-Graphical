/*
** EPITECH PROJECT, 2026
** G-OOP-400-PAR-4-1-raytracer-9
** File description:
** ThreadPool
*/

#pragma once

#include <vector>
#include <deque>
#include <thread>
#include <mutex>
#include <atomic>
#include <functional>
#include <condition_variable>
#include "Tile.hpp"

struct Task {
    Tile tile;
};

class ThreadPool {
public:
    explicit ThreadPool(size_t numThreads = std::thread::hardware_concurrency());
    ~ThreadPool();

    void submit(Task task);
    void wait();

private:
    struct Worker {
        std::deque<Task> queue;
        std::mutex mtx;
    };

    std::vector<Worker> _workers;
    std::vector<std::thread> _threads;
    std::atomic<bool> _running{true};
    std::atomic<int> _pending{0};
    std::mutex _sleepMtx;
    std::condition_variable _sleepCv;
    std::mutex _doneMtx;
    std::condition_variable _doneCv;

    bool popLocal(size_t id, Task &out);
    bool stealTask(size_t id, Task &out);
    void workerLoop(size_t id);
};
