#include "TextEditor.h"
#include "FileManagement.h"
#include <iostream>
using namespace std;

/**
 * Constructor: Initialize empty buffer
 */
TextEditor::TextEditor() : buffer("") {}

/**
 * Edit a file by reading line-by-line input from user
 * Continues until termination sequence (%%##) is entered
 * Uses FileManagement for file operations (association/dependency)
 * @param path Path to the file being edited
 * @param fm Pointer to FileManagement object (dependency injection)
 */
void TextEditor::editFile(string path, FileManagement* fm) {
    clearBuffer();
    
    cout << "\n========================================" << endl;
    cout << "   TEXT EDITOR - " << path << endl;
    cout << "========================================" << endl;
    cout << "Enter your Java code line by line." << endl;
    cout << "Type '%%##' on a new line to finish editing." << endl;
    cout << "----------------------------------------" << endl;
    
    string line;
    int lineNumber = 1;
    
    while (true) {
        cout << lineNumber << ": ";
        getline(cin, line);
        
        if (isTerminationSequence(line)) {
            cout << "========================================" << endl;
            cout << "Editing complete!" << endl;
            break;
        }
        
        addLine(line);
        lineNumber++;
    }
}

/**
 * Add a line to the buffer
 * @param line Line of text to add
 */
void TextEditor::addLine(string line) {
    buffer += line + "\n";
}

/**
 * Get the current buffer contents
 * @return String containing all buffered text
 */
string TextEditor::getBuffer() const {
    return buffer;
}

/**
 * Clear the buffer (reset to empty)
 */
void TextEditor::clearBuffer() {
    buffer = "";
}

/**
 * Check if a line is the termination sequence
 * @param line Line to check
 * @return true if line matches termination sequence
 */
bool TextEditor::isTerminationSequence(string line) const {
    return line == TERMINATION_SEQUENCE;
}
