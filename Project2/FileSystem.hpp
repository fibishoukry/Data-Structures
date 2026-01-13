// FileSystem.hpp
#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP

#include <string>
#include <vector>
#include <sstream>

class FileSystemNode {
public:
    std::string name;
    bool isDirectory;
    std::string path;
    FileSystemNode* parent;
    std::vector<FileSystemNode*> children;

    FileSystemNode(std::string name, bool isDir);
    ~FileSystemNode();

    std::string getPath() { return path; }

private:
};

class FileSystem {
private:

public:
    FileSystemNode* root;
    FileSystemNode* currentDirectory;
    FileSystemNode* rootNode;

    FileSystem();
    ~FileSystem();

    FileSystemNode* getRootNode();
    void mkdir(const std::string& name);
    void touch(const std::string& name);
    std::string ls();
    void cd(const std::string& path);
    void rm(const std::string& name);
    std::string pwd();
    std::string tree();

    FileSystemNode* find(const std::string& name);
    FileSystemNode* findNode(FileSystemNode* startNode, const std::string& name);
    void cp(const std::string& sourcePath, const std::string& destPath);

    void copyFileContents(FileSystemNode* sourceNode, const std::string& destPath);
    void copyDirectoryContents(FileSystemNode* sourceNode, const std::string& destPath);
    void createDirectory(const std::string& path);
    void createFile(const std::string& path);

    std::string getParentPath(const std::string& path);

    FileSystemNode* copyNode(FileSystemNode* src, FileSystemNode* destParent, const std::string& newName);
    std::string displayTree(FileSystemNode* node, std::string indent);
};

#endif // FILESYSTEM_HPP