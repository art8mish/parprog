#include <iostream>
#include <thread>


struct Buffer {
    bool msg_flg = false;
    std::string buf_str;

    Buffer(size_t length) : buf_str(length, 0) {}

    void write(const std::string &message) {
        msg_flg = true;
        buf_str = message;
    }

    std::string read() { return buf_str; }
};

static void write_msg(Buffer *buffer) {
    const std::string message = "hello process";
    buffer->write(message);
}

static void wait_msg_flg(Buffer *buffer) {
    while (!buffer->msg_flg);
}

void mem_com(Buffer *buffer) {
    std::thread send_th = std::thread{write_msg, buffer};
    std::thread recv_th = std::thread{wait_msg_flg, buffer};

    send_th.join();
    recv_th.join();
}

int main() {

    Buffer *buffer = new Buffer{256};

    auto start_time = std::chrono::high_resolution_clock::now();
    mem_com(buffer);
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time);

    std::cerr << "msg = " << buffer->read() << std::endl;
    std::cout << "Memory communication time: " << duration.count()/1000 << " us" << std::endl;

    return 0;
}