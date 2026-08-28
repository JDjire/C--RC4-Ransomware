#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// RC4 Key Scheduling Algorithm (KSA)
void initializeSBox(vector<int>& S, const string& key) {
    int keyLength = key.length();

    for (int i = 0; i < 256; i++) {
        S[i] = i;
    }

    int j = 0;

    for (int i = 0; i < 256; i++) {
        j = (j + S[i] + static_cast<unsigned char>(key[i % keyLength])) % 256;
        swap(S[i], S[j]);
    }
}

// RC4 encryption/decryption
void rc4(vector<unsigned char>& data, const string& key) {
    vector<int> S(256);

    initializeSBox(S, key);

    int i = 0;
    int j = 0;

    for (size_t k = 0; k < data.size(); k++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        swap(S[i], S[j]);

        int t = (S[i] + S[j]) % 256;
        unsigned char keystreamByte = S[t];

        data[k] ^= keystreamByte;
    }
}

int main() {
    const string filename = "file.txt";
    const string key = "TeamDelta_RC4_Key";

    // Open encrypted file in binary mode
    ifstream inputFile(filename, ios::binary);

    if (!inputFile) {
        cerr << "Error: Could not open " << filename << endl;
        return 1;
    }

    // Read encrypted contents into memory
    vector<unsigned char> data(
        (istreambuf_iterator<char>(inputFile)),
        istreambuf_iterator<char>()
    );

    inputFile.close();

    cout << "Encrypted file loaded successfully." << endl;
    cout << "File size: " << data.size() << " bytes" << endl;

    // Decrypt using the same RC4 key
    rc4(data, key);

    // Restore original file
    ofstream outputFile(filename, ios::binary | ios::trunc);

    if (!outputFile) {
        cerr << "Error: Could not write to " << filename << endl;
        return 1;
    }

    outputFile.write(
        reinterpret_cast<const char*>(data.data()),
        data.size()
    );

    outputFile.close();

    cout << "File decrypted successfully." << endl;

    return 0;
}