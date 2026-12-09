#include <iostream>
#include <string>
using namespace std;

int main()
{
    string data;
    cout << "Enter binary data: ";
    cin >> data;

    
    cout << "\nUnipolar NRZ:\n";
    for(char bit : data)
    {
        if(bit == '1')
            cout << "H ";
        else
            cout << "0 ";
    }

    
    cout << "\n\nNRZ-L:\n";
    for(char bit : data)
    {
        if(bit == '1')
            cout << "+V ";
        else
            cout << "-V ";
    }

    
    cout << "\n\nNRZ-I:\n";
    bool level = true; 

    for(char bit : data)
    {
        if(bit == '1')
            level = !level; 

        if(level)
            cout << "+V ";
        else
            cout << "-V ";
    }

   
    cout << "\n\nPolar RZ:\n";
    for(char bit : data)
    {
        if(bit == '1')
            cout << "+V->0 ";
        else
            cout << "-V->0 ";
    }

    
    cout << "\n\nManchester:\n";
    for(char bit : data)
    {
        if(bit == '0')
            cout << "H-L ";
        else
            cout << "L-H ";
    }

    
    cout << "\n\nDifferential Manchester:\n";
    bool startHigh = true;

    for(char bit : data)
    {
        if(bit == '0')
            startHigh = !startHigh;   

        if(startHigh)
            cout << "H-L ";
        else
            cout << "L-H ";

        startHigh = !startHigh;       
    }

   
    cout << "\n\nBipolar AMI:\n";
    bool positive = true;

    for(char bit : data)
    {
        if(bit == '1')
        {
            if(positive)
                cout << "+V ";
            else
                cout << "-V ";

            positive = !positive;
        }
        else
        {
            cout << "0 ";
        }
    }

    
    cout << "\n\nBipolar Pseudoternary:\n";
    positive = true;

    for(char bit : data)
    {
        if(bit == '0')
        {
            if(positive)
                cout << "+V ";
            else
                cout << "-V ";

            positive = !positive;
        }
        else
        {
            cout << "0 ";
        }
    }

    cout << endl;
    return 0;
}