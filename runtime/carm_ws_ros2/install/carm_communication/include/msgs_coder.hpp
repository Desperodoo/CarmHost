#pragma once

#include <string>
#include <vector>
#include "carm_utilities/json_util.hpp"
#include "carm_utilities/string_util.hpp"

#include "log_manager.h"

namespace carm
{
/**
 * @brief json
 * 
 * @param recv_msg 
 * @param cache_msgs 
 * @return true 
 * @return false 
 */
static bool decodeMsgs(std::string &recv_msg, std::vector<Json::Value> &cache_msgs)
{
    std::vector<std::string> decode_msgs;
    if (recv_msg.size() < 2)
    {
        return false;
    }
    // minfo("%c%s", "red", recv_msg.c_str());
    carm::splitStringWithStr(recv_msg, "\r\n", decode_msgs);
    // for (int i = 0; i < decode_msgs.size(); i++)
    // {
    //     minfo("%c%s", "green", decode_msgs[i].c_str());
    // }
    if (decode_msgs.size() == 1)
    {
        Json::Value recv_json = carm_json::parseJsonWithCharReader(decode_msgs[0]);
        if (recv_json != Json::nullValue)
        {
            recv_msg = "";
            cache_msgs.push_back(recv_json);
        }
        return true;
    }
    for (int i = 0; i < decode_msgs.size(); i++)
    {
        if(decode_msgs[i] == ""){
            continue;
        }
        Json::Value recv_json = carm_json::parseJsonWithCharReader(decode_msgs[i]);
        if (recv_json != Json::nullValue)
        {
            cache_msgs.push_back(recv_json);
            if (i == decode_msgs.size() - 1)
            {
                recv_msg = "";
            }
        }
        else
        {
            if (i == decode_msgs.size() - 1)
            {
                recv_msg = decode_msgs[i];
            }
            else
            {
                minfo("parse msg error.");
            }
        }
    }
    return true;
}
/**
 * @brief 按照设置大小分割下发json对应的字符串
 *
 * @param send_json
 * @param send_msgs
 * @return true
 * @return false
 */
static bool splitMsgs(Json::Value &send_json, std::vector<std::string> &send_msgs, int split_size)
{
    try
    {
        std::string send_str = carm_json::toStrWithoutIndentation(send_json);
        int number = (send_str.size() % split_size == 0) ? send_str.size() / split_size : send_str.size() / split_size + 1;
        for (int i = 1; i <= number; i++)
        {
            int nbr = (i * split_size > send_str.size()) ? send_str.size() - ((i - 1) * split_size) : split_size;

            std::string sub_str = send_str.substr((i - 1) * split_size, nbr);
            if (i == number)
            {
                sub_str += "\r\n";
            }
            send_msgs.push_back(sub_str);
        }
        return true;
    }
    catch (Json::Exception &e)
    {
        // 解析失败时，直接发送原信息，不拆解
        minfo("send json parse error -- %s.", e.what());
        send_msgs.clear();
        send_msgs.push_back(carm_json::toStrWithoutIndentation(send_json));
        return false;
    }
}
/**
 * @brief string
 * 
 * @param recv_msg 
 * @param cache_msgs 
 * @return true 
 * @return false 
 */
static bool decodeMsgs(std::string &recv_msg, std::vector<std::string> &cache_msgs, const std::string& split_str)
{
    std::vector<std::string> decode_msgs;
    if (recv_msg.size() < 2)
    {
        return false;
    }
    
    carm::splitStringWithStr(recv_msg, split_str, decode_msgs);
    bool end_with_split_c = false;
    if(recv_msg.size() >= 2 && recv_msg.substr(recv_msg.size() - 2, recv_msg.size()) == split_str){
        end_with_split_c = true;
    }
    for (int i = 0; i < decode_msgs.size(); i++)
    {
        if (i < decode_msgs.size() - 1)
        {
            if(!decode_msgs[i].empty()){
                cache_msgs.push_back(decode_msgs[i]);
            }
        }
        else
        {
            if (end_with_split_c)
            {
                if(!decode_msgs[i].empty()){
                    cache_msgs.push_back(decode_msgs[i]);
                }
                recv_msg = "";
            }
            else
            {
                recv_msg = decode_msgs[i];
            }
        }
    }
    return true;
}
/**
 * @brief string
 * 
 * @param recv_msg 
 * @param cache_msgs 
 * @return true 
 * @return false 
 */
static bool decodeMsgs(std::string &recv_msg, std::vector<std::string> &cache_msgs)
{
    return decodeMsgs(recv_msg, cache_msgs, "\r\n");
}
/**
 * @brief 按照设置大小分割下发json对应的字符串
 *
 * @param send_json
 * @param send_msgs
 * @return true
 * @return false
 */
static bool splitMsgs(const std::string& send_str, std::vector<std::string> &send_msgs, int split_size)
{
    int number = (send_str.size() % split_size == 0) ? send_str.size() / split_size : send_str.size() / split_size + 1;
    for (int i = 1; i <= number; i++)
    {
        int nbr = (i * split_size > send_str.size()) ? send_str.size() - ((i - 1) * split_size) : split_size;

        std::string sub_str = send_str.substr((i - 1) * split_size, nbr);
        if (i == number)
        {
            sub_str += "\r\n";
        }
        send_msgs.push_back(sub_str);
    }
    return true;
}
} // namespace carm

