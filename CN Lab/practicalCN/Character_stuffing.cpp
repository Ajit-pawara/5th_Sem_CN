#include <iostream>
using namespace std;

string XOR(string a, string b)
{
    string result = "";

    for (int i = 0; i < a.length(); i++)
    {
        if (a[i] == b[i])
            result += '0';
        else
            result += '1';
    }

    return result;
}

string mod2div(string dividend, string divisor)
{
    int pick = divisor.length();
    string tmp = dividend.substr(0, pick);

    while (pick < dividend.length())
    {
        if (tmp[0] == '1')
            tmp = XOR(divisor, tmp) + dividend[pick];
        else
            tmp = XOR(string(divisor.length(), '0'), tmp) + dividend[pick];

        pick++;
    }

    if (tmp[0] == '1')
        tmp = XOR(divisor, tmp);
    else
        tmp = XOR(string(divisor.length(), '0'), tmp);

    return tmp;
}

string encodeCRC(string data, string key)
{
    int keyLength = key.length();

    string appendedData = data + string(keyLength - 1, '0');
    string remainder = mod2div(appendedData, key);

    return data + remainder;
}

int main()
{
    string data = "1011001";
    string key = "1011";

    string codeword = encodeCRC(data, key);

    cout << "Transmitted Codeword: " << codeword << endl;

    string remainder = mod2div(codeword, key);

    if (remainder.find('1') != string::npos)
        cout << "Error detected in received message." << endl;
    else
        cout << "No error detected." << endl;

    return 0;
}