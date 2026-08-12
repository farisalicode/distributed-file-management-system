#include "file_manager.h"

#include "hash.h"

#include <filesystem>

namespace fs = std::filesystem;

FileManager::FileManager(std::string storageRoot)
    : storageRoot_(std::move(storageRoot)) {

    std::error_code ec;
    fs::create_directories(storageRoot_, ec);

    // Start with a small logical storage ring.
    addNode();
    addNode();
    addNode();
}

void FileManager::addNode() {
    const int id = static_cast<int>(nodes_.size());

    const fs::path root =
        fs::path(storageRoot_) / ("node_" + std::to_string(id));

    nodes_.push_back(
        std::make_unique<FileNode>(id, root.string())
    );
}

std::size_t FileManager::selectNode(const std::string &hash) const {
    if (nodes_.empty()) {
        return 0;
    }

    const std::uint64_t value = fnv1a64(hash);
    return static_cast<std::size_t>(value % nodes_.size());
}

bool FileManager::addFile(
    const std::string &sourcePath,
    std::string &hashOut
) {
    hashOut = hashFile(sourcePath);

    if (hashOut.empty() || nodes_.empty()) {
        return false;
    }

    if (index_.find(hashOut)) {
        return true;
    }

    const std::size_t nodeIndex = selectNode(hashOut);
    FileRecord record;

    record.hash = hashOut;
    record.name = fs::path(sourcePath).filename().string();

    if (!nodes_[nodeIndex]->store(sourcePath, record)) {
        return false;
    }

    Location location;
    location.nodeId = static_cast<int>(nodeIndex);
    location.path = record.path;

    index_.insert(hashOut, location);
    return true;
}

const Location *FileManager::find(const std::string &hash) const {
    return index_.find(hash);
}

bool FileManager::retrieve(
    const std::string &hash,
    const std::string &destination
) {
    const Location *location = find(hash);

    if (!location ||
        location->nodeId < 0 ||
        location->nodeId >= static_cast<int>(nodes_.size())) {
        return false;
    }

    return nodes_[static_cast<std::size_t>(location->nodeId)]
        ->retrieve(hash, destination);
}

bool FileManager::remove(const std::string &hash) {
    const Location *location = find(hash);

    if (!location) {
        return false;
    }

    const int nodeId = location->nodeId;

    if (nodeId < 0 || nodeId >= static_cast<int>(nodes_.size())) {
        return false;
    }

    if (!nodes_[static_cast<std::size_t>(nodeId)]->remove(hash)) {
        return false;
    }

    return index_.erase(hash);
}

std::vector<FileRecord> FileManager::listAll() const {
    std::vector<FileRecord> result;

    for (const auto &node : nodes_) {
        auto files = node->list();
        result.insert(
            result.end(),
            files.begin(),
            files.end()
        );
    }

    return result;
}
