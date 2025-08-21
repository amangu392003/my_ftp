/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Mon, Mar, 2025                                                     *
 * Title           - B-NWP-400-BAR-4-1-myftp-aman.gupta-ashok-kumar-gupta               *
 * Description     -                                                                    *
 *     ftp_commands                                                                     *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *         ░        ░       ░░        ░        ░        ░░      ░░  ░░░░  ░             *
 *         ▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒▒▒  ▒  ▒▒▒▒  ▒             *
 *         ▓      ▓▓▓       ▓▓▓▓▓  ▓▓▓▓▓▓▓  ▓▓▓▓      ▓▓▓  ▓▓▓▓▓▓▓        ▓             *
 *         █  ███████  ██████████  ███████  ████  ███████  ████  █  ████  █             *
 *         █        █  ███████        ████  ████        ██      ██  ████  █             *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#ifndef FTP_COMMANDS_HPP
#define FTP_COMMANDS_HPP
#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/socket.h>
#include <dirent.h>

std::string trim(const std::string& str);

class FTPCommands {
public:
    explicit FTPCommands(int client_fd);
    ~FTPCommands();

    void handle_command(const std::string& command);

private:
    int client_fd;
    bool authenticated = false;
    int data_fd;

    void handle_user(const std::string& args);
    void handle_pass(const std::string& args);
    void handle_pwd();
    void handle_cwd(const std::string& path);
    void handle_cdup();
    void handle_list();
    void handle_retr(const std::string& filename);
    void handle_stor(const std::string& filename);
    void handle_dele(const std::string& filename);
    void handle_quit();
    void handle_help();
    void handle_noop();
    void handle_type(const std::string& type);
    void handle_port(const std::string& args);
    void handle_pasv();
    void send_response(const std::string& message);
};

#endif // FTP_COMMANDS_HPP