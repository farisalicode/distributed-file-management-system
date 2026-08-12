#include "file_node.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

void FileList::push(FileRecord record) {
    auto node = std::make_unique<Node>(std::move(record));
    node->next = std::move(head_);
    head_ = std::move(node);
    ++size_;
}

bool FileList::remove(const std::string &hash) {
    Node *previous = nullptr;
    Node *current = head_.get();

    while (current) {
        if (current->record.hash == hash) {
            if (previous) {
                previous->next = std::move(current->next);
            } else {
                head_ = std::move(current->next);
            }

            --size_;
            return true;
        }

        previous = current;
        current = current->next.get();
    }

    return false;
}

FileRecord *FileList::find(const std::string &hash) {
    Node *current = head_.get();

    while (current) {
        if (current->record.hash == hash) {
            return &current->record;
        }

        current = current->next.get();
    }

    return nullptr;
}

const FileRecord *FileList::find(const std::string &hash) const {
    const Node *current = head_.get();

    while (current) {
        if (current->record.hash == hash) {
            return &current->record;
        }

        current = current->next.get();
    }

    return nullptr;
}

std::vector<FileRecord> FileList::values() const {
    std::vector<FileRecord> result;
    result.reserve(size_);

    const Node *current = head_.get();

    while (current) {
        result.push_back(current->record);
        current = current->next.get();
    }

    return result;
}

FileNode::FileNode(int id, std::string root)
    : id_(id), root_(std::move(root)) {
    std::error_code ec;
    fs::create_directories(root_, ec);
}

std::string FileNode::objectPath(const std::string &hash) const {
    if (hash.empty()) {
        return {};
    }

    return (fs::path(root_) / (hash + ".obj")).string();
}

bool FileNode::store(
    const std::string &sourcePath,
    FileRecord &record
) {
    std::ifstream input(sourcePath, std::ios::binary | std::ios::ate);

    if (!input) {
        return false;
    }

    const auto sourceSize = input.tellg();
    if (sourceSize < 0) {
        return false;
    }

    input.seekg(0);

    const std::string destination = objectPath(record.hash);
    if (destination.empty()) {
        return false;
    }

    std::ofstream output(destination, std::ios::binary | std::ios::trunc);

    if (!output) {
        return false;
    }

    output << input.rdbuf();

    if (!output) {
        return false;
    }

    record.path = destination;
    record.size = static_cast<std::uint64_t>(sourceSize);

    files_.push(record);
    return true;
}

bool FileNode::retrieve(
    const std::string &hash,
    const std::string &destination
) {
    const FileRecord *record = find(hash);

    if (!record) {
        return false;
    }

#ifdef _WIN32
    if (CopyFileA(
            record->path.c_str(),
            destination.c_str(),
            FALSE)) {
        return true;
    }
#endif

    std::ifstream input(record->path, std::ios::binary);
    std::ofstream output(destination, std::ios::binary | std::ios::trunc);

    if (!input || !output) {
        return false;
    }

    output << input.rdbuf();
    return static_cast<bool>(output);
}

bool FileNode::remove(const std::string &hash) {
    const FileRecord *record = find(hash);

    if (!record) {
        return false;
    }

    std::error_code ec;
    const bool removed = fs::remove(record->path, ec);

    if (removed && !ec) {
        return files_.remove(hash);
    }

    return false;
}

FileRecord *FileNode::find(const std::string &hash) {
    return files_.find(hash);
}

const FileRecord *FileNode::find(const std::string &hash) const {
    return files_.find(hash);
}

std::vector<FileRecord> FileNode::list() const {
    return files_.values();
}
