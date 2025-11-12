#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <string>

int main() {
    int client = socket(AF_INET, SOCK_STREAM, 0);
    if (client < 0) {
        std::cerr << "socket() failed" << std::endl;
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(54000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "connect() failed" << std::endl;
        close(client);
        return 1;
    }
    std::cout << "Connected to server. Type messages and press Enter. Ctrl+C to exit." << std::endl;

    char buf[512];
    std::string line;
    while (std::getline(std::cin, line)) {
        if (send(client, line.c_str(), line.size(), 0) < 0) {
            std::cerr << "send() failed" << std::endl;
            break;
        }
        int bytes = recv(client, buf, sizeof(buf), 0);
        if (bytes > 0) {
            std::cout << "Echo: " << std::string(buf, buf + bytes) << std::endl;
        } else if (bytes == 0) {
            std::cout << "Server closed connection." << std::endl;
            break;
        } else {
            std::cerr << "recv() failed" << std::endl;
            break;
        }
    }

    close(client);
    return 0;
}