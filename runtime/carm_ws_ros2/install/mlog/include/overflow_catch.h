#pragma once
#include <iostream>
void setOverflowLogDir(const std::string& dir);
void overflowInfo ( int sig );

const char* errnoText ( int errNbr );
/**
 * @brief printErr: Wrapper Function to Print out errno Error text
 * @param errNbr: errno
 * @param file: which file its used
 * @param lineNbr: line nbr of the code
 */
void printErr ( int errNbr, const char* file, const char* func, int lineNbr );
/**
 * @brief 进程守护，进程数大于max_process_nbr时exit(0),程序启动时调用
 * 
 * @param max_process_nbr 
 */
void processGuard(int max_process_nbr);
/**
 * @brief Get the Process Number object获取进程数
 * 
 * @param process_name 
 * @return int 
 */
int getProcessNumber(const char * process_name);
/**
 * @brief Get the Process Name object获取进程名
 * 
 * @param pname 
 * @return int 
 */
int getProcessName(char *pname);

#define printErrno  printErr(errno,__FILE__,__FUNCTION__,__LINE__)