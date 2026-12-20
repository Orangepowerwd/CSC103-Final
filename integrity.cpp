// Verify game integrity
// AI/Source Citation: FNV-1a 64-bit hash algorithm and double-hash directory integrity
// implementation generated with assistance from Gemini (Antigravity).
// Reference: FNV-1a 64-bit hash specification (http://www.isthe.com/chongo/tech/comp/fnv/)
#include "integrity.h"
#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <vector>

//Hashes the input string using FNV-1a 64-bit hash algorithm and returns the hash as a hexadecimal string
string hashString(const string& input) {
    uint64_t h = 14695981039346656037ULL;
    for (int i = 0; i < (int)input.size(); i++) {
        unsigned char c = (unsigned char)input[i];
        h = h ^ c;
        h = h * 1099511628211ULL;
    }
    stringstream ss;
    ss << hex << setw(16) << setfill('0') << h;
    return ss.str();
}

//Double-hashes the input string by applying the FNV-1a hash function twice and returns the final hash as a hexadecimal string
string doubleHashString(const string& input) {
    return hashString(hashString(input));
}

//Reads the entire contents of a file into a string and returns it. If the file cannot be opened, returns an empty string.
string readFileBytes(const string& filePath) {
    ifstream file(filePath, ios::binary);
    if (!file.is_open()) {
        return "";
    }
    stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    string raw = buffer.str();
    // Normalize CRLF -> LF so Windows and macOS/Linux always produce the same hash
    string normalized = "";
    normalized.reserve(raw.size());
    for (int i = 0; i < (int)raw.size(); i++) {
        if (raw[i] != '\r') {
            normalized += raw[i];
        }
    }
    return normalized;
}

// Computes the hash of the entire game directory by hashing all source files and their contents.
string computeGameDirectoryHash(const string& rootDir) {
    // Source files to verify (no <filesystem> needed — works on C++11/14/17)
    vector<string> filesToHash = {
        "gameEngine.cpp", "gameEngine.h",
        "integrity.cpp", "integrity.h",
        "item.cpp", "item.h",
        "location.cpp", "location.h",
        "main.cpp",
        "player.cpp", "player.h",
        "textUI.cpp", "textUI.h",
        "data/maps.txt",
        "data/beginning_story.txt",
        "data/structure.txt"
    };

    // Read room filenames dynamically from data/maps.txt
    ifstream maps(rootDir + "/data/maps.txt");
    if (maps.is_open()) {
        int mapID;
        string filename;
        while (maps >> mapID && mapID != -1) {
            if (maps >> filename) {
                filesToHash.push_back("data/" + filename + ".txt");
            }
        }
        maps.close();
    }

    // Sort alphabetically so file order is always consistent
    sort(filesToHash.begin(), filesToHash.end());

    // Combine file path + raw file contents, then double-hash
    string combined = "";
    for (int i = 0; i < (int)filesToHash.size(); i++) {
        string fullPath = rootDir + "/" + filesToHash[i];
        combined += filesToHash[i];
        combined += '\0';
        combined += readFileBytes(fullPath);
    }

    return doubleHashString(combined);
}

// Writes the computed game directory hash to a file.
bool writeGameHashFile(const string& rootDir, const string& hashFilePath) {
    string h2 = computeGameDirectoryHash(rootDir);
    ofstream out(hashFilePath, ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    out << h2;
    out.close();
    return true;
}

// Verifies the integrity of the game by comparing the current hash with the stored hash.
bool verifyGameIntegrity(const string& rootDir, const string& hashFilePath) {
    ifstream in(hashFilePath);
    if (!in.is_open()) {
        return false;
    }
    string storedHash;
    in >> storedHash;
    in.close();
    if (storedHash.empty()) {
        return false;
    }
    string currentHash = computeGameDirectoryHash(rootDir);
    return currentHash == storedHash;
}
