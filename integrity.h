// Verify game integrity
// AI/Source Citation: FNV-1a 64-bit hash algorithm and double-hash directory integrity
// structure generated with assistance from Gemini (Antigravity).
// Reference: FNV-1a 64-bit hash specification (http://www.isthe.com/chongo/tech/comp/fnv/)
#ifndef INTEGRITY_H
#define INTEGRITY_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

string hashString(const string& input);
string doubleHashString(const string& input);
string readFileBytes(const string& filePath);
string computeGameDirectoryHash(const string& rootDir = ".");
bool writeGameHashFile(const string& rootDir = ".", const string& hashFilePath = "hashed");
bool verifyGameIntegrity(const string& rootDir = ".", const string& hashFilePath = "hashed");

#endif
