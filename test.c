#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include<sys/wait.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // 检查命令行参数（源文件、目标文件）
    if (argc != 3) {
        printf("用法：%s 源文件 目标文件\n", argv[0]);
        exit(1);
    }

    int fd[2];          // 管道的两个文件描述符
    pid_t pid;
    char buffer[BUFFER_SIZE];
    ssize_t nbytes;

    // 1. 创建管道
    if (pipe(fd) == -1) {
        perror("pipe 创建失败");
        exit(1);
    }

    // 2. 创建子进程
    pid = fork();
    if (pid == -1) {
        perror("fork 创建失败");
        exit(1);
    }

    if (pid > 0) {  // 父进程（写数据）
        int src_fd;

        // 关闭读端（父进程只写）
        close(fd[0]);

        // 打开源文件（只读）
        src_fd = open(argv[1], O_RDONLY);
        if (src_fd == -1) {
            perror("打开源文件失败");
            exit(1);
        }

        // 从源文件读取内容，写入管道
        while ((nbytes = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
            write(fd[1], buffer, nbytes);
        }

        // 关闭源文件和管道写端
        close(src_fd);
        close(fd[1]);

        // 等待子进程结束
        wait(NULL);
        printf("父进程：文件传输完成\n");
    } else {        // 子进程（读数据）
        int dest_fd;

        // 关闭写端（子进程只读）
        close(fd[1]);

        // 打开目标文件（只写，不存在则创建，权限0644）
        dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (dest_fd == -1) {
            perror("打开目标文件失败");
            exit(1);
        }

        // 从管道读取内容，写入目标文件
        while ((nbytes = read(fd[0], buffer, BUFFER_SIZE)) > 0) {
            write(dest_fd, buffer, nbytes);
        }

        // 关闭目标文件和管道读端
        close(dest_fd);
        close(fd[0]);

        printf("子进程：文件接收完成\n");
        exit(0);
    }

    return 0;
}
