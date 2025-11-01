#include "FileManagement.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sys/stat.h>

using namespace std;

/**
 * Constructor
 */
FileManagement::FileManagement() : currentPath("") {}

/**
 * Virtual Destructor for proper cleanup in inheritance hierarchy
 */
FileManagement::~FileManagement() {}

/**
 * Create a new file with the given filename
 * @param filename Name of the file to create
 * @return true if successful, false otherwise
 */
bool FileManagement::createFile(string filename) {
    ofstream file(filename);
    if (file.is_open()) {
        file.close();
        currentPath = filename;
        return true;
    }
    return false;
}

/**
 * Save content to a file at the specified path
 * @param path Path to the file
 * @param content Content to write to the file
 * @return true if successful, false otherwise
 */
bool FileManagement::saveFile(string path, string content) {
    ofstream file(path);
    if (file.is_open()) {
        file << content;
        file.close();
        currentPath = path;
        return true;
    }
    return false;
}

/**
 * Delete a file at the specified path
 * @param path Path to the file to delete
 * @return true if successful, false otherwise
 */
bool FileManagement::deleteFile(string path) {
    if (remove(path.c_str()) == 0) {
        if (currentPath == path) {
            currentPath = "";
        }
        return true;
    }
    return false;
}

/**
 * Read the entire contents of a file
 * @param path Path to the file to read
 * @return String containing file contents, or empty string if error
 */
string FileManagement::readFile(string path) {
    ifstream file(path);
    string content = "";
    
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            content += line + "\n";
        }
        file.close();
        currentPath = path;
    }
    
    return content;
}

/**
 * Check if a file exists at the specified path
 * @param path Path to the file
 * @return true if file exists, false otherwise
 */
bool FileManagement::fileExists(string path) {
    ifstream file(path);
    bool exists = file.good();
    file.close();
    return exists;
}

/**
 * Get the current file path
 * @return Current file path
 */
string FileManagement::getCurrentPath() const {
    return currentPath;
}

/**
 * Set the current file path
 * @param path Path to set
 */
void FileManagement::setCurrentPath(string path) {
    currentPath = path;
}

