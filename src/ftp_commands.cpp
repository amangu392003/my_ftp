/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Mon, Mar, 2025                                                     *
 * Title           - B-NWP-400-BAR-4-1-myftp-aman.gupta-ashok-kumar-gupta               *
 * Description     -                                                                    *
 *     ftp_commands                                                                     *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       ▄▀▀█▄▄▄▄  ▄▀▀▄▀▀▀▄  ▄▀▀█▀▄    ▄▀▀▀█▀▀▄  ▄▀▀█▄▄▄▄  ▄▀▄▄▄▄   ▄▀▀▄ ▄▄             *
 *      ▐  ▄▀   ▐ █   █   █ █   █  █  █    █  ▐ ▐  ▄▀   ▐ █ █    ▌ █  █   ▄▀            *
 *        █▄▄▄▄▄  ▐  █▀▀▀▀  ▐   █  ▐  ▐   █       █▄▄▄▄▄  ▐ █      ▐  █▄▄▄█             *
 *        █    ▌     █          █        █        █    ▌    █         █   █             *
 *       ▄▀▄▄▄▄    ▄▀        ▄▀▀▀▀▀▄   ▄▀        ▄▀▄▄▄▄    ▄▀▄▄▄▄▀   ▄▀  ▄▀             *
 *       █    ▐   █         █       █ █          █    ▐   █     ▐   █   █               *
 *       ▐        ▐         ▐       ▐ ▐          ▐        ▐         ▐   ▐               *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "ftp_commands.hpp"
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <cstring>
#include <unistd.h>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <dirent.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

FTPCommands::FTPCommands(int client_fd) : client_fd(client_fd), data_fd(-1) {}

FTPCommands::~FTPCommands() {
    close(client_fd);
}

void FTPCommands::handle_command(const std::string& command) {
    std::istringstream stream(command);
    std::string line;

    while (std::getline(stream, line)) {
        line = trim(line);  // Trim unnecessary whitespace/newlines
        if (line.empty()) continue;  // Skip empty lines

        std::string cmd = line.substr(0, line.find(' '));
        std::string args = (line.find(' ') != std::string::npos) ? line.substr(line.find(' ') + 1) : "";

        if (!authenticated && cmd != "USER" && cmd != "PASS") {
            send_response("530 Not logged in.\r\n");  // Block any commands until logged in
        } else if (cmd == "USER") {
            handle_user(args);
        } else if (cmd == "PASS") {
            handle_pass(args);
        } else if (cmd == "PWD") {
            handle_pwd();
        } else if (cmd == "CWD") {
            handle_cwd(args);
        } else if (cmd == "CDUP") {
            handle_cdup();
        } else if (cmd == "LIST") {
            handle_list();
        } else if (cmd == "RETR") {
            handle_retr(args);
        } else if (cmd == "STOR") {
            handle_stor(args);
        } else if (cmd == "DELE") {
            handle_dele(args);
        } else if (cmd == "QUIT") {
            handle_quit();
        } else if (cmd == "HELP") {
            handle_help();
        } else if (cmd == "NOOP") {
            handle_noop();
        } else if (cmd == "TYPE") {
            handle_type(args);
        } else if (cmd == "PORT") {
            handle_port(args);
        } else if (cmd == "PASV") {
            handle_pasv();
        } else {
            send_response("502 Command not implemented.\r\n");
        }
    }
}

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \r\n");
    size_t last = str.find_last_not_of(" \r\n");
    return (first == std::string::npos || last == std::string::npos) ? "" : str.substr(first, last - first + 1);
}

void FTPCommands::handle_user(const std::string& args) {
    static std::string username = "";

    username += trim(args);

    if (username == "anonymous") {
        send_response("331 User name okay, need password.\r\n");
    } else {
        send_response("530 Invalid username.\r\n");
    }
}

void FTPCommands::handle_pass(const std::string& args) {
    if (!authenticated) {
        if (args.empty()) {
            authenticated = true;
            send_response("230 User logged in, proceed.\r\n");
        } else {
            send_response("530 Login incorrect.\r\n");
        }
    } else {
        send_response("503 Bad sequence of commands.\r\n");
    }
}

void FTPCommands::handle_pwd() {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        send_response("257 \"" + std::string(cwd) + "\" is the current directory.\r\n");
    } else {
        send_response("550 Failed to get current directory.\r\n");
    }
}

void FTPCommands::handle_cwd(const std::string& path) {
    if (chdir(path.c_str()) == 0) {
        send_response("250 Directory successfully changed.\r\n");
    } else {
        send_response("550 Failed to change directory.\r\n");
    }
}

void FTPCommands::handle_cdup() {
    if (chdir("..") == 0) {
        send_response("200 CDUP command successful.\r\n");
    } else {
        send_response("550 Failed to go to parent directory.\r\n");
    }
}

void FTPCommands::handle_list() {
    if (data_fd == -1) {
        send_response("425 Use PORT or PASV first.\r\n");
        return;
    }

    DIR *dir;
    struct dirent *entry;
    dir = opendir(".");

    if (dir == nullptr) {
        send_response("550 Failed to open directory.\r\n");
        return;
    }

    send_response("150 Here comes the directory listing.\r\n");
    std::string file_list;
    while ((entry = readdir(dir)) != nullptr) {
        file_list += entry->d_name;
        file_list += "\r\n";
    }
    closedir(dir);

    if (send(data_fd, file_list.c_str(), file_list.size(), 0) == -1) {
        perror("send (data) failed");
    }
    close(data_fd);
    data_fd = -1;

    send_response("226 Directory send OK.\r\n");
}

void FTPCommands::handle_retr(const std::string& filename) {
    if (data_fd == -1) {
        send_response("425 Use PORT or PASV first.\r\n");
        return;
    }

    int file_fd = open(filename.c_str(), O_RDONLY);
    if (file_fd < 0) {
        send_response("550 File not found.\r\n");
        return;
    }

    send_response("150 Opening data connection.\r\n");
    char buffer[1024];
    ssize_t bytes_read;
    while ((bytes_read = read(file_fd, buffer, sizeof(buffer))) > 0) {
        if (send(data_fd, buffer, bytes_read, 0) == -1) {
            perror("send (data) failed");
            break;
        }
    }
    close(file_fd);
    close(data_fd);
    data_fd = -1;

    send_response("226 Transfer complete.\r\n");
}

void FTPCommands::handle_stor(const std::string& filename) {
    if (data_fd == -1) {
        send_response("425 Use PORT or PASV first.\r\n");
        return;
    }

    int file_fd = open(filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (file_fd < 0) {
        send_response("550 Cannot create file.\r\n");
        return;
    }

    send_response("150 Ready to receive data.\r\n");
    char buffer[1024];
    ssize_t bytes_received;
    while ((bytes_received = recv(data_fd, buffer, sizeof(buffer), 0)) > 0) {
        if (write(file_fd, buffer, bytes_received) == -1) {
            perror("write failed");
            break;
        }
    }
    if (bytes_received == -1) {
        perror("recv (data) failed");
    }
    close(file_fd);
    close(data_fd);
    data_fd = -1;

    send_response("226 Transfer complete.\r\n");
}

void FTPCommands::handle_dele(const std::string& filename) {
    if (remove(filename.c_str()) == 0) {
        send_response("250 File deleted.\r\n");
    } else {
        send_response("550 File not found.\r\n");
    }
}

void FTPCommands::handle_quit() {
    send_response("221 Goodbye.\r\n");
    close(client_fd);
}

void FTPCommands::handle_help() {
    send_response("214 Available commands:\r\nUSER PASS CWD CDUP QUIT DELE PWD PASV PORT LIST RETR STOR HELP NOOP TYPE\r\n");
}

void FTPCommands::handle_noop() {
    send_response("200 Command okay.\r\n");
}

void FTPCommands::handle_type(const std::string& type) {
    if (type == "I") {
        send_response("200 Switching to Binary mode.\r\n");
    } else if (type == "A") {
        send_response("200 Switching to ASCII mode.\r\n");
    } else {
        send_response("500 Invalid type.\r\n");
    }
}

void FTPCommands::send_response(const std::string& message) {
    if (send(client_fd, message.c_str(), message.size(), 0) == -1) {
        perror("send (control) failed");
    }
}

void FTPCommands::handle_pasv() {
    send_response("502 PASV not implemented yet.\r\n");
}

void FTPCommands::handle_port(const std::string& args) {
    unsigned int p1, p2, ip1, ip2, ip3, ip4, port_num;

    if (sscanf(args.c_str(), "%u,%u,%u,%u,%u,%u", &ip1, &ip2, &ip3, &ip4, &p1, &p2) != 6) {
        send_response("501 Invalid PORT syntax.\r\n");
        return;
    }

    if (ip1 > 255 || ip2 > 255 || ip3 > 255 || ip4 > 255) {
        send_response("501 Invalid IP address.\r\n");
        return;
    }

    port_num = p1 * 256 + p2;

    std::string ip_address = std::to_string(ip1) + "." + std::to_string(ip2) + "." + std::to_string(ip3) + "." + std::to_string(ip4);

    data_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (data_fd == -1) {
        send_response("421 Failed to create data socket.\r\n");
        return;
    }

    struct sockaddr_in data_addr;
    memset(&data_addr, 0, sizeof(data_addr));
    data_addr.sin_family = AF_INET;
    data_addr.sin_port = htons(port_num);
    data_addr.sin_addr.s_addr = inet_addr(ip_address.c_str());

    if (connect(data_fd, (struct sockaddr*)&data_addr, sizeof(data_addr)) == -1) {
        send_response("421 Failed to connect to data port.\r\n");
        close(data_fd);
        data_fd = -1;
        return;
    }

    send_response("200 PORT command successful.\r\n");
}