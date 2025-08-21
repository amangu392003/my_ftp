/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Mon, Mar, 2025                                                     *
 * Title           - B-NWP-400-BAR-4-1-myftp-aman.gupta-ashok-kumar-gupta               *
 * Description     -                                                                    *
 *     server                                                                           *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       _|_|_|_|  _|_|_|    _|_|_|  _|_|_|_|_|  _|_|_|_|    _|_|_|  _|    _|           *
 *       _|        _|    _|    _|        _|      _|        _|        _|    _|           *
 *       _|_|_|    _|_|_|      _|        _|      _|_|_|    _|        _|_|_|_|           *
 *       _|        _|          _|        _|      _|        _|        _|    _|           *
 *       _|_|_|_|  _|        _|_|_|      _|      _|_|_|_|    _|_|_|  _|    _|           *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "server.hpp"
#include <iostream>
#include <poll.h>
#include <cstring>

FTPServer::FTPServer(int port) : port(port) {
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << port << std::endl;
}

FTPServer::~FTPServer() {
    close(server_fd);
}

void FTPServer::run() {
    struct pollfd fds[MAX_CLIENTS];
    int nfds = 1;
    fds[0].fd = server_fd;
    fds[0].events = POLLIN;

    while (true) {
        int poll_count = poll(fds, nfds, -1);
        if (poll_count < 0) {
            perror("Poll failed");
            break;
        }

        for (int i = 0; i < nfds; i++) {
            if (fds[i].revents & POLLIN) {
                if (fds[i].fd == server_fd) {
                    socklen_t addr_len = sizeof(address);
                    int client_fd = accept(server_fd, (struct sockaddr*)&address, &addr_len);

                    if (client_fd >= 0) {
                        if (nfds < MAX_CLIENTS) {
                            std::cout << "New client connected\n";
                            fds[nfds].fd = client_fd;
                            fds[nfds].events = POLLIN;
                            nfds++;

                            const char* welcome_message = "220 FTP Server Ready\r\n";
                            send(client_fd, welcome_message, strlen(welcome_message), 0);
                        } else {
                            const char* msg = "421 Too many connections. Try again later.\r\n";
                            send(client_fd, msg, strlen(msg), 0);
                            close(client_fd);
                        }
                    }
                } else {
                    char buffer[1024] = {0};
                    int bytes_read = recv(fds[i].fd, buffer, sizeof(buffer) - 1, 0);

                    if (bytes_read <= 0) {
                        std::cout << "Client disconnected\n";
                        close(fds[i].fd);
                        for (int j = i; j < nfds - 1; j++) {
                            fds[j] = fds[j + 1];
                        }
                        nfds--;
                        i--;
                    } else {
                        buffer[bytes_read] = '\0';
                        FTPCommands ftp_command(fds[i].fd);
                        ftp_command.handle_command(buffer);
                    }
                }
            }
        }
    }
}