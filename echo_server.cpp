#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <thread>
#include <string>

void handle_client(int client_sock, sockaddr_in client_addr) {
    char buf[512];
    std::cout << "Client connected: " << inet_ntoa(client_addr.sin_addr) << ":" << ntohs(client_addr.sin_port) << std::endl;
    int bytes;
    while ((bytes = recv(client_sock, buf, sizeof(buf), 0)) > 0) {
        std::string msg(buf, buf + bytes);
        std::cout << "[" << inet_ntoa(client_addr.sin_addr) << ":" << ntohs(client_addr.sin_port) << "] " << msg << std::endl;
        send(client_sock, buf, bytes, 0);
    }
    std::cout << "Client disconnected: " << inet_ntoa(client_addr.sin_addr) << ":" << ntohs(client_addr.sin_port) << std::endl;
    close(client_sock);
}

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return 1;
    }
    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(54000);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Bind failed" << std::endl;
        close(server);
        return 1;
    }
    if (listen(server, 10) < 0) {
        std::cerr << "Listen failed" << std::endl;
        close(server);
        return 1;
    }
    std::cout << "Echo server listening on port 54000..." << std::endl;

    while (true) {
        sockaddr_in client_addr{};
        socklen_t len = sizeof(client_addr);
        int client = accept(server, (sockaddr*)&client_addr, &len);
        if (client < 0) {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }
        std::thread(handle_client, client, client_addr).detach();
    }

    close(server);
    return 0;
}
