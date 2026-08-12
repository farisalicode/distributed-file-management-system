#ifndef FILE_NODE_H
#define FILE_NODE_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

struct FileRecord {
    std::string hash;
    std::string name;
    std::string path;
    std::uint64_t size = 0;
};

class FileList {
private:
    struct Node {
        FileRecord record;
        std::unique_ptr<Node> next;

        explicit Node(FileRecord value)
            : record(std::move(value)) {}
    };

    std::unique_ptr<Node> head_;
    std::size_t size_ = 0;

public:
    void push(FileRecord record);
    bool remove(const std::string &hash);
    FileRecord *find(const std::string &hash);
    const FileRecord *find(const std::string &hash) const;
    std::vector<FileRecord> values() const;
    std::size_t size() const { return size_; }
};

class FileNode {
public:
    FileNode(int id, std::string root);

    int id() const { return id_; }
    const std::string &root() const { return root_; }

    bool store(const std::string &sourcePath, FileRecord &record);
    bool retrieve(const std::string &hash, const std::string &destination);
    bool remove(const std::string &hash);

    FileRecord *find(const std::string &hash);
    const FileRecord *find(const std::string &hash) const;

    std::vector<FileRecord> list() const;

private:
    int id_;
    std::string root_;
    FileList files_;

    std::string objectPath(const std::string &hash) const;
};

#endif
