#pragma once
#include <cxxabi.h>

#include <list>
#include <mutex>
#include <string>

#include "log_manager.h"
namespace carm {
class iDebugger {
public:
    virtual ~iDebugger(){
            // minfo("iDebugger destory, index %d", index_);
    };
    virtual void setDebug(bool flag) { on_debug_ = flag; }
    virtual bool onDebug() { return on_debug_; }
    // private:
    bool on_debug_ = false;
    int index_ = 0;
};

class DebugManager {
private:
    std::mutex data_mutex;
    std::list<iDebugger*> debug_listeners;
    bool on_debug_ = false;
    bool debug_change_flag_ = false;
    int index = 0;
    int reset_count_ = 0;

public:
    DebugManager() {}
    ~DebugManager() {}

    static DebugManager& getInstance() {
        static DebugManager d;
        return d;
    }
    void attachListener(iDebugger* l) {
        char* n = abi::__cxa_demangle(typeid(*l).name(), nullptr, nullptr, nullptr);
        std::string nameStr(n);
        free(n);
        // minfo("attach a debug listener, name %s", nameStr.c_str());
        std::lock_guard<std::mutex> lock(data_mutex);
        l->index_ = index;
        debug_listeners.push_back(l);
        // minfo("attach a debug listener, index %d, total listeners size %d", index,
        // debug_listeners.size());
        index++;
        if (on_debug_) l->setDebug(on_debug_);
    }
    void releaseListener(iDebugger* l) {
        std::lock_guard<std::mutex> lock(data_mutex);
        // minfo("remove debug listener, index %d, total listeners size %d", l->index_,
        // debug_listeners.size() - 1);
        debug_listeners.remove(l);
        // index--;
    }
    void setDebug(bool flag) {
        if (on_debug_ != flag) {
            debug_change_flag_ = true;
            if (on_debug_) reset_count_ = 5;
        }
        on_debug_ = flag;
        std::list<iDebugger*>::iterator it;
        for (it = debug_listeners.begin(); it != debug_listeners.end(); it++) {
            (*it)->setDebug(flag);
        }
    }
    bool onDebug() { return on_debug_; }

    void setChangeFlag(bool flag) {
        if (flag) {
            debug_change_flag_ = flag;
            reset_count_ = 5;
        } else {
            if (reset_count_ > 0) {
                reset_count_--;
                return;
            }
        }
        debug_change_flag_ = flag;
    }
    bool hasBeenChanged() { return debug_change_flag_; }
};
}  // namespace carm

#define debug_manager_global carm::DebugManager::getInstance()
