#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

bool isKeyword(string s) {
    string keywords[] = {
        "int","float","double","char","bool","void","if","else","for","while","do","return","break","continue",
        "using","namespace","include","main","long","short","signed","unsigned","cout","cin"
    };
    int n_keywords = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < n_keywords; i++)
        if (s == keywords[i]) return true;
    return false;
}

bool isIdentifier(string s) {
    if (s.empty())
        return false;

    if (!((s[0] >= 'A' && s[0] <= 'Z') || (s[0] >= 'a' && s[0] <= 'z') || s[0] == '_'))
        return false;

    for (int i = 1; i < s.size(); i++) {
        char c = s[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_'))
            return false;
    }
    return true;
}

bool isConstant(string s) {
    if (s.empty())
        return false;
    for (char c : s)
        if (!(c >= '0' && c <= '9'))
            return false;

    return true;
}

bool isOperator(string s) {
    string ops[] = {"+","-","*","/","%","=","==","!=","<",">","<=",">=","<<",">>"};
    int n = sizeof(ops) / sizeof(ops[0]);
    for (int i = 0; i < n; i++)
        if (s == ops[i]) return true;
    return false;
}

bool isPunctuation(char c) {
    return (c=='(' || c==')' || c=='{' || c=='}' || c==';' || c==',' || c=='[' || c==']');
}

int main() {
    ifstream file("sample1.txt");

    if (!file) {
        cout << "Cannot open sample1.txt!" << endl;
        return 1;
    }

    string token;

    while (file >> token) {

        if (token.size() == 1 && isPunctuation(token[0])) {
            cout << token << " -Punctuation\n";
            continue;
        }


        if (isOperator(token)) {
            cout << token << " -Operator\n";
            continue;
        }


        if (isKeyword(token)) {
            cout << token << " -Keyword\n";
            continue;
        }


        if (isConstant(token)) {
            cout << token << " -Constant\n";
            continue;
        }


        if (isIdentifier(token)) {
            cout << token << " -Identifier\n";
            continue;
        }


        cout << token << " -Unclassified\n";
    }


    return 0;
}
