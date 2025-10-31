
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// 共享的整型变量
int shared_var = 0;

// 线程函数：新线程执行减1操作
void *thread_function(void *arg) {
    while (1) {
        shared_var--;
        printf("新线程: shared_var = %d\n", shared_var);
        // 短暂休眠，让线程切换更明显
        usleep(10000);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret;

    // 创建新线程
    ret = pthread_create(&thread_id, NULL, thread_function, NULL);
    if (ret != 0) {
        printf("线程创建失败\n");
        return 1;
    }

    // 主线程执行加1操作
    while (1) {
        shared_var++;
        printf("主线程: shared_var = %d\n", shared_var);
        // 短暂休眠，让线程切换更明显
        usleep(10000);
    }

    // 等待线程结束（实际不会执行到这里，因为是无限循环）
    pthread_join(thread_id, NULL);
    return 0;
}

