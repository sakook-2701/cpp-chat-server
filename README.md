# 🚀 Concurrent TCP Chat Server in C++

## 📌 Overview
A multithreaded client-server chat application built using C++ and TCP sockets.  
The server handles multiple clients concurrently, enabling real-time communication with username-based messaging and persistent chat logging.

---

## 🎯 Key Highlights
- ⚡ Concurrent multi-client handling using threads
- 🌐 TCP socket-based communication
- 👤 Username-based identification
- 📝 Persistent chat logging to file
- 🔄 Real-time message broadcasting
- 🧠 Backend-focused system design

---

## 🛠️ Tech Stack
- **Language:** C++
- **Concepts:** Socket Programming, Multithreading, File Handling
- **Protocol:** TCP/IP

---

## 🏗️ Architecture
- Client-Server model
- Each client handled in a separate thread
- Central server manages communication and broadcasting

---

## ▶️ How to Run

### 🔧 Compile
```bash
g++ server.cpp -o server -pthread
g++ client.cpp -o client -pthread