/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Mon, Mar, 2025                                                     *
 * Title           - B-NWP-400-BAR-4-1-myftp-aman.gupta-ashok-kumar-gupta               *
 * Description     -                                                                    *
 *     main                                                                             *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *             ███████╗██████╗ ██╗████████╗███████╗ ██████╗██╗  ██╗                     *
 *             ██╔════╝██╔══██╗██║╚══██╔══╝██╔════╝██╔════╝██║  ██║                     *
 *             █████╗  ██████╔╝██║   ██║   █████╗  ██║     ███████║                     *
 *             ██╔══╝  ██╔═══╝ ██║   ██║   ██╔══╝  ██║     ██╔══██║                     *
 *             ███████╗██║     ██║   ██║   ███████╗╚██████╗██║  ██║                     *
 *             ╚══════╝╚═╝     ╚═╝   ╚═╝   ╚══════╝ ╚═════╝╚═╝  ╚═╝                     *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */

#include "server.hpp"
#include <iostream>
#include <cstdlib>

void print_usage() {
    std::cout << "USAGE: ./myftp port path\n";
    std::cout << "port is the port number on which the server socket listens\n";
    std::cout << "path is the path to the home directory for the Anonymous user\n";
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        if (argc == 2 && std::string(argv[1]) == "help") {
            print_usage();
            return EXIT_SUCCESS;
        } else {
            std::cerr << "Error: Invalid arguments.\n";
            print_usage();
            return EXIT_FAILURE;
        }
    }

    int port = std::atoi(argv[1]);
    if (port <= 0) {
        std::cerr << "Error: Invalid port number.\n";
        return EXIT_FAILURE;
    }

    std::string home_directory = argv[2];

    FTPServer server(port);
    server.run();
    
    return EXIT_SUCCESS;
}
