
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    string msg;
    cout << "Enter message: ";
    getline(cin, msg);

    vector<vector<int>> codes;

    cout << "\nSender side:\n";

    for (unsigned char ch : msg) {
        if (ch > 127) {
            cout << "Only standard ASCII characters allowed.";
            return 0;
        }

        vector<int> c(12, 0);

        int pos[] = {3, 5, 6, 7, 9, 10, 11};

        for (int i = 0; i < 7; i++)
            c[pos[i]] = (ch >> (6 - i)) & 1;

        for (int p = 1; p <= 8; p *= 2) {
            for (int i = 1; i <= 11; i++) {
                if (i != p && (i & p))
                    c[p] ^= c[i];
            }
        }

        codes.push_back(c);

        cout << ch << " : ";
        for (int i = 1; i <= 11; i++)
            cout << c[i];
        cout << endl;
    }

    int choice;
    cout << "\nIntroduce error? (1-Yes, 0-No): ";
    cin >> choice;

    if (choice == 1 && !codes.empty()) {
        int ch, bit;

        cout << "Enter character position: ";
        cin >> ch;

        cout << "Enter bit position (1-11): ";
        cin >> bit;

        if (ch < 1 || ch > (int)codes.size()
            || bit < 1 || bit > 11) {
            cout << "Invalid position!";
            return 0;
        }

        codes[ch - 1][bit] ^= 1;
    }

    cout << "\nReceiver side:\n";

    string received;

    for (auto c : codes) {
        int error = 0;

        for (int p = 1; p <= 8; p *= 2) {
            int parity = 0;

            for (int i = 1; i <= 11; i++) {
                if (i & p)
                    parity ^= c[i];
            }

            if (parity)
                error += p;
        }

        if (error != 0) {
            cout << "Error at bit " << error;
            cout << " - Corrected\n";
            c[error] ^= 1;
        } else {
            cout << "No error detected\n";
        }

        int pos[] = {3, 5, 6, 7, 9, 10, 11};
        int ch = 0;

        for (int i = 0; i < 7; i++)
            ch = ch * 2 + c[pos[i]];

        received += (char)ch;
    }

    cout << "\nCorrected message: " << received;

    return 0;
}
