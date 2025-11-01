#include "Encrypt.h"
#include <iostream>
using namespace std;

/**
 * Constructor
 */
Encrypt::Encrypt() : FileManagement() {}

/**
 * Encrypt a .java file to .enc format
 * Uses inherited file operation methods from FileManagement
 * Original .java file is deleted after successful encryption
 * @param path Path to the .java file
 * @return true if successful, false otherwise
 */
bool Encrypt::encryptFile(string path) {
    // Validate .java extension
    if (path.length() < 5 || path.substr(path.length() - 5) != ".java") {
        return false;
    }
    
    // Use inherited fileExists() and readFile() methods
    if (!this->fileExists(path)) {
        return false;
    }
    
    string content = this->readFile(path);
    
    // Encrypt content
    string encryptedContent = encryptString(content);
    
    // Create new .enc file path
    string encPath = path.substr(0, path.length() - 5) + ".enc";
    
    // Save encrypted file using inherited saveFile()
    if (!this->saveFile(encPath, encryptedContent)) {
        return false;
    }
    
    // Delete original .java file using inherited deleteFile()
    if (!this->deleteFile(path)) {
        // If deletion fails, remove the encrypted file to maintain consistency
        this->deleteFile(encPath);
        return false;
    }
    
    return true;
}

/**
 * Decrypt a .enc file back to .java format
 * Uses inherited file operation methods from FileManagement
 * Original .enc file is deleted after successful decryption
 * @param path Path to the .enc file
 * @return true if successful, false otherwise
 */
bool Encrypt::decryptFile(string path) {
    // Validate .enc extension
    if (path.length() < 4 || path.substr(path.length() - 4) != ".enc") {
        return false;
    }
    
    // Use inherited fileExists() and readFile() methods
    if (!this->fileExists(path)) {
        return false;
    }
    
    string encryptedContent = this->readFile(path);
    
    // Decrypt content
    string decryptedContent = decryptString(encryptedContent);
    
    // Create new .java file path
    string javaPath = path.substr(0, path.length() - 4) + ".java";
    
    // Save decrypted file using inherited saveFile()
    if (!this->saveFile(javaPath, decryptedContent)) {
        return false;
    }
    
    // Delete original .enc file using inherited deleteFile()
    if (!this->deleteFile(path)) {
        // If deletion fails, remove the decrypted file to maintain consistency
        this->deleteFile(javaPath);
        return false;
    }
    
    return true;
}

/**
 * Encrypt a single character using Caesar cipher
 * Shifts character backward by KEY positions
 * @param c Character to encrypt
 * @return Encrypted character
 */
char Encrypt::encryptChar(char c) {
    // Uppercase letters (A-Z, ASCII 65-90)
    if (c >= 'A' && c <= 'Z') {
        int shifted = c - KEY;
        if (shifted < 'A') {
            shifted += 26;
        }
        return (char)shifted;
    }
    // Lowercase letters (a-z, ASCII 97-122)
    else if (c >= 'a' && c <= 'z') {
        int shifted = c - KEY;
        if (shifted < 'a') {
            shifted += 26;
        }
        return (char)shifted;
    }
    // Non-alphabetic characters remain unchanged
    else {
        return c;
    }
}

/**
 * Decrypt a single character using Caesar cipher
 * Shifts character forward by KEY positions
 * @param c Character to decrypt
 * @return Decrypted character
 */
char Encrypt::decryptChar(char c) {
    // Uppercase letters (A-Z, ASCII 65-90)
    if (c >= 'A' && c <= 'Z') {
        int shifted = c + KEY;
        if (shifted > 'Z') {
            shifted -= 26;
        }
        return (char)shifted;
    }
    // Lowercase letters (a-z, ASCII 97-122)
    else if (c >= 'a' && c <= 'z') {
        int shifted = c + KEY;
        if (shifted > 'z') {
            shifted -= 26;
        }
        return (char)shifted;
    }
    // Non-alphabetic characters remain unchanged
    else {
        return c;
    }
}

/**
 * Encrypt an entire string
 * @param text String to encrypt
 * @return Encrypted string
 */
string Encrypt::encryptString(string text) {
    string encrypted = "";
    for (size_t i = 0; i < text.length(); i++) {
        encrypted += encryptChar(text[i]);
    }
    return encrypted;
}

/**
 * Decrypt an entire string
 * @param text String to decrypt
 * @return Decrypted string
 */
string Encrypt::decryptString(string text) {
    string decrypted = "";
    for (size_t i = 0; i < text.length(); i++) {
        decrypted += decryptChar(text[i]);
    }
    return decrypted;
}
