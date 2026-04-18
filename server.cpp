#include <iostream>
#include <thread>
#include <vector>
#include <map>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <fstream>

using namespace std;

vector<int> clients;
map<int, string> usernames;

// Log messages to file
void logMessage(const string &msg) {
    ofstream file("chat_log.txt", ios::app);
    file << msg << endl;
}

void handleClient(int clientSocket) {
    char buffer[1024];

    // First message = username
    recv(clientSocket, buffer, sizeof(buffer), 0);
    string username(buffer);
    usernames[clientSocket] = username;

    cout << username << " joined\n";

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0) {
            cout << username << " left\n";
            close(clientSocket);
            break;
        }

        string message = username + ": " + string(buffer);

        cout << message << endl;
        logMessage(message); // save to file

        // Broadcast
        for (int client : clients) {
            if (client != clientSocket) {
                send(client, message.c_str(), message.length(), 0);
            }
        }
    }
}

int main() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);

    cout << "Server running on port 8080...\n";

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        clients.push_back(clientSocket);

        thread t(handleClient, clientSocket);
        t.detach();
    }

    return 0;
}