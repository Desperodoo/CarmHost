#pragma once

#include <mutex>

#include "log_manager.h"

class iToolEvent {
public:
    virtual ~iToolEvent(){};
    virtual void onToolChanged(int index, int tool_index) {
        for (int i = current_tool_index.size(); i < index; i++) {
            current_tool_index.push_back(-1);
        }
        current_tool_index[index] = tool_index;
    }
    int getCurrentToolIndex(int index) {
        if (index >= current_tool_index.size()) {
            return -1;
        }
        return current_tool_index[index];
    }

public:
    std::vector<int> current_tool_index;
};

class iUserEvent {
public:
    virtual ~iUserEvent(){};
    virtual void onUserChanged(int index, int user_index) {
        for (int i = current_user_index.size(); i < index; i++) {
            current_user_index.push_back(-1);
        }
        current_user_index[index] = user_index;
    }
    int getCurrentUserIndex(int index) {
        if (index >= current_user_index.size()) {
            return -1;
        }
        return current_user_index[index];
    }

public:
    std::vector<int> current_user_index;
};

class ToolEventManager {
public:
    static ToolEventManager& getInstance() {
        static ToolEventManager m;
        return m;
    }
    void init(int size) { current_tool_index_ = std::vector<int>(size, 0); }
    void attachToolEventListener(iToolEvent* t) {
        std::lock_guard<std::mutex> lock(mutex_);
        tool_event_listeners_.push_back(t);
    }
    void onToolChanged(int index, int tool_index) {
        if (index >= current_tool_index_.size()) {
            return;
        }
        std::lock_guard<std::mutex> lock(mutex_);
        current_tool_index_[index] = tool_index;
        for (auto& t : tool_event_listeners_) {
            t->onToolChanged(index, tool_index);
        }
    }
    int getCurrentToolIndex(int index) {
        if (index >= current_tool_index_.size()) {
            return -1;
        }
        return current_tool_index_[index];
    }

private:
    ToolEventManager() {}
    ~ToolEventManager() {}

private:
    std::vector<iToolEvent*> tool_event_listeners_;
    std::mutex mutex_;
    std::vector<int> current_tool_index_;
};

#define tool_manager_global ToolEventManager::getInstance()

class UserEventManager {
public:
    static UserEventManager& getInstance() {
        static UserEventManager m;
        return m;
    }
    void init(int size) { current_user_index_ = std::vector<int>(size, 0); }
    void attachUserEventListener(iUserEvent* u) {
        std::lock_guard<std::mutex> lock(mutex_);
        user_event_listeners_.push_back(u);
    }
    void onUserChanged(int index, int user_index) {
        if (index >= current_user_index_.size()) {
            return;
        }
        std::lock_guard<std::mutex> lock(mutex_);
        current_user_index_[index] = user_index;
        minfo("user changed to %d, arm %d", user_index, index);
        for (auto& t : user_event_listeners_) {
            t->onUserChanged(index, user_index);
        }
    }
    int getCurrentUserIndex(int index) {
        if (index >= current_user_index_.size()) {
            return -1;
        }
        return current_user_index_[index];
    }

private:
    UserEventManager() {}
    ~UserEventManager() {}

private:
    std::vector<iUserEvent*> user_event_listeners_;
    std::mutex mutex_;
    std::vector<int> current_user_index_;
};

#define user_manager_global UserEventManager::getInstance()