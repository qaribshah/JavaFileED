#ifndef EDITOR_H
#define EDITOR_H

#include <string>
using namespace std;

// Forward declarations
class FileManagement;
class TextEditor;
class SyntaxChecking;
class Encrypt;

/**
 * Editor Class
 * Main controller class for the Java File Editor application
 * Displays menu, handles user input, and coordinates between modules
 */
class Editor {
private:
    FileManagement* fileManager;
    TextEditor* textEditor;
    SyntaxChecking* syntaxChecker;
    Encrypt* encryptor;
    string currentFilePath;
    
public:
    // Constructor and Destructor
    Editor();
    ~Editor();
    
    // Core menu methods
    void displayMenu();
    int getUserChoice();
    void run();
    string getUserInput();
    
    // Feature handlers
    void handleCreateFile();
    void handleEditFile();
    void handleSaveFile();
    void handleDeleteFile();
    void handleCheckSyntax();
    void handleEncryptFile();
    void handleDecryptFile();
};

#endif // EDITOR_H
