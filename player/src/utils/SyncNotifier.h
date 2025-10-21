#pragma once

#include <mutex>
#include <condition_variable>

namespace av {

class SyncNotifier {
public:
    SyncNotifier() = default;
    ~SyncNotifier() = default;

    void Notify();
    bool Wait(int timeout = -1); // ms
private:
    void Reset();
private:
    std::mutex m_mutex;
    std::condition_variable m_cond;
    std::atomic<bool> m_triggered{false};
};


}
