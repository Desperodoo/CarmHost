#pragma once

#include <iostream>
#include <deque>
#include <sys/stat.h>
#include <algorithm>
#include <mutex>
#include <vector>
#include <functional>
#include <dirent.h>

namespace carm{
    class FolderManager{
    public:
        struct FileInfo
        {
            std::string file_path;
            std::string base_name;
            std::string folder_path;
            time_t create_time;
            off_t size;
            bool is_exists = false;
            FileInfo& operator=(const FileInfo& that){
                file_path = that.file_path;
                base_name = that.base_name;
                folder_path = that.folder_path;
                create_time = that.create_time;
                size = that.size;
                is_exists = that.is_exists;
                return *this;
            }
        };
        struct ManageFolderInfo{
            std::string folder_path = "";
            std::deque<FileInfo> file_list;
            off_t max_size = 0;
            off_t current_size = 0;
        };
    private:
        std::deque<ManageFolderInfo> manage_folder_list;
        std::mutex op_mutex;
        std::function<void(const std::string&)> log_func = nullptr;
    public:
        FolderManager(){}
        ~FolderManager(){}
        void setManageFolder(const std::string& folder_path, off_t max_byte_size);
        void updateFolderMonitorSize(const std::string& folder_path, off_t max_byte_size);

        int addCompleteFile(const std::string& file_path);
        bool compareByCreateTime(const FileInfo& file_info1, const FileInfo& file_info2);
        int getFileList(const std::string& folder_path, off_t& total_size, std::deque<FileInfo>& file_list);

        FileInfo getFileInfo(const std::string& file_path);

        void monitor();
        void monitorFolder(const std::string& folder_path);
        
        void setLogger(std::function<void(const std::string&)> func){
            log_func = func;
        }
    private:
        void normalizePath(std::string& path);
        std::vector<std::string> splitString(const std::string &str, char delimiter);
        bool isFileInDirectory(const std::string& folder_path, const std::string& file_path);
        bool isFolderEmpty(const std::string &folder_dir);

        void logWarn(const char *msg, ...);
    };
}