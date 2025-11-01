#ifndef SYNTAXCHECKING_H
#define SYNTAXCHECKING_H

#include "FileManagement.h"
#include <string>
#include <vector>
using namespace std;

/**
 * SyntaxChecking Class
 * Inherits from FileManagement to gain file reading capabilities
 * Validates Java syntax rules:
 * - Semicolon check: Verifies statements end with semicolon
 * - Class name match: Ensures filename matches class name
 * - Single class rule: Only one class definition per file
 */
class SyntaxChecking : public FileManagement {
public:
    // Constructor
    SyntaxChecking();
    
    // Main syntax checking method
    vector<string> checkSyntax(string filepath);
    
    // Individual validation methods
    bool checkSemicolons(string code, vector<string>& errors);
    bool checkClassName(string filename, string code, vector<string>& errors);
    bool checkSingleClass(string code, vector<string>& errors);
    
    // Helper methods
    string extractClassName(string code);
    string extractFilenameWithoutPath(string filepath);
    string trim(string str);
    bool isCodeLine(string line);
};

#endif // SYNTAXCHECKING_H
