#pragma once
#include <string>
#include <map>
#include <limits.h>

namespace carm{
    /**
     * @brief 枚举转字符串， 适用<enum, string>类型的map
     * 
     * @tparam Enum_Map 
     * @tparam E_Type 
     * @param enum_map 枚举字符串map
     * @param type 枚举
     * @return std::string 
     */
    template<class Enum_Map, class E_Type>
    static std::string enum_2_str(Enum_Map enum_map, E_Type type){
        if(enum_map.find(type) != enum_map.end()){
            std::string str = enum_map[type];
            return str;
        }
        else{
            return "enum_undefined";
        }
    }
    /**
     * @brief 字符串转枚举， 适用<enum, string>类型的map
     * 
     * @tparam Enum_Map 
     * @param enum_map 
     * @param str 
     * @return int 
     */
    template<class Enum_Map>
    static int str_2_enum(const Enum_Map& enum_map, const std::string& str)
    {
        for(auto it : enum_map){
            if(it.second == str){
                return (int)it.first;
            }
        }

        return INT_MAX;
    }

    /**
     * @brief 字符串转枚举， 适用<string，enum>类型的map
     * 
     * @tparam Enum_Map 
     * @param enum_map 
     * @param str 
     * @return int 
     */
    template<class Enum_Map>
    static int strEnum_2_enmu(const Enum_Map& enum_map, const std::string& str){
        if(enum_map.find(str) != enum_map.end()){
            return (int)enum_map[str];
        }
        else{
            return INT_MAX;
        }
    }
    /**
     * @brief 枚举转字符串， 适用<string，enum>类型的map
     * 
     * @tparam Enum_Map 
     * @tparam E_Type 
     * @param enum_map 
     * @param type 
     * @return std::string 
     */
    template<class Enum_Map, class E_Type>
    static std::string strEnum_2_str(const Enum_Map& enum_map, E_Type type)
    {
        for(auto it : enum_map){
            if(it.second == type){
                return it.first;
            }
        }

        return "enum_undefined";
    }
}



