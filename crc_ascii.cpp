
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> divideCRC(vector<int> bits) {
    vector<int> temp = bits;

    for (int i = 0; i <= (int)bits.size() - 5; i++) {
        if (temp[i] == 1) {
            int gen[] = {1, 0, 0, 1, 1};

            for (int j = 0; j < 5; j++)
                temp[i + j] ^= gen[j];
        }
    }

    return vector<int>(temp.end() - 4, temp.end());
}

int main() {
    string msg;
    cout << "Enter message: ";
    getline(cin, msg);

    vector<int> data;

    for (unsigned char ch : msg) {
        for (int i = 7; i >= 0; i--)
            data.push_back((ch >> i) & 1);
    }

    vector<int> temp = data;

    for (int i = 0; i < 4; i++)
        temp.push_back(0);

    vector<int> crc = divideCRC(temp);

    vector<int> codeword = data;

    codeword.insert(codeword.end(), crc.begin(), crc.end());

    cout << "\nCRC bits: ";
    for (int b : crc)
        cout << b;

    cout << "\nTransmitted data: ";
    for (int b : codeword)
        cout << b;

    int choice;
    cout << "\n\nIntroduce error? (1-Yes, 0-No): ";
    cin >> choice;

    if (choice == 1 && !codeword.empty()) {
        int pos;
        cout << "Enter bit position (1 to "
             << codeword.size() << "): ";
        cin >> pos;

        if (pos < 1 || pos > (int)codeword.size()) {
            cout << "Invalid position!";
            return 0;
        }

        codeword[pos - 1] ^= 1;
    }

    vector<int> remainder = divideCRC(codeword);

    bool error = false;

    for (int b : remainder) {
        if (b != 0)
            error = true;
    }

    cout << "\nReceiver remainder: ";
    for (int b : remainder)
        cout << b;

    if (error)
        cout << "\nError detected!";
    else
        cout << "\nNo error detected!";

    return 0;
}
