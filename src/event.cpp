/*
Copyright (c) Anthony Beaumont
This source code is licensed under the GNU LESSER GENERAL PUBLIC LICENSE Version 3
found in the LICENSE file in the root directory of this source tree.

XGameInput source: https://github.com/xan105/XGameInput.git
Mirror: https://download.xan105.com/XGameInput/Source%20code.zip

Credits:
--------
This file is based upon the original source code of
[InputFusion](https://github.com/xan105/InputFusion)
distributed under the GNU LESSER GENERAL PUBLIC LICENSE Version 3.
*/

#include "event.h"

void Event::Set(){
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_signaled = true;
    }
    m_cv.notify_all();
}

void Event::Reset(){
    std::lock_guard<std::mutex> lock(m_mutex);
    m_signaled = false;
}

bool Event::Wait(){
    std::unique_lock<std::mutex> lock(m_mutex);

    m_cv.wait(lock, [this] {
        return m_signaled;
    });

    return true;
}

bool Event::Wait(unsigned int timeout_ms){
    std::unique_lock<std::mutex> lock(m_mutex);

    return m_cv.wait_for(
        lock,
        std::chrono::milliseconds(timeout_ms),
        [this] {
            return m_signaled;
        }
    );
}