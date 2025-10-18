#include <iostream>
#include <string>
using namespace std;

int mod26(int x) {
    return (x % 26 + 26) % 26;
}

int determinant2x2(int key[2][2]) {
    return mod26(key[0][0] * key[1][1] - key[0][1] * key[1][0]);
}

int multiplicativeInverse(int det) {
    for (int i = 1; i < 26; i++) {
        if ((det * i) % 26 == 1)
            return i;
    }
    return -1;
}

void inverseMatrix2x2(int key[2][2], int inverse[2][2]) {
    int det = determinant2x2(key);
    int detInv = multiplicativeInverse(det);

    if (detInv == -1) {
        cout << "The key matrix has no inverse (det has no mod 26 inverse)." << endl;
        return;
    }

    inverse[0][0] = key[1][1];
    inverse[1][1] = key[0][0];

    inverse[0][1] = -key[0][1];
    inverse[1][0] = -key[1][0];

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            inverse[i][j] = mod26(inverse[i][j] * detInv);
        }
    }
}

void multiplyMatrix(int key[2][2], int block[], int result[]) {
    for (int i = 0; i < 2; i++) {
        result[i] = 0;
        for (int j = 0; j < 2; j++) {
            result[i] += key[i][j] * block[j];
        }
        result[i] = mod26(result[i]);
    }
}

void textToNumbers(const string &text, int nums[], int &length) {
    length = 0;
    for (char c : text) {
        if (c >= 'a' && c <= 'z')
            c -= 32; 
        if (c >= 'A' && c <= 'Z')
            nums[length++] = c - 'A';
    }
}

string numbersToText(int nums[], int length) {
    string text = "";
    for (int i = 0; i < length; i++) {
        text += char(nums[i] + 'A');
    }
    return text;
}

int main() {
    cout << "===== Hill Cipher Program =====" << endl;
    cout << "Choose mode:" << endl;
    cout << "1. Encrypt" << endl;
    cout << "2. Decrypt" << endl;
    cout << "Enter choice (1 or 2): ";

    int choice;
    cin >> choice;
    cin.ignore();

    string inputText;
    if (choice == 1)
        cout << "\nEnter plain text: ";
    else
        cout << "\nEnter cipher text: ";
    getline(cin, inputText);

    int key[2][2];
    cout << "\nEnter 2x2 key matrix (4 numbers):" << endl;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            cin >> key[i][j];

    int textNums[100], length;
    textToNumbers(inputText, textNums, length);

    while (length % 2 != 0)
        textNums[length++] = 'X' - 'A';

    int resultNums[100], pos = 0, block[2], res[2];

    if (choice == 2) {
        int invKey[2][2];
        inverseMatrix2x2(key, invKey);

        cout << "\nInverse Key Matrix:" << endl;
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++)
                cout << invKey[i][j] << " ";
            cout << endl;
        }

        for (int i = 0; i < length; i += 2) {
            block[0] = textNums[i];
            block[1] = textNums[i + 1];
            multiplyMatrix(invKey, block, res);
            resultNums[pos++] = res[0];
            resultNums[pos++] = res[1];
        }

        string plain = numbersToText(resultNums, pos);
        cout << "\nDecrypted Text: " << plain << endl;
    } else {
        for (int i = 0; i < length; i += 2) {
            block[0] = textNums[i];
            block[1] = textNums[i + 1];
            multiplyMatrix(key, block, res);
            resultNums[pos++] = res[0];
            resultNums[pos++] = res[1];
        }

        string cipher = numbersToText(resultNums, pos);
        cout << "\nEncrypted Text: " << cipher << endl;
    }

    return 0;
}
