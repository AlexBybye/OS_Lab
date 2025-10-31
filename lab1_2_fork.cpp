#include <stdio.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {
    // 创建共享内存（用于进程间共享变量）
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget failed");
        return 1;
    }
    
    // 将共享内存映射到当前进程地址空间
    int *shared_var = (int *)shmat(shmid, NULL, 0);
    *shared_var = 0;  // 初始化共享变量
    
    // 创建子进程
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        return 1;
    }
    
    if (pid == 0) {  // 子进程：减1操作
        while (1) {
            (*shared_var)--;
            printf("子进程: shared_var = %d\n", *shared_var);
//            usleep(10000);
        }
    } else {  // 父进程（主线程）：加1操作
        while (1) {
            (*shared_var)++;
            printf("父进程: shared_var = %d\n", *shared_var);
//            usleep(10000);
        }
        // 等待子进程结束（实际不会执行）
        wait(NULL);
    }
    
    // 解除共享内存映射（实际不会执行）
    shmdt(shared_var);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
    
