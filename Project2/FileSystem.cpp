#include "FileSystem.hpp"
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <algorithm>

// Constructor for FileSystemNode
FileSystemNode::FileSystemNode(std::string name, bool isDir)
    : name(name), isDirectory(isDir), parent(nullptr) {}

// Destructor to clean up child nodes recursively
FileSystemNode::~FileSystemNode() {
    for(auto child : children) {
        delete child;
    }
}

// Constructor initializes the file system with a root directory
FileSystem::FileSystem() {
    root = new FileSystemNode("/", true); // Root directory is always a directory
    currentDirectory = root;  // Initially, the current directory is the root
}

// Destructor cleans up the entire file system tree
FileSystem::~FileSystem() {
    delete root;  // Delete the root node, which will recursively delete all children
}

// Create a new directory inside the current directory
void FileSystem::mkdir(const std::string& name) {
    if(name.empty()) {
        throw std::runtime_error("Invalid directory name");
    }
    // Check if the directory already exists
    for(auto child : currentDirectory->children) {
        if(child->name == name) {
            throw std::runtime_error("File or directory already exists");
        }
    }

    // Create new directory
    FileSystemNode* newDir = new FileSystemNode(name, true);  // Directory flag is true
    newDir->parent = currentDirectory;
    currentDirectory->children.push_back(newDir);  // Add to current directory's children
}

// Create a new file inside the current directory
void FileSystem::touch(const std::string& name) {
    if(name.empty()) {
        throw std::runtime_error("Invalid file name");
    }
    // Check if the file already exists
    for(auto child : currentDirectory->children) {
        if(child->name == name) {
            throw std::runtime_error("File already exists");
        }
    }

    // Create new file
    FileSystemNode* newFile = new FileSystemNode(name, false);  // File flag is false
    newFile->parent = currentDirectory;
    currentDirectory->children.push_back(newFile);  // Add to current directory's children
}

// List contents of the current directory
std::string FileSystem::ls() {
    std::stringstream ss;
    for(auto child : currentDirectory->children) {
        ss << child->name << (child->isDirectory ? "/" : "") << "\n";  // Append "/" if directory
    }
    return ss.str();
}

// Change the current directory to the specified path
void FileSystem::cd(const std::string& path) {
    FileSystemNode* targetDir = nullptr;

    // Special case for root directory "/"
    if (path == "/") {
        targetDir = root;  // Go to the root directory
    }
    // Handle the special case for ".." (parent directory)
    else if (path == "..") {
        if (currentDirectory->parent) {
            currentDirectory = currentDirectory->parent;  // Go up to the parent directory
            return;
        } else {
            throw std::runtime_error("Already at the root directory, cannot go up further");
        }
    }

    // Handle absolute path (starting with '/')
    if (!targetDir && path[0] == '/') {
        targetDir = findNode(root, path.substr(1));  // Remove leading '/' and search from root
    } 
    // Handle relative path (search within the current directory)
    else if (!targetDir) {
        targetDir = findNode(currentDirectory, path);
    }

    // If found, update the current directory
    if (targetDir && targetDir->isDirectory) {
        currentDirectory = targetDir;
    } else {
        throw std::runtime_error("Directory not found");
    }
}

// Remove a file or directory from the current directory
void FileSystem::rm(const std::string& name) {
    for(auto it = currentDirectory->children.begin(); it != currentDirectory->children.end(); ++it) {
        if((*it)->name == name) {
            delete *it;  // Delete the node
            currentDirectory->children.erase(it);  // Remove it from the list of children
            return;
        }
    }
    throw std::runtime_error("File or directory not found");
}

// Get the full path of the current directory
std::string FileSystem::pwd() {
    if(currentDirectory == root) {
        return "/";
    }
    std::string path = "";
    FileSystemNode* node = currentDirectory;
    while(node && node != root) {
        path = "/" + node->name + path;
        node = node->parent;
    }
    return path + "/";
}

// Function to copy a file or directory from source path to destination path
void FileSystem::cp(const std::string& source, const std::string& destination) {
    // Find the source node
    FileSystemNode* srcNode = find(source);
    if (!srcNode) {
        throw std::runtime_error("Source not found");
    }

    FileSystemNode* destParent = nullptr;
    bool isDestinationDirectory = destination.back() == '/'; // Check if destination ends with "/"

    // Handle the root directory explicitly
    if (destination == "/") {
        destParent = root;  // Root directory is the destination parent
    } else if (destination[0] == '/') {
        // Absolute path
        destParent = findNode(root, destination.substr(1)); // Look for node after '/'
    } else {
        // Relative path
        destParent = findNode(currentDirectory, destination);
    }

    // If destination doesn't exist and it's supposed to be a directory
    if (!destParent) {
        if (isDestinationDirectory) {
            throw std::runtime_error("Destination directory not found");
        } else {
            // Handle the destination as a file
            FileSystemNode* parent = root;  // Default parent is root
            if (destination[0] != '/') {
                size_t lastSlash = destination.find_last_of('/');
                if (lastSlash != std::string::npos) {
                    std::string dirPath = destination.substr(0, lastSlash);
                    parent = findNode(currentDirectory, dirPath);
                    if (!parent || !parent->isDirectory) {
                        throw std::runtime_error("Parent directory does not exist");
                    }
                }
            }

            // Ensure that a file with the same name doesn't already exist
            for (auto child : parent->children) {
                if (child->name == destination.substr(destination.find_last_of('/') + 1)) {
                    throw std::runtime_error("A file or directory with the same name already exists at destination");
                }
            }

            // Allocate memory for the new file and copy its content
            FileSystemNode* copiedNode = copyNode(srcNode, parent, destination.substr(destination.find_last_of('/') + 1));
            if (!copiedNode) {
                throw std::runtime_error("Memory allocation failed during copy operation");
            }
            parent->children.push_back(copiedNode);
            return; // Successfully copied as a file
        }
    }

    // Destination is a directory, perform the usual directory copy
    if (destParent->isDirectory) {
        for (auto child : destParent->children) {
            if (child->name == srcNode->name) {
                throw std::runtime_error("File or directory with the same name already exists in destination");
            }
        }

        FileSystemNode* copiedNode = copyNode(srcNode, destParent, srcNode->name);
        if (!copiedNode) {
            throw std::runtime_error("Memory allocation failed during copy operation");
        }
        destParent->children.push_back(copiedNode);
    } else {
        throw std::runtime_error("Destination is not a directory");
    }
}

// Recursive helper function to perform a deep copy of files and directories
FileSystemNode* FileSystem::copyNode(FileSystemNode* source, FileSystemNode* destParent, const std::string& newName) {
    FileSystemNode* copy = new FileSystemNode(newName, source->isDirectory);
    copy->parent = destParent;
    
    // If it's a directory, recursively copy its children
    if (source->isDirectory) {
        for (auto child : source->children) {
            FileSystemNode* childCopy = copyNode(child, copy, child->name); // Recursive copy of children
            copy->children.push_back(childCopy);
        }
    }
    
    return copy;
}

// Find a node recursively within a given subtree
FileSystemNode* FileSystem::findNode(FileSystemNode* startNode, const std::string& path) {
    // Split the path into directories and filenames
    size_t slashPos = path.find('/');
    std::string currentDir = (slashPos == std::string::npos) ? path : path.substr(0, slashPos);
    std::string remainingPath = (slashPos == std::string::npos) ? "" : path.substr(slashPos + 1);

    // Search through the children of the current node
    for (auto child : startNode->children) {
        if (child->name == currentDir) {
            // If there's no remaining path, we've found the node
            if (remainingPath.empty()) {
                return child;
            }
            // Otherwise, recursively search in the child directory
            if (child->isDirectory) {
                return findNode(child, remainingPath);
            }
        }
    }

    // If not found, return nullptr
    return nullptr;
}

// Find a node starting from the root directory
FileSystemNode* FileSystem::find(const std::string& name) {
    // If the name starts with "/", it's an absolute path, so we start from the root
    if (name[0] == '/') {
        return findNode(root, name.substr(1));  // Remove the leading slash and search from the root
    } else {
        return findNode(currentDirectory, name);  // Search from the current directory for relative paths
    }
}

// Recursively display the tree structure of the file system
std::string FileSystem::displayTree(FileSystemNode* node, std::string indent) {
    std::stringstream ss;
    ss << indent << node->name << (node->isDirectory ? "/" : "") << "\n";
    if(node->isDirectory) {
        for(auto child : node->children) {
            ss << displayTree(child, indent + " ");
        }
    }
    return ss.str();
}

// Display the entire file system structure from the root
std::string FileSystem::tree() {
    return displayTree(root, "");
}