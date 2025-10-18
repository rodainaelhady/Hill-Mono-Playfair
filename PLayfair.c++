#include <bits/stdc++.h>
using namespace std;

string removeDuplicates(string key) {
    string result = "";
    bool used[26] = {false};
    for (char ch : key) {
        ch = toupper(ch);
        if (ch == 'J') ch = 'I';
        if (isalpha(ch) && !used[ch - 'A']) {
            used[ch - 'A'] = true;
            result += ch;
        }
    }
    return result;
}

vector<vector<char>> generateMatrix(string key) {
    key = removeDuplicates(key);
    vector<vector<char>> matrix(5, vector<char>(5));
    bool used[26] = {false};
    int idx = 0;

    for (char ch : key) {
        if (ch == 'J') ch = 'I';
        used[ch - 'A'] = true;
        matrix[idx / 5][idx % 5] = ch;
        idx++;
    }

    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (ch == 'J') continue;
        if (!used[ch - 'A']) {
            matrix[idx / 5][idx % 5] = ch;
            idx++;
        }
    }
    return matrix;
}

pair<int, int> findPos(vector<vector<char>> &matrix, char ch) {
    if (ch == 'J') ch = 'I';
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (matrix[i][j] == ch)
                return {i, j};
    return {-1, -1};
}

string prepareText(string text, bool forEncrypt) {
    string result = "";
    for (char ch : text) {
        if (isalpha(ch)) result += toupper(ch);
    }

    string prepared = "";
    for (size_t i = 0; i < result.length(); i++) {
        char a = result[i];
        char b = (i + 1 < result.length()) ? result[i + 1] : 'X';
        if (a == b) {
            prepared += a;
            prepared += 'X';
        } else {
            prepared += a;
            if (i + 1 < result.length()) {
                prepared += b;
                i++;
            }
        }
    }
    if (prepared.length() % 2 != 0) prepared += 'X';
    return prepared;
}

string playfair(string text, string key, bool encrypt) {
    auto matrix = generateMatrix(key);
    string prepared = prepareText(text, encrypt);
    string result = "";

    for (size_t i = 0; i < prepared.length(); i += 2) {
        auto p1 = findPos(matrix, prepared[i]);
        auto p2 = findPos(matrix, prepared[i + 1]);

        if (p1.first == p2.first) {
            if (encrypt) {
                result += matrix[p1.first][(p1.second + 1) % 5];
                result += matrix[p2.first][(p2.second + 1) % 5];
            } else {
                result += matrix[p1.first][(p1.second + 4) % 5];
                result += matrix[p2.first][(p2.second + 4) % 5];
            }
        } else if (p1.second == p2.second) {
            if (encrypt) {
                result += matrix[(p1.first + 1) % 5][p1.second];
                result += matrix[(p2.first + 1) % 5][p2.second];
            } else {
                result += matrix[(p1.first + 4) % 5][p1.second];
                result += matrix[(p2.first + 4) % 5][p2.second];
            }
        } else {
            result += matrix[p1.first][p2.second];
            result += matrix[p2.first][p1.second];
        }
    }
    return result;
}

int main() {
    int choice;
    string text, key;

    cout << "Choose mode:\n1. Encrypt\n2. Decrypt\nEnter choice: ";
    cin >> choice;
    cin.ignore();

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter key: ";
    getline(cin, key);

    bool encrypt = (choice == 1);
    string result = playfair(text, key, encrypt);

    cout << (encrypt ? "Encrypted" : "Decrypted") << " text: " << result << endl;
    return 0;
}
