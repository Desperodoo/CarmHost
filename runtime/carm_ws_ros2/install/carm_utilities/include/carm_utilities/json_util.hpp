// #pragma once

#ifndef JSON_UTIL_H
#define JSON_UTIL_H
#include <jsoncpp/json/json.h>
#include <memory>
#include <sstream>
#include <cstring>
#include <fstream>

namespace carm_json{
    static void setJsonValue(const Json::Value& ori_json, Json::Value&tar_json){
        if(ori_json.isBool()){
            tar_json = ori_json.asBool();
        }
        else if(ori_json.isDouble()){
            tar_json = ori_json.asDouble(); 
        }
        else if(ori_json.isInt()){
            tar_json = ori_json.asInt();
        }
        else if(ori_json.isArray()){
            for(unsigned int j = 0; j < ori_json.size(); j++){
                setJsonValue(ori_json[j], tar_json[j]);
            }
        }
        else if(ori_json.isString()){
            tar_json = ori_json.asString();
        }
        else{
            tar_json = ori_json;
        }
    }
    /**
     * @brief jsoncpp Json去除注释
     * 
     * @param ori_json 
     * @param tar_json 
     */
    static void toPureJson(const Json::Value& ori_json, Json::Value&tar_json){
        if(ori_json.isObject()){
            std::vector<std::string> members = ori_json.getMemberNames();
            for(long unsigned int i = 0; i < members.size(); i++){
                if(ori_json[members[i]].isObject()){
                    Json::Value sub_json;
                    toPureJson(ori_json[members[i]], sub_json); 
                    tar_json[members[i]] = sub_json;           
                } 
                else{
                    setJsonValue(ori_json[members[i]], tar_json[members[i]]);
                } 
            }
        }          
        else{
            tar_json = ori_json;
        }
    }
    /**
     * @brief Json去格式化，即去除空格
     * 
     * @param req_json 
     * @param precision double/float精度，即小数点后位数
     * @return std::string 
     */
    static std::string toStrWithoutIndentation(const Json::Value& req_json, int precision = 6){
        Json::StreamWriterBuilder writer_builder;
        std::ostringstream os;
        writer_builder.settings_["precision"] = precision;
        writer_builder.settings_["indentation"] = "";
        
        std::unique_ptr<Json::StreamWriter> json_writer(writer_builder.newStreamWriter());
        json_writer->write(req_json, &os);
        std::string json_str = os.str();
        return json_str;
    }
    /**
     * @brief 使用Json char reader解析json
     * 
     * @param str 
     * @param collect_comment 是否使用指定字符替换空格
     * @return Json::Value 
     */
    static Json::Value parseJsonWithCharReader(const std::string& str, bool collect_comment = false){
        Json::CharReaderBuilder json_builder;
        json_builder["collectComments"] = collect_comment;
        std::unique_ptr<Json::CharReader> const json_reader(json_builder.newCharReader());
        Json::Value res_json;
        Json::Value response_json;
        JSONCPP_STRING err_str;

        bool ok = json_reader->parse(str.c_str(), str.c_str() + std::strlen(str.c_str()), &res_json, &err_str);

        if (!ok)
        {
            return Json::nullValue;
        }
        else{
            return res_json;
        }
    }
    /**
     * @brief 使用Json char reader解析json文件
     * 
     * @param str 
     * @param collect_comment 是否使用指定字符替换空格
     * @return Json::Value 
     */
    static Json::Value parseJsonFileWithCharReader(const std::string& file_name, bool collect_comment = false){
        std::ifstream file(file_name);
        std::stringstream str_stream;
        if(file.is_open()){
            str_stream << file.rdbuf();
            file.close();
        }
        else{
            return Json::nullValue;
        }
        Json::CharReaderBuilder json_builder;
        json_builder["collectComments"] = collect_comment;
        std::unique_ptr<Json::CharReader> const json_reader(json_builder.newCharReader());
        Json::Value res_json;
        Json::Value response_json;
        JSONCPP_STRING err_str;

        auto str = str_stream.str();
        bool ok = json_reader->parse(str.c_str(), str.c_str() + std::strlen(str.c_str()), &res_json, &err_str);

        if (!ok)
        {
            return Json::nullValue;
        }
        else{
            return res_json;
        }
    }
    /**
     * @brief 将json写至文件
     * 
     * @param tar_json json数据
     * @param file_dir 写出文件路径
     * @return true 
     * @return false 
     */
    static bool writeJsonToFile(const Json::Value& tar_json, const std::string& file_dir){
        Json::StyledWriter sw;
        //输出到文件
        std::string save_dir = file_dir;
        std::ofstream os;
        os.open(save_dir.c_str());
        if (os)
        {
            os << sw.write(tar_json);
            os.close();
            return true;
        }
        else
        {
            return false;
        }
    }
    static bool isJsonSameStructure(const Json::Value& json1, const Json::Value& json2) {
        if (json1.type() != json2.type() && !(json1.isDouble() || json2.isInt()) && !(json1.isInt() || json2.isDouble())) {
            return false;
        }

        if (json1.isObject()) {
            const Json::Value::Members members1 = json1.getMemberNames();
            const Json::Value::Members members2 = json2.getMemberNames();

            if (members1.size() != members2.size()) {
                return false;
            }

            for (const auto& member : members1) {
                if (!json2.isMember(member)) {
                    return false;
                }

                if (!isJsonSameStructure(json1[member], json2[member])) {
                    return false;
                }
            }
        } else if (json1.isArray()) {
            if (json1.size() != json2.size()) {
                return false;
            }

            for (Json::ArrayIndex i = 0; i < json1.size(); ++i) {
                if (!isJsonSameStructure(json1[i], json2[i])) {
                    return false;
                }
            }
        }

        return true;
    }
}
#endif //JSON_UTIL_H
