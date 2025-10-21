#include "SyncNotifier.h"

namespace av {

void SyncNotifier::Notify() {
    std::unique_lock<std::mutex> lock(m_mutex);
    m_triggered = true;
    m_cond.notify_all();
}

bool SyncNotifier::Wait(const int timeout) {
    std::unique_lock<std::mutex> lock(m_mutex);
    if (!m_triggered) {
        if (timeout < 0) {
            m_cond.wait(lock, [this]() -> bool {
                return m_triggered.load();
            });
        } else {
            const bool res = !m_cond.wait_for(lock, std::chrono::milliseconds(timeout), [this]() -> bool {
                return m_triggered.load();
            });
            if (!res) {
                return false;
            }
        }
    }
    Reset();
    return true;
}

void SyncNotifier::Reset() {
    m_triggered = false;
}

}