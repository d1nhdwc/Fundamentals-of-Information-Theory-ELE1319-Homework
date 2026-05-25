#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-6;

struct Symbol {
    char symbol;
    double prob;
    double cumulative;
    int len;
    string code;
    int order;
};

string decToBin(double num, int len) {
    string bin = "";
    for (int i = 0; i < len; i++) {
        num *= 2.0;
        if (num >= 1.0 - 1e-12) {
            bin += '1';
            num -= 1.0;
        } else {
            bin += '0';
        }

        if (fabs(num) < 1e-12) num = 0.0;
    }
    return bin;
}

string joinSymbols(const vector<char>& symbols) {
    string result = "";
    for (char symbol : symbols) {
        result += symbol;
    }
    return result;
}

vector<Symbol> buildShannonCodes(vector<Symbol> source) {
    stable_sort(source.begin(), source.end(), [](const Symbol& a, const Symbol& b) {
        if (fabs(a.prob - b.prob) > EPS) return a.prob > b.prob;
        return a.order < b.order;
    });

    double cumulative = 0.0;
    for (Symbol& item : source) {
        item.cumulative = cumulative;
        item.len = max(1, (int)ceil(-log2(item.prob) - 1e-12));
        item.code = decToBin(item.cumulative, item.len);
        cumulative += item.prob;
    }

    return source;
}

string encodeSample(const vector<char>& sample, const map<char, string>& dict) {
    string encoded = "";

    cout << "\n--- QUA TRINH MA HOA CHUOI MAU ---" << endl;
    cout << "Chuoi mau: " << joinSymbols(sample) << endl;
    cout << left << setw(16) << "Tin nguon"
         << setw(16) << "Ma Shannon"
         << "Chuoi tich luy" << endl;

    for (char symbol : sample) {
        encoded += dict.at(symbol);
        cout << left << setw(16) << symbol
             << setw(16) << dict.at(symbol)
             << encoded << endl;
    }

    return encoded;
}

vector<char> decodeBits(const string& encoded, const map<char, string>& dict) {
    map<string, char> reverseDict;
    for (const auto& item : dict) {
        reverseDict[item.second] = item.first;
    }

    vector<char> decoded;
    string curCode = "";

    cout << "\n--- QUA TRINH GIAI MA ---" << endl;
    cout << left << setw(10) << "Bit"
         << setw(16) << "Chuoi tam"
         << setw(18) << "Trang thai"
         << "Da giai ma" << endl;

    for (char bit : encoded) {
        curCode += bit;
        cout << left << setw(10) << bit
             << setw(16) << curCode;

        if (reverseDict.count(curCode)) {
            decoded.push_back(reverseDict[curCode]);
            string found = "Tim thay ";
            found += reverseDict[curCode];
            cout << left << setw(18) << found
                 << joinSymbols(decoded) << endl;
            curCode = "";
        } else {
            cout << left << setw(18) << "_"
                 << joinSymbols(decoded) << endl;
        }
    }

    return decoded;
}

int main() {
    int n;
    if (!(cin >> n)) {
        cout << "Du lieu vao khong hop le" << endl;
        return 0;
    }

    if (n <= 0) {
        cout << "So tin nguon phai lon hon 0" << endl;
        return 0;
    }

    vector<Symbol> source;
    vector<char> sample;
    set<char> usedSymbols;
    double sumProb = 0.0;

    for (int i = 0; i < n; i++) {
        string token;
        double prob;

        if (!(cin >> token >> prob)) {
            cout << "Du lieu vao khong hop le" << endl;
            return 0;
        }

        if (token.size() != 1) {
            cout << "Tin nguon phai la mot ky tu: " << token << endl;
            return 0;
        }

        char symbol = token[0];

        if (usedSymbols.count(symbol)) {
            cout << "Tin nguon bi trung lap: " << symbol << endl;
            return 0;
        }

        if (!isfinite(prob) || prob <= 0.0) {
            cout << "Xac suat cua tin " << symbol << " phai lon hon 0" << endl;
            return 0;
        }

        usedSymbols.insert(symbol);
        source.push_back({symbol, prob, 0.0, 0, "", i});
        sample.push_back(symbol);
        sumProb += prob;
    }

    cout << fixed << setprecision(6);

    if (fabs(sumProb - 1.0) > EPS) {
        cout << "Tong xac suat khong bang 1" << endl;
        cout << "Tong hien tai = " << sumProb << endl;
        return 0;
    }

    vector<Symbol> shannonTable = buildShannonCodes(source);
    map<char, string> dict;
    double entropy = 0.0;
    double averageLength = 0.0;

    cout << "=== NGUON ROI RAC ===" << endl;
    cout << "So tin nguon: " << n << endl;
    cout << "Tong xac suat: " << sumProb << endl;

    cout << "\n--- BANG MA SHANNON ---" << endl;
    cout << left << setw(16) << "Tin nguon"
         << setw(14) << "Xac suat"
         << setw(14) << "F(x)"
         << setw(10) << "Do dai"
         << "Ma Shannon" << endl;

    for (const Symbol& item : shannonTable) {
        dict[item.symbol] = item.code;
        entropy += -item.prob * log2(item.prob);
        averageLength += item.prob * item.len;

        cout << left << setw(16) << item.symbol
             << setw(14) << item.prob
             << setw(14) << item.cumulative
             << setw(10) << item.len
             << item.code << endl;
    }

    cout << "-----------------------" << endl;
    cout << "Entropy H(X) = " << entropy << endl;
    cout << "Do dai trung binh L = " << averageLength << endl;

    string encoded = encodeSample(sample, dict);
    cout << "\nChuoi ma hoa:" << endl;
    cout << encoded << endl;

    vector<char> decoded = decodeBits(encoded, dict);
    cout << "\nChuoi giai ma:" << endl;
    cout << joinSymbols(decoded) << endl;

    return 0;
}
