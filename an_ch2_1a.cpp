
#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <sys/time.h>
#include <ctime>
#include <sys/wait.h>
#include <cstring>
#include <cstdio>

// 获取当前系统时间字符串
void get_current_time(char *time_str, size_t max_len) {
    struct timeval tv;
    struct tm *tm_info;
    
    gettimeofday(&tv, NULL);
    tm_info = localtime(&tv.tv_sec);
    
    // 格式化时间：年-月-日 时:分:秒.微秒
    strftime(time_str, max_len, "%Y-%m-%d %H:%M:%S", tm_info);
    // 添加微秒部分
    snprintf(time_str + strlen(time_str), max_len - strlen(time_str),
             ".%06ld", (long)tv.tv_usec);
}

int main() {
    pid_t pid = fork();  // 创建子进程

    if (pid < 0) {
        // 创建子进程失败
        perror("fork failed");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) {
        // 子进程：执行an_ch2_1b的功能
        char time_str[100];
        while (1) {  // 无限循环
            get_current_time(time_str, sizeof(time_str));
            std::cout << "Those output come from child," << time_str << std::endl;
            fflush(stdout);  // 强制刷新缓冲区
            sleep(1);  // 每秒输出一次
        }
        exit(EXIT_SUCCESS);
    } 
    else {
        // 父进程：不断输出信息
        char time_str[100];
        while (1) {  // 无限循环
            get_current_time(time_str, sizeof(time_str));
            std::cout << "Those output come from parent," << time_str << std::endl;
            fflush(stdout);  // 强制刷新缓冲区
            sleep(1);  // 每秒输出一次
        }
        wait(NULL);  // 等待子进程（实际不会执行到这里，因为上面是无限循环）
        exit(EXIT_SUCCESS);
    }
}

