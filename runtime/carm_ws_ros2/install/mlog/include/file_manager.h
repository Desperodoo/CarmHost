#pragma once


#include <fcntl.h>
// #include <sys/prctl.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <fstream>
#include <functional>
#include <list>
#include <mutex>
#include <iostream>
#include <map>
#include <vector>
#include <deque>
#include <thread>
#include <condition_variable>

#include "log_time.h"
#include "log_def.h"
#include "log_mutex.h"

#include "folder_manager.h"
namespace carm
{

#define MAX_FILE_STREAM_SIZE 20
#define MAX_FILE_SIZE (1024 * 1024 * 10)        /* 10mb/per file*/
#define MAX_LOG_FOLDER_SIZE (1024 * 1024 * 100) // max 1G

    class FileManager
    {
    private:
        std::string log_base_dir; // 根路径
        std::ofstream stream;
        std::ofstream act_recorder;
        std::string daily_logs_dir;      // log_base_dir + "logs"
        std::string act_record_dir = ""; // log_base_dir  + "actions"
        std::string log_folder_dir;      // log_base_dir + "logs" + time_stamp
        std::string err_log_dir;         // log_base_dir + "errlogs"
        std::string current_log_file_dir = "";   //log_base_dir + "logs" + time_stamp + time_stamp
        std::string log_name_header = "";
        bool log_generated = false;
        bool generate_default_header = true;

        std::ofstream file_stream[MAX_FILE_STREAM_SIZE];
        std::string sub_file_paths[MAX_FILE_STREAM_SIZE];

        log_time::TimeUnit current_timer;
        log_time::TimeUnit write_timer;

        off_t current_file_size = 0;
        off_t max_file_size = MAX_FILE_SIZE;
        off_t max_folder_size = MAX_LOG_FOLDER_SIZE;
        int cur_file_nbr;

        bool switch_flag = true;

        bool allow_operation = true;
        bool clean_log = false;
        bool create_new_file = false;

        std::map<std::string, int> managed_folder;

        struct folder_info
        {
            stat_struct statbuf;
            std::string dir;
        };
        struct SymlinkInfo
        {
            bool link_info_log = false;
            bool link_err_log = false;
            std::string info_log_symbol = "";
            std::string err_log_symbol = "";
        } symlink_info;

        int automatic_write_rate = 5; // 文件写出频率
        bool write_out_automatic = false;
        std::thread main_log_write_thread;
        std::mutex msg_mutex;
        std::condition_variable automatic_cv;
        std::deque<std::string> msg_queue;

        bool quit = false;

        FolderManager folder_manager;

    public:
        FileManager();
        ~FileManager();
        /**
         * @brief 单独使用file manager时使用该接口初始化
         *
         * @param generated 是否写出文件
         * @param folder_dir 文件base路径
         * @param gen_default_file 是否生成默认log文件
         * @param gen_default_header 是否生成log文件头，一般为时间戳信息
         */
        void init(bool generated, std::string folder_dir, bool gen_default_file = true, bool gen_default_header = true);
        /**
         * @brief 获取当前log所在文件夹
         *
         * @return std::string
         */
        std::string getLogPath() { return log_folder_dir; }
        /**
         * @brief Set the Log Generated object 设置log路径
         * log manager 使用该接口初始化
         *
         * @param generated
         * @param folder_dir
         */
        void setLogGenerated(bool generated = true, std::string folder_dir = "");
        /**
         * @brief Set the Manage Folder object 设置需要自动删除旧文件的文件夹
         *
         * @param folder_dir 文件夹路径
         * @param max_m_byte 最大文件夹占用空间
         */
        void setManageFolder(const std::string &folder_dir, int max_m_byte);
        bool setSymbolLink(bool flag, carm::LogLevel lv, const std::string &symbol_dir);
        /**
         * @brief monitor监视并自动删除旧文件，需通过setManageFolder设置文件夹
         *
         */
        void monitor();
        /**
         * @brief 打印和记录log行为信息至行为记录文件
         *
         * @param lv
         * @param msg
         * @param ...
         */
        void actionRecord(const char *file_name, int file_line, carm::LogLevel lv, const char *msg, ...);
        /**
         * @brief createNewFile 创建文件流，1-5号流请勿使用
         *  stream 1-5 is already used,please use another
         * @param filename
         * @param index
         * @return int
         */
        int createNewFile(const std::string &filename, int index);
        /**
         * @brief 关闭文件流
         *
         * @param index
         * @return int
         */
        int closeFile(int index);
        /**
         * @brief 判断文件流是否打开
         *
         * @param index
         * @return true
         * @return false
         */
        bool streamIsOpen(int index);
        /**
         * @brief 设置单个log文件大小
         *
         * @param m_bytes 单位：兆M
         */
        void setLogFileMaxSize(int m_bytes);
        /**
         * @brief 设置log所在文件夹缓存大小，超过该限制时，将在切换log文件时进行旧文件删除
         *
         * @param m_bytes 单位：兆M
         */
        void setLogFolderMaxSize(int m_bytes);
        /**
         * @brief 普通log写出
         *
         * @param msg
         */
        void write(const char *msg);
        /**
         * @brief 指定文件流写出
         *
         * @param msg
         * @param index 流索引号，需与创建时指定的流一致
         */
        void write(const char *msg, int index);
        /**
         * @brief 是否允许写出文件
         *
         * @return true
         * @return false
         */
        bool isAllowToWrite();
        // /**
        //  * @brief 清除log文件
        //  *
        //  * @return true
        //  * @return false
        //  */
        // bool clearLogFile();
        /**
         * @brief 自动清除旧log文件和文件夹
         *
         * @param folder_dir
         * @param max_m_byte
         * @return true
         * @return false
         */
        bool clearOldLogFileAutomatic(const std::string &folder_dir, int max_m_byte);
        /**
         * @brief 获取文件夹大小
         *
         * @param dir
         * @return long long int 单位：byte
         */
        long long int getLogFolderSize(const std::string &dir);
        bool isGenerated() { return log_generated; }

        bool creatFolder(const std::string &folder_dir);
        void openFile(const std::string &path, const std::string &log_name);

        // 异步写出文件
        /**
         * @brief 异步写出文件
         *
         * @param msg
         */
        void cache(const std::string &msg);
        /**
         * @brief 开启写出文件线程
         *
         * @param flag true 打开
         * @param rate_ms 线程休眠时间 ms
         */
        void setWriteOutAutomatic(bool flag, int rate_ms);

        int addCompleteFile(const std::string& file_path){
            return folder_manager.addCompleteFile(file_path);
        }
    private:
        /**
         * @brief Set the Log Action Record Dir 设置log行为记录文件路径，并打开文件流，路径无法打开时，将中断程序
         *
         * @param dir action log文件夹路径
         * @param project_name 工程名字
         * 成功打开时，将创建一个dir + project_name + project_name_log + 时间戳的文件
         */
        void setLogActionRecordDir(const std::string &dir);

        std::vector<std::string> splitStr(const std::string &str, const std::string &pattern);

        bool compare_time(const folder_info &f1, const folder_info &f2);
        int getFileList(const std::string &dir, std::vector<folder_info> &file_list, std::vector<folder_info> &folder_list);
        bool isFolderEmpty(const std::string &folder_dir);

        void mainLogWriteOutThreadFunc();
    };
} // namespace carm