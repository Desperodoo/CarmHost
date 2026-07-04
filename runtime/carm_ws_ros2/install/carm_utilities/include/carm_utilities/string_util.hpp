#pragma once

#include <string>
#include <string.h>
#include <vector>
#include <memory>
namespace carm{
    static void splitStdString ( const std::string& str, const char* delim, std::vector<std::string>& res ) { //将分割后的子字符串存储在vector中
        if ( "" == str )
            return;
        // std::cout << str << std::endl;
        std::string strs = str + delim; //*****扩展字符串以方便检索最后一个分隔出的字符串
        size_t pos;
        size_t size = strs.size();

        for ( int i = 0; i < size; ++i ) {
            pos = strs.find ( delim,
                            i ); //pos为分隔符第一次出现的位置，从i到pos之前的字符串是分隔出来的字符串

            if ( pos < size ) { //如果查找到，如果没有查找到分隔符，pos为string::npos
                std::string s = strs.substr ( i, pos - i ); //*****从i开始长度为pos-i的子字符串
                res.push_back (
                    s ); //两个连续空格之间切割出的字符串为空字符串，这里没有判断s是否为空，所以最后的结果中有空字符的输出，
                i = pos + strlen ( delim ) - 1;
            }
        }
    }
    static void splitStringWithStr(const std::string& str, const std::string& splits, std::vector<std::string>& res)
    {
        if (str == "")		return;
        //在字符串末尾也加入分隔符，方便截取最后一段
        std::string strs = str;
        if(!(strs.size() >= splits.size() && strs.substr(strs.size() - splits.size(), strs.size()) == splits)){
            // auto sub_str = strs.substr(strs.size() - splits.size(), strs.size());
            // std::cout << sub_str << std::endl;
            // if(strs.substr(strs.size() - splits.size(), strs.size()) == splits)
            strs += splits;
        }
        size_t pos = strs.find(splits);
        int step = splits.size();
    
        // 若找不到内容则字符串搜索函数返回 npos
        while (pos != strs.npos)
        {
            std::string temp = strs.substr(0, pos);
            res.push_back(temp);
            //去掉已分割的字符串,在剩下的字符串中进行分割
            strs = strs.substr(pos + step, strs.size());
            pos = strs.find(splits);
        }
    }
}
