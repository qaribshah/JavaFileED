#include "SyntaxChecking.h"
#include <iostream>
#include <sstream>
#include <algorithm>
using namespace std;

/**
 * Constructor
 */
SyntaxChecking::SyntaxChecking() : FileManagement() {}

/**
 * Main method to check syntax of a Java file
 * Uses inherited readFile() method from FileManagement
 * @param filepath Path to the Java file
 * @return Vector of error messages (empty if no errors)
 */
vector<string> SyntaxChecking::checkSyntax(string filepath) {
    vector<string> errors;
    
    // Use inherited readFile() method
    string code = this->readFile(filepath);
    
    if (code.empty()) {
        errors.push_back("Error: Could not read file or file is empty");
        return errors;
    }
    
    // Extract filename from path
    string filename = extractFilenameWithoutPath(filepath);
    
    // Perform all syntax checks
    checkSemicolons(code, errors);
    checkClassName(filename, code, errors);
    checkSingleClass(code, errors);
    
    return errors;
}

/**
 * Check if code lines properly end with semicolons
 * @param code The source code to check
 * @param errors Vector to store error messages
 * @return true if check passes, false otherwise
 */
bool SyntaxChecking::checkSemicolons(string code, vector<string>& errors) {
    istringstream stream(code);
    string line;
    int lineNumber = 0;
    bool hasErrors = false;
    
    while (getline(stream, line)) {
        lineNumber++;
        line = trim(line);
        
        // Skip empty lines, comments, and non-code lines
        if (line.empty() || 
            line.substr(0, 2) == "//" || 
            line.substr(0, 2) == "/*" ||
            line.find("*/") != string::npos) {
            continue;
        }
        
        // Check if it's a code line that should end with semicolon
        if (isCodeLine(line)) {
            if (line[line.length() - 1] != ';') {
                errors.push_back("Missing semicolon at line " + to_string(lineNumber) + ": " + line);
                hasErrors = true;
            }
        }
    }
    
    return !hasErrors;
}

/**
 * Check if filename matches the class name
 * @param filename Name of the file
 * @param code The source code
 * @param errors Vector to store error messages
 * @return true if check passes, false otherwise
 */
bool SyntaxChecking::checkClassName(string filename, string code, vector<string>& errors) {
    // Remove .java extension from filename
    string expectedClassName = filename;
    if (filename.length() > 5 && filename.substr(filename.length() - 5) == ".java") {
        expectedClassName = filename.substr(0, filename.length() - 5);
    }
    
    // Extract actual class name from code
    string actualClassName = extractClassName(code);
    
    if (actualClassName.empty()) {
        errors.push_back("No class definition found in file");
        return false;
    }
    
    if (actualClassName != expectedClassName) {
        errors.push_back("Class name '" + actualClassName + "' does not match filename '" + expectedClassName + "'");
        return false;
    }
    
    return true;
}

/**
 * Check if only one class is defined in the file
 * @param code The source code
 * @param errors Vector to store error messages
 * @return true if check passes, false otherwise
 */
bool SyntaxChecking::checkSingleClass(string code, vector<string>& errors) {
    int classCount = 0;
    size_t pos = 0;
    
    // Count occurrences of "class" keyword
    while ((pos = code.find("class", pos)) != string::npos) {
        // Check if it's not part of another word
        bool isStandalone = true;
        
        // Check character before "class"
        if (pos > 0) {
            char before = code[pos - 1];
            if (isalnum(before) || before == '_') {
                isStandalone = false;
            }
        }
        
        // Check character after "class"
        if (pos + 5 < code.length()) {
            char after = code[pos + 5];
            if (isalnum(after) || after == '_') {
                isStandalone = false;
            }
        }
        
        if (isStandalone) {
            classCount++;
        }
        
        pos += 5;
    }
    
    if (classCount == 0) {
        errors.push_back("No class definition found");
        return false;
    }
    
    if (classCount > 1) {
        errors.push_back("Multiple class definitions found. Only one class per file is allowed.");
        return false;
    }
    
    return true;
}

/**
 * Extract class name from Java code
 * @param code The source code
 * @return Class name, or empty string if not found
 */
string SyntaxChecking::extractClassName(string code) {
    size_t pos = code.find("class");
    
    while (pos != string::npos) {
        // Check if it's a standalone "class" keyword
        bool isStandalone = true;
        
        if (pos > 0) {
            char before = code[pos - 1];
            if (isalnum(before) || before == '_') {
                isStandalone = false;
            }
        }
        
        if (isStandalone && pos + 5 < code.length()) {
            char after = code[pos + 5];
            if (isalnum(after) || after == '_') {
                isStandalone = false;
            }
        }
        
        if (isStandalone) {
            // Extract the class name after "class"
            size_t nameStart = pos + 5;
            
            // Skip whitespace
            while (nameStart < code.length() && isspace(code[nameStart])) {
                nameStart++;
            }
            
            // Extract the name
            size_t nameEnd = nameStart;
            while (nameEnd < code.length() && 
                   (isalnum(code[nameEnd]) || code[nameEnd] == '_')) {
                nameEnd++;
            }
            
            if (nameEnd > nameStart) {
                return code.substr(nameStart, nameEnd - nameStart);
            }
        }
        
        pos = code.find("class", pos + 1);
    }
    
    return "";
}

/**
 * Extract filename without path
 * @param filepath Full file path
 * @return Filename without directory path
 */
string SyntaxChecking::extractFilenameWithoutPath(string filepath) {
    size_t lastSlash = filepath.find_last_of("/\\");
    if (lastSlash != string::npos) {
        return filepath.substr(lastSlash + 1);
    }
    return filepath;
}

/**
 * Trim whitespace from both ends of a string
 * @param str String to trim
 * @return Trimmed string
 */
string SyntaxChecking::trim(string str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

/**
 * Check if a line is a code line that should end with semicolon
 * @param line Line to check
 * @return true if it's a code line requiring semicolon
 */
bool SyntaxChecking::isCodeLine(string line) {
    // Lines that should NOT end with semicolon
    if (line.empty()) return false;
    if (line == "{" || line == "}") return false;
    if (line.find("class") != string::npos && line.find("{") != string::npos) return false;
    if (line.find("if") == 0 || line.find("else") == 0) return false;
    if (line.find("for") == 0 || line.find("while") == 0) return false;
    if (line.find("do") == 0) return false;
    if (line.find("switch") == 0 || line.find("case") != string::npos) return false;
    if (line.find("try") == 0 || line.find("catch") == 0 || line.find("finally") == 0) return false;
    if (line.find("public") == 0 || line.find("private") == 0 || line.find("protected") == 0) {
        // Check if it's a method declaration
        if (line.find("(") != string::npos && line.find(")") != string::npos && line.find("{") != string::npos) {
            return false;
        }
    }
    
    // It's a code line that should end with semicolon
    return true;
}
