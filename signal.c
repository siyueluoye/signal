#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void print_sigset(sigset_t *set) {
    // 遍历所有信号（1~64），打印信号是否在集合中
    for (int sig = 1; sig <= 64; sig++) {
        if (sigismember(set, sig)) {
            printf("信号 %d 在集合中\n", sig);
        }
    }
}

int main() {
    sigset_t set, oldset;

    // 1. 初始化信号集（所有信号都不在集合中）
    sigemptyset(&set);
    printf("初始化信号集后：\n");
    print_sigset(&set);

    // 2. 添加信号到集合（SIGINT、SIGQUIT、SIGTERM）
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGQUIT);
    sigaddset(&set, SIGTERM);
    printf("\n添加 SIGINT、SIGQUIT、SIGTERM 后：\n");
    print_sigset(&set);

    // 3. 判断信号是否在集合中
    if (sigismember(&set, SIGINT)) {
        printf("\nSIGINT 在集合中\n");
    }
    if (!sigismember(&set, SIGUSR1)) {
        printf("SIGUSR1 不在集合中\n");
    }

    // 4. 从集合中删除信号
    sigdelset(&set, SIGQUIT);
    printf("\n删除 SIGQUIT 后：\n");
    print_sigset(&set);

    // 5. 设置进程的信号掩码（阻塞集合中的信号）
    if (sigprocmask(SIG_SETMASK, &set, &oldset) == -1) {
        perror("sigprocmask 失败");
        exit(1);
    }
    printf("\n已设置信号掩码，阻塞 SIGINT 和 SIGTERM\n");
    printf("原信号掩码：\n");
    print_sigset(&oldset);

    // 测试：发送 SIGINT（Ctrl+C），会被阻塞
    printf("\n请按 Ctrl+C 发送 SIGINT（会被阻塞，5秒后退出）...\n");
    sleep(5);

    // 6. 恢复原信号掩码
    if (sigprocmask(SIG_SETMASK, &oldset, NULL) == -1) {
        perror("恢复信号掩码失败");
        exit(1);
    }
    printf("已恢复原信号掩码\n");

    return 0;
}
