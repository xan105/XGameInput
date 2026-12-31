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

#include <mutex>
#include <condition_variable>
#include <chrono>

class Event
{
    private:
        std::mutex m_mutex;
        std::condition_variable m_cv;
        bool m_signaled = false;
    public:
        void Set();
        void Reset();
        bool Wait();
        bool Wait(unsigned int timeout_ms);
};