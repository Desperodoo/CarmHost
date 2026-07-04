#pragma once

#include <readline/readline.h>
#include <readline/history.h>

#include <vector>
#include <deque>
#include <mutex>
#include <thread>

/**
 * @brief 键盘助手 terminal_helper
 * 1.键盘助手使用readline库进行终端命令读取，补全，查看历史等操作
 * 2.使用TerminalHelper启用键盘事件，可传入json文件路径，补全命令将基于该json文件
 * 3.构造可传入历史指令文件，程序启动后将可通过上下键查看历史指令
 * 4.提供iCommandBroadcast接口，使用类继承该接口，并将该接口attach至TerminalHelper中进行监听，
 * 当broadcastAutomatic（true)或get_cmd被调用时，且输入指令不为空时， 指令将被解析并广播给监听者
 * 5.quit或quit()指令退出键盘事件，需由json配置文件定义
 * 6.支持的指令参数类型：int, double, bool, string, array6
 */
#define Max_History_Cache_Size 101
struct KeyboardEventParams{
    std::string cmd_name;
    std::string full_cmd;
    std::vector<int> i_val; 
    std::vector<double> d_val; 
    std::vector<bool> b_val; 
    std::vector<std::string> s_val; 
    std::vector<std::array<double,6>> arr_val;
    std::vector<std::vector<int>> i_vec;
    std::vector<std::vector<double>> d_vec;
    std::vector<std::vector<std::string>> s_vec;
};
class iCommandBroadcast{
public:
    virtual ~iCommandBroadcast(){}
    virtual void commandBroadcast(const std::string& cmd_name, const std::vector<int>& i_val, 
                                                        const std::vector<double>& d_val, 
                                                        const std::vector<bool>& b_val, 
                                                        const std::vector<std::string>& s_val, 
                                                        const std::vector<std::array<double,6>>& arr_val, 
                                                        const std::string& full_cmd){}; 
    virtual void commandBroadcast(const KeyboardEventParams& params){}   
};
class TerminalHelper{
public:
    /**
     * @brief Construct a new Terminal Helper object
     * 
     * @param use_json 是否使用json文件配置tab补全选项
     * @param file_path json文件路径及名字
     * @param use_history 是否使用历史指令查询功能
     * @param history_path 历史文件路径
     */
    TerminalHelper(bool use_json = false, std::string file_path = "", bool use_history = true, std::string history_path = "");
    ~TerminalHelper();
    /**
     * @brief attachCommandListener 接收监听对象
     * 
     * @param l 指令监听对象
     */
    void attachCommandListener(iCommandBroadcast* l){
        cmd_listener.push_back(l);
    }
    /**
     * @brief recieveCommand_threadFunc
     * 接收终端输入，readline实现，线程函数，1ms
     * detach线程
     * 
     */
    void recieveCommand_threadFunc();
    /**
     * @brief broadcastAutomatic
     * 启动或关闭指令自动广播功能
     * 
     */
    void broadcastAutomatic(bool flag = true);
    /**
     * @brief broadcastCommand_threadFunc
     * 线程函数，自动广播指令，20ms
     * 
     */
    void broadcastCommand_threadFunc();
    /**
     * @brief get_cmd 
     * 手动获取终端输入的指令，调用时，指令将被广播至iCommandBroadcast对象中
     * 
     * @return std::string 
     */
    std::string get_cmd();
    /**
     * @brief Set the Command Tip object
     * 未启用
     * @param cmd_name 
     * @param arg_type 
     * @return int 
     */
    int setCommandTip(const std::string& cmd_name, const std::vector<std::string>& arg_type);

    void quit();

    void hangup(bool flag){hangup_ = flag;}
private:
    int commandConfig(const std::string& config_file_dir);
    int historyConfig(const std::string& config_file_dir);
    int parseParam(const std::string& cmd_str, KeyboardEventParams& params);
    int parseParam(const std::string& cmd_str, std::string& cmd_name, std::vector<int>& i_val, 
                                                        std::vector<double>& d_val,
                                                        std::vector<bool>& b_val,  
                                                        std::vector<std::string>& s_val, 
                                                        std::vector<std::array<double,6>>& arr_val);
    int writeToHistoryFile(const std::string &new_cmd_str);
private:
    std::vector<iCommandBroadcast*> cmd_listener;
    std::string history_file_name = "";

    std::thread broadcast_thread_;
    bool broadcast_automatic_ = false;
    bool quit_ = false;
    bool hangup_ = false;

    std::deque<std::string> commands_;
    std::mutex mutex_;
};