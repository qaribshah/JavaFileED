#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H

#include <string>
using namespace std;

// Forward declaration
class FileManagement;

/**
 * TextEditor Class
 * Manages text editing buffer and handles line-by-line input
 * Supports special termination sequence (%%##) to finish editing
 * Uses FileManagement through association (dependency) for file operations
 */
class TextEditor {
private:
    string buffer;
    const string TERMINATION_SEQUENCE = "%%##";
    
public:
    // Constructor
    TextEditor();
    
    // Core editing methods (takes FileManagement pointer for association)
    void editFile(string path, FileManagement* fm);
    void addLine(string line);
    string getBuffer() const;
    void clearBuffer();
    bool isTerminationSequence(string line) const;
};

#endif // TEXTEDITOR_H
