#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Function to encrypt plaintext using a substitution key
string encrypt(const string &plaintext, const string &key) {
    string ciphertext = "";
    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (char ch : plaintext) {
        if (isalpha(ch)) {
            bool isLower = islower(ch);
            char upperCh = toupper(ch);
            int index = alphabet.find(upperCh);
            char encChar = key[index];
            if (isLower) encChar = tolower(encChar);
            ciphertext += encChar;
        } else {
            ciphertext += ch; // keep non-letters as is
        }
    }

    return ciphertext;
}

// Function to decrypt ciphertext using a substitution key
string decrypt(const string &ciphertext, const string &key) {
    string plaintext = "";
    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (char ch : ciphertext) {
        if (isalpha(ch)) {
            bool isLower = islower(ch);
            char upperCh = toupper(ch);
            int index = key.find(upperCh);
            char decChar = alphabet[index];
            if (isLower) decChar = tolower(decChar);
            plaintext += decChar;
        } else {
            plaintext += ch; // keep non-letters as is
        }
    }

    return plaintext;
}

int main() {
    string key = "QWERTYUIOPASDFGHJKLZXCVBNM"; // Example key (substitution alphabet)
    string text;
    int choice;

    cout << "Monoalphabetic Cipher\n";
    cout << "1. Encrypt\n2. Decrypt\n";
    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore();

    cout << "Enter text: ";
    getline(cin, text);

    if (choice == 1) {
        cout << "\nEncrypted text: " << encrypt(text, key) << endl;
    } else if (choice == 2) {
        cout << "\nDecrypted text: " << decrypt(text, key) << endl;
    } else {
        cout << "Invalid choice!\n";
    }

    return 0;
}