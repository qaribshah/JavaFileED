#ifndef ENCRYPT_H
#define ENCRYPT_H

#include "FileManagement.h"
#include <string>
using namespace std;

/**
 * Encrypt Class
 * Inherits from FileManagement to gain file operation capabilities
 * Implements Caesar Cipher encryption/decryption with fixed key
 * Encrypts .java files to .enc and decrypts .enc files back to .java
 * Handles BOTH encryption AND decryption operations
 */
class Encrypt : public FileManagement {
private:
    static const int KEY = 3; // Fixed encryption key
    
public:
    // Constructor
    Encrypt();
    
    // File encryption/decryption methods
    bool encryptFile(string path);
    bool decryptFile(string path);
    
    // Character encryption/decryption methods
    char encryptChar(char c);
    char decryptChar(char c);
    
    // Helper methods
    string encryptString(string text);
    string decryptString(string text);
};

#endif // ENCRYPT_H

