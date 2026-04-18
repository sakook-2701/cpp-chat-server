#include <iostream>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

void receiveMessages(int sock) {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(sock, buffer, sizeof(buffer), 0);

        if (bytes <= 0) break;

        cout << "\n" << buffer << endl;
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // Enter username
    string username;
    cout << "Enter username: ";
    getline(cin, username);

    send(sock, username.c_str(), username.length(), 0);

    thread t(receiveMessages, sock);

    string msg;
    while (true) {
        getline(cin, msg);

        if (msg == "exit") break;

        send(sock, msg.c_str(), msg.length(), 0);
    }

    close(sock);
    return 0;
}