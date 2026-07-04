#pragma once

#define USE_MLOG_MUTEX
#ifdef USE_MLOG_MUTEX
#include "log_mutex.h"
#define data_lock__     mlog_mutex::LogMutexUtil lock(&data_mutex_);
#define mutex_type__      mutable mlog_mutex::LogMutex
#else
#include <mutex>
#define data_lock__     std::unique_lock<std::mutex> lock(data_mutex_);
#define mutex_type__      mutable std::mutex
#endif


#include <deque>

template <typename Tp, typename Dqueue = std::deque<Tp>>
class DataQueue{
public:
    typedef typename Dqueue::value_type value_type;
    typedef typename Dqueue::size_type size_type;
    typedef typename Dqueue::const_reference const_reference;
private:
    Dqueue data_queue_;
    mutex_type__ data_mutex_;
    value_type tmp_data_;
public:
    DataQueue() {}

    ~DataQueue() {}

    bool empty() const
    {
        // data_lock__
        return data_queue_.empty();
    }
    void lock(){
        data_mutex_.lock();
    }
    void unlock(){
        data_mutex_.unlock();
    }
    size_type size() const
    {
        // data_lock__
        return data_queue_.size();
    }
    void update(int index, const value_type &v){
        data_lock__
        if(index >= data_queue_.size()){
            return;
        }
        data_queue_[index] = v;
    }
    void push_back(const value_type &v)
    {
        data_lock__
        data_queue_.emplace_back(v);
    }
    void push_back(value_type &&v)
    {
        data_lock__
        data_queue_.push_back(std::move(v));
    }

    value_type pop_front()
    {
        data_lock__
        if(data_queue_.empty()){
            return value_type();
        }
        Tp tmp = data_queue_.front();
        data_queue_.pop_front();
        return tmp;
    }
    value_type peek_front()
    {
        data_lock__
        if(data_queue_.empty()){
            return value_type();
        }
        Tp tmp = data_queue_.front();
        return tmp;
    }
    void erase(int i){
        data_lock__
        if(i >= data_queue_.size()){
            return;
        }
        data_queue_.erase(data_queue_.begin() + i);
    }
    void clear()
    {
        data_lock__
        data_queue_.clear();
        std::deque<Tp>().swap(data_queue_);
    }
    Dqueue raw_queue(){
        data_lock__
        return data_queue_;
    }
    Dqueue& queue(){
        data_lock__
        return data_queue_;
    }
    Dqueue& unsafe_queue(){
        return data_queue_;
    }
    value_type at(int i){
        data_lock__
        if(i >= data_queue_.size()){
            return value_type();
        }
        return data_queue_.at(i);
    }
    value_type& operator[](int i){
        data_lock__
        if(i >= data_queue_.size()){
            return tmp_data_;
        }
        return data_queue_[i];
    }
    value_type back(){
        data_lock__
        if(data_queue_.empty()){
            return value_type();
        }
        return data_queue_.back();
    }
    value_type pop_back(){
        data_lock__
        if(data_queue_.empty()){
            return value_type();
        }
        Tp tmp = data_queue_.back();
        data_queue_.pop_back();
        return tmp;
    }
};