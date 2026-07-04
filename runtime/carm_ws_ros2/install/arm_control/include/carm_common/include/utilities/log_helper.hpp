#pragma once

#include "log_manager.h"
#include "utilities/param_server.h"

namespace carm{
    class ForceLogHelper{
    private:
        std::shared_ptr<FileManager> file_writter;
    public:
        ForceLogHelper(){
            auto record_dir = param_global.log_info.log_path + "/force/";
            file_writter = std::make_shared<FileManager>();
            file_writter->init(true, record_dir);
            file_writter->setWriteOutAutomatic(true, 5);

            file_writter->setLogFileMaxSize(1);
            file_writter->setLogFolderMaxSize(5);
        }
        ~ForceLogHelper(){}
        static ForceLogHelper& getInstance(){
            static ForceLogHelper l;
            return l;
        }
        template <typename... Args>
        void log(Args &&...args)
        {
            auto msg = mlog.formatMsgs(std::forward<Args>(args)...);
            file_writter->cache(msg);
        }
    };

    class LogHelper{
    private:
        std::shared_ptr<FileManager> file_writter;
    public:
        LogHelper(const std::string& folder_base, int rate_ms, int max_file_size, int max_folder_size){
            file_writter = std::make_shared<FileManager>();
            file_writter->init(true, folder_base);
            file_writter->setWriteOutAutomatic(true, rate_ms);

            file_writter->setLogFileMaxSize(max_file_size);
            file_writter->setLogFolderMaxSize(max_folder_size);
        }
        ~LogHelper(){}

        template <typename... Args>
        void log(Args &&...args)
        {
            auto msg = mlog.formatMsgs(std::forward<Args>(args)...);
            file_writter->cache(msg);
        }
        template <class ArrayType>
        void writeArray(const char *file_name, int file_line, LogLevel lv, const char *identifier, const ArrayType &arr, int size, const char *arr_interval_char = ", ")
        {
            std::string arr_str;
            for (int i = 0; i < size; i++)
            {
                arr_str += std::to_string(arr[i]);
                arr_str = (i < size - 1) ? (arr_str + std::string(arr_interval_char)) : arr_str;
            }
            log(file_name, file_line, lv, "%s : %s", identifier, arr_str.c_str());
        }

        std::shared_ptr<FileManager> getWritter(){return file_writter;}
    };
}
#define flog (carm::ForceLogHelper::getInstance())

#define finfo(msg...) (flog.log(__FILE__, __LINE__, carm::LOG_INFO, msg, ##msg))
#define fdebug(msg...) (flog.log(__FILE__, __LINE__, carm::LOG_DEBUG, msg, ##msg))

