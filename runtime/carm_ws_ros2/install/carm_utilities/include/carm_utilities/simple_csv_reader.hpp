#include <iostream>
#include <filesystem>
#include "string_util.hpp"
#include "log_manager.h"

template <typename DArray1 = std::vector<double>, typename DArray2 = std::vector<DArray1>>
static bool loadSimpleCsvFile(const std::string& file_path, DArray2& data){
    if (!std::filesystem::exists(file_path)){
        mwarn("loadCsvFile, storage file path does not exists, path = %s", file_path.c_str());
        return false;
    }

    std::ifstream stream;
    stream.open ( file_path.c_str());

    if ( !stream.is_open() ) {
        return false;
    }

    const char* spliter = ",";
    bool isLoaded = true;

    while ( !stream.eof() ) {
        char content[2048] = { 0 };
        stream.getline ( content, 2048 );

        std::string s ( content );
        std::string target = "\r";
        if ( s.find ( target ) >= 0 && s.find ( target ) <= s.size() )
            s = s.erase ( s.find ( target ), target.size() );    //从pos这个位置开始，删除n个字符
        
        std::vector<std::string> sv;
        // split ( s, spliter, sv );
        carm::splitStdString(s, spliter, sv);

        DArray1 arr;
        for(unsigned i = 0; i < sv.size(); i++){
            arr.emplace_back(atof ( sv[i].c_str() ));
        }
        if(arr.empty()){
            continue;
        }
        data.push_back(arr);
    }

    stream.close();

    return true;
}