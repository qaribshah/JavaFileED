#include "Editor.h"
#include "FileManagement.h"
#include "TextEditor.h"
#include "SyntaxChecking.h"
#include "Encrypt.h"
#include <iostream>
#include <limits>

using namespace std;

/**
 * Constructor: Initialize all components
 */
Editor::Editor() {
    fileManager = new FileManagement();
    textEditor = new TextEditor();
    syntaxChecker = new SyntaxChecking();
    encryptor = new Encrypt();
    currentFilePath = "";
}

/**
 * Destructor: Clean up dynamically allocated objects
 */
Editor::~Editor() {
    delete fileManager;
    delete textEditor;
    delete syntaxChecker;
    delete encryptor;
}

/**
 * Display the main menu to the user
 */
void Editor::displayMenu() {
    cout << "\n=================================" << endl;
    cout << "   JAVA FILE EDITOR MENU" << endl;
    cout << "=================================" << endl;
    cout << "1. Create New Java File" << endl;
    cout << "2. Edit Existing File" << endl;
    cout << "3. Save Current File" << endl;
    cout << "4. Delete File" << endl;
    cout << "5. Check Syntax" << endl;
    cout << "6. Encrypt File" << endl;
    cout << "7. Decrypt File" << endl;
    cout << "8. Exit" << endl;
    cout << "=================================" << endl;
    cout << "Enter your choice: ";
}

/**
 * Get and validate user menu choice
 */
int Editor::getUserChoice() {
    int choice;
    cin >> choice;
    
    // Clear input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    return choice;
}

/**
 * Get user input as a string
 */
string Editor::getUserInput() {
    string input;
    getline(cin, input);
    return input;
}

/**
 * Main application loop
 */
void Editor::run() {
    int choice;
    bool running = true;
    
    cout << "Welcome to Java File Editor!" << endl;
    
    while (running) {
        displayMenu();
        choice = getUserChoice();
        
        switch (choice) {
            case 1:
                handleCreateFile();
                break;
            case 2:
                handleEditFile();
                break;
            case 3:
                handleSaveFile();
                break;
            case 4:
                handleDeleteFile();
                break;
            case 5:
                handleCheckSyntax();
                break;
            case 6:
                handleEncryptFile();
                break;
            case 7:
                handleDecryptFile();
                break;
            case 8:
                cout << "\nThank you for using Java File Editor. Goodbye!" << endl;
                running = false;
                break;
            default:
                cout << "\nInvalid choice! Please enter a number between 1 and 8." << endl;
        }
    }
}

/**
 * Handle creating a new Java file
 */
void Editor::handleCreateFile() {
    cout << "\nEnter filename With full path (with .java extension): ";
    string filename = getUserInput();
    
    // Validate .java extension
    if (filename.length() < 5 || filename.substr(filename.length() - 5) != ".java") {
        cout << "Error: Filename must have .java extension!" << endl;
        return;
    }
    
    if (fileManager->createFile(filename)) {
        currentFilePath = filename;
        cout << "File '" << filename << "' created successfully!" << endl;
    } else {
        cout << "Error: Could not create file!" << endl;
    }
}

/**
 * Handle editing an existing file
 */
void Editor::handleEditFile() {
    cout << "\nEnter file path to edit: ";
    string filepath = getUserInput();
    
    if (!fileManager->fileExists(filepath)) {
        cout << "Error: File does not exist!" << endl;
        return;
    }
    
    currentFilePath = filepath;
    // Pass FileManagement pointer to TextEditor (association/dependency)
    textEditor->editFile(filepath, fileManager);
    
    // Automatically save after editing
    string content = textEditor->getBuffer();
    if (fileManager->saveFile(filepath, content)) {
        cout << "File saved successfully!" << endl;
    } else {
        cout << "Error: Could not save file!" << endl;
    }
}

/**
 * Handle saving current file
 */
void Editor::handleSaveFile() {
    if (currentFilePath.empty()) {
        cout << "\nNo file currently open. Please create or edit a file first." << endl;
        return;
    }
    
    string content = textEditor->getBuffer();
    if (content.empty()) {
        cout << "\nBuffer is empty. Nothing to save." << endl;
        return;
    }
    
    if (fileManager->saveFile(currentFilePath, content)) {
        cout << "\nFile saved successfully to: " << currentFilePath << endl;
    } else {
        cout << "\nError: Could not save file!" << endl;
    }
}

/**
 * Handle deleting a file
 */
void Editor::handleDeleteFile() {
    cout << "\nEnter file path to delete: ";
    string filepath = getUserInput();
    
    if (!fileManager->fileExists(filepath)) {
        cout << "Error: File does not exist!" << endl;
        return;
    }
    
    cout << "Are you sure you want to delete '" << filepath << "'? (y/n): ";
    string confirm = getUserInput();
    
    if (confirm == "y" || confirm == "Y") {
        if (fileManager->deleteFile(filepath)) {
            cout << "File deleted successfully!" << endl;
            if (currentFilePath == filepath) {
                currentFilePath = "";
                textEditor->clearBuffer();
            }
        } else {
            cout << "Error: Could not delete file!" << endl;
        }
    } else {
        cout << "File deletion cancelled." << endl;
    }
}

/**
 * Handle syntax checking
 */
void Editor::handleCheckSyntax() {
    cout << "\nEnter file path to check: ";
    string filepath = getUserInput();
    
    if (!fileManager->fileExists(filepath)) {
        cout << "Error: File does not exist!" << endl;
        return;
    }
    
    vector<string> errors = syntaxChecker->checkSyntax(filepath);
    
    if (errors.empty()) {
        cout << "\n✓ Syntax is correct!" << endl;
    } else {
        cout << "\n✗ Syntax errors found:" << endl;
        for (size_t i = 0; i < errors.size(); i++) {
            cout << "  " << (i + 1) << ". " << errors[i] << endl;
        }
    }
}

/**
 * Handle file encryption
 */
void Editor::handleEncryptFile() {
    cout << "\nEnter file path to encrypt (.java file): ";
    string filepath = getUserInput();
    
    if (!fileManager->fileExists(filepath)) {
        cout << "Error: File does not exist!" << endl;
        return;
    }
    
    // Validate .java extension
    if (filepath.length() < 5 || filepath.substr(filepath.length() - 5) != ".java") {
        cout << "Error: File must have .java extension!" << endl;
        return;
    }
    
    if (encryptor->encryptFile(filepath)) {
        cout << "File encrypted successfully! Original .java file deleted." << endl;
        cout << "Encrypted file: " << filepath.substr(0, filepath.length() - 5) << ".enc" << endl;
        if (currentFilePath == filepath) {
            currentFilePath = "";
            textEditor->clearBuffer();
        }
    } else {
        cout << "Error: Could not encrypt file!" << endl;
    }
}

/**
 * Handle file decryption
 */
void Editor::handleDecryptFile() {
    cout << "\nEnter file path to decrypt (.enc file): ";
    string filepath = getUserInput();
    
    if (!fileManager->fileExists(filepath)) {
        cout << "Error: File does not exist!" << endl;
        return;
    }
    
    // Validate .enc extension
    if (filepath.length() < 4 || filepath.substr(filepath.length() - 4) != ".enc") {
        cout << "Error: File must have .enc extension!" << endl;
        return;
    }
    
    if (encryptor->decryptFile(filepath)) {
        cout << "File decrypted successfully! Original .enc file deleted." << endl;
        cout << "Decrypted file: " << filepath.substr(0, filepath.length() - 4) << ".java" << endl;
    } else {
        cout << "Error: Could not decrypt file!" << endl;
    }
}
