#include <cstdlib>
#include <iostream>
#include <chrono>

#include <sys/types.h>
#include <unistd.h>

static void get_pipe_fds(int &read_fd, int &write_fd) {
    int pipe_fd[] = {0, 0};

    if (pipe(pipe_fd) == -1) {
        std::cerr << "Can't create pipe!\n";

        exit(-1);
    }

    read_fd = pipe_fd[0];
    write_fd = pipe_fd[1];
}

double calc_pipe_time() {
    constexpr size_t max_buf_size = 256;
    char buffer[max_buf_size] = {};

    int read_fd = 0, write_fd = 0;
    get_pipe_fds(read_fd, write_fd);

    pid_t cur_pid = fork();
    if (cur_pid == -1) {
        std::cerr << "fork err" << std::endl;
        return -1;
    }

    
    auto start_time = std::chrono::high_resolution_clock::now();
    if (cur_pid == 0) { 
        const std::string message{"hello process"};

        close(read_fd);
        ssize_t bytes_write = write(write_fd, message.c_str(), message.length() + 1);
        close(write_fd);

        exit(0);
    }

    close(write_fd);
    ssize_t bytes_read = read(read_fd, buffer, max_buf_size);
    close(read_fd);

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time);

    std::cerr << "msg = " << buffer << std::endl;

    return duration.count() / 1000;
}

int main() {
    
    double avg_time = calc_pipe_time();
    std::cout << "Pipe communication time: " << avg_time << " us" << std::endl;

    return 0;
}