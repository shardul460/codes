
#include <iostream>
#include <string>
using namespace std;

string divideCRC(string bits) {
    string gen = "10011";

    for (int i = 0; i <= (int)bits.size() - 5; i++) {
        if (bits[i] == '1') {
            for (int j = 0; j < 5; j++) {
                bits[i + j] = (bits[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    return bits.substr(bits.size() - 4);
}

int main() {
    string data;

    cout << "Enter 7 data bits: ";
    cin >> data;

    if (data.size() != 7 || data.find_first_not_of("01") != string::npos) {
        cout << "Enter exactly 7 binary bits!";
        return 0;
    }

    string crc = divideCRC(data + "0000");
    string transmitted = data + crc;

    cout << "\nCRC bits: " << crc;
    cout << "\nTransmitted data: " << transmitted;

    string received;

    cout << "\n\nEnter 11 received bits: ";
    cin >> received;

    if (received.size() != 11 || received.find_first_not_of("01") != string::npos) {
        cout << "Enter exactly 11 binary bits!";
        return 0;
    }

    string remainder = divideCRC(received);

    cout << "\nRemainder: " << remainder;

    if (remainder == "0000")
        cout << "\nNo error detected!";
    else
        cout << "\nError detected!";

    return 0;
}
