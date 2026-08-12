#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "btree.h"
#include "file_node.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

struct Location {
    int nodeId = -1;
    std::string path;
};

class FileManager {
public:
    explicit FileManager(std::string storageRoot);

    void addNode();
    std::size_t nodeCount() const { return nodes_.size(); }

    bool addFile(const std::string &sourcePath, std::string &hashOut);
    const Location *find(const std::string &hash) const;
    bool retrieve(const std::string &hash, const std::string &destination);
    bool remove(const std::string &hash);

    std::vector<FileRecord> listAll() const;

private:
    std::string storageRoot_;
    std::vector<std::unique_ptr<FileNode>> nodes_;

    // B-tree maps content identifiers to their storage location.
    BTree<std::string, Location, 3> index_;

    std::size_t selectNode(const std::string &hash) const;
};

#endif
