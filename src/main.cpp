#include "file_manager.h"

#include <iostream>
#include <string>
#include <vector>

static void printHelp() {
    std::cout
        << "\nCommands:\n"
        << "  help\n"
        << "  nodes\n"
        << "  add <file-path>\n"
        << "  find <hash>\n"
        << "  get <hash> <destination-path>\n"
        << "  remove <hash>\n"
        << "  list\n"
        << "  demo\n"
        << "  exit\n\n";
}

int main() {
    std::cout << "Distributed File Management System\n";

    FileManager manager("storage");

    std::cout
        << "Initialized "
        << manager.nodeCount()
        << " storage nodes.\n";

    printHelp();

    std::string command;

    while (std::cout << "> " && std::cin >> command) {
        if (command == "help") {
            printHelp();
        } else if (command == "nodes") {
            std::cout
                << "Storage nodes: "
                << manager.nodeCount()
                << '\n';
        } else if (command == "add") {
            std::string path;
            std::cin >> path;

            std::string hash;

            if (manager.addFile(path, hash)) {
                const Location *location = manager.find(hash);

                std::cout
                    << "Stored successfully.\n"
                    << "hash: " << hash << '\n';

                if (location) {
                    std::cout
                        << "node: " << location->nodeId << '\n'
                        << "object: " << location->path << '\n';
                }
            } else {
                std::cout << "Failed to store file.\n";
            }
        } else if (command == "find") {
            std::string hash;
            std::cin >> hash;

            const Location *location = manager.find(hash);

            if (!location) {
                std::cout << "File not found.\n";
                continue;
            }

            std::cout
                << "hash: " << hash << '\n'
                << "node: " << location->nodeId << '\n'
                << "object: " << location->path << '\n';
        } else if (command == "get") {
            std::string hash;
            std::string destination;

            std::cin >> hash >> destination;

            if (manager.retrieve(hash, destination)) {
                std::cout << "File retrieved.\n";
            } else {
                std::cout << "Retrieval failed.\n";
            }
        } else if (command == "remove") {
            std::string hash;
            std::cin >> hash;

            if (manager.remove(hash)) {
                std::cout << "File removed.\n";
            } else {
                std::cout << "File not found or removal failed.\n";
            }
        } else if (command == "list") {
            const auto files = manager.listAll();

            if (files.empty()) {
                std::cout << "No stored files.\n";
                continue;
            }

            for (const auto &file : files) {
                std::cout
                    << file.hash
                    << " | "
                    << file.name
                    << " | "
                    << file.size
                    << " bytes\n";
            }
        } else if (command == "demo") {
            std::cout
                << "\nData structure demo:\n"
                << "- File identifiers are generated from file contents.\n"
                << "- A hash selects a logical storage node.\n"
                << "- Each node keeps a linked list of stored records.\n"
                << "- The manager maintains a B-tree from hash to location.\n\n";
        } else if (command == "exit" || command == "quit") {
            break;
        } else {
            std::cout << "Unknown command. Type 'help'.\n";
        }
    }

    return 0;
}
