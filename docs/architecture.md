# Architecture

The project is organized around a small content-addressed storage model.

```text
                     +----------------+
                     |  FileManager   |
                     +-------+--------+
                             |
                     hash -> B-tree
                             |
              +--------------+--------------+
              |              |              |
              v              v              v
          FileNode 0     FileNode 1     FileNode 2
              |              |              |
          linked list    linked list    linked list
              |              |              |
           objects        objects        objects
```

## Content identifiers

A file is read and assigned a deterministic 64-bit FNV-1a identifier represented as hexadecimal text.

The hash is used as the logical identifier rather than the original filesystem path.

## Node routing

The file identifier is hashed again and reduced modulo the number of storage nodes to select a node.

This is a deliberately small routing mechanism that demonstrates the basic idea of distributing objects across storage locations.

## Linked-list storage

Each `FileNode` owns a custom singly linked list of `FileRecord` objects.

The list provides:

- insertion
- lookup by hash
- removal
- enumeration

This keeps the per-node storage index independent from STL associative containers.

## B-tree index

`FileManager` maintains a templated B-tree mapping:

```text
content hash -> storage location
```

The B-tree implementation supports:

- insertion
- search
- deletion
- node splitting
- generic key/value types

Deletion is intentionally implemented by rebuilding the tree after removing the selected key, keeping the implementation compact for this MVP.

## Windows integration

The storage layer uses the Windows API where available, including `CopyFileA` for object retrieval. Standard C++ filesystem APIs are used for directory management and portability of the surrounding code.

## Future extensions

A fuller implementation could add:

- cryptographic hashes
- configurable replication factor
- peer discovery
- consistent hashing
- network transport
- node failure recovery
- object replication
- persistent B-tree indexes
- concurrent requests
- chunked file storage
