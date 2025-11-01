#ifndef FILEMANAGEMENT_H
#define FILEMANAGEMENT_H

#include <string>
using namespace std;

/**
 * FileManagement Class (Base Class)
 * Handles all file I/O operations including create, read, save, and delete
 * Can be inherited by specialized file management classes
 */
class FileManagement {
protected:  // Changed to protected so derived classes can access
    string currentPath;
    
public:
    // Constructor
    FileManagement();
    
    // Virtual destructor for proper cleanup in inheritance
    virtual ~FileManagement();
    
    // Virtual file operation methods (can be overridden by derived classes)
    virtual bool createFile(string filename);
    virtual bool saveFile(string path, string content);
    virtual bool deleteFile(string path);
    virtual string readFile(string path);
    virtual bool fileExists(string path);
    
    // Getters and setters
    string getCurrentPath() const;
    void setCurrentPath(string path);
};

#endif // FILEMANAGEMENT_H
