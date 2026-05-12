#include<bits/stdc++.h>
using namespace std;

struct Symbol{
    char symbol;
    double prob,sumProb;
    int len;
    string code;
    Symbol(char a,double b,double c,int d,string e){
        symbol=a;
        prob=b;
        sumProb=c;
        len=d;
        code=e;
    }
};

bool cmp(const Symbol& a, const Symbol& b) {
    return a.prob>b.prob;
}

string decToBin(double num, int len){
    string bin="";
    for(int i=0; i<len;i++){
        num*=2.0;
        if(num>=1.0){
            bin+="1";
            num-=1.0;
        }
        else bin+="0";
    }
    return bin;
}

map<char, string> buildDict(const string& input){
    map<char, int> A; //map tan suat
    vector<Symbol> symbols;
    for(char c:input){
        A[c]++;
    }
    int cnt=input.length();
    for(auto const& x:A){
        symbols.push_back({x.first,(double)x.second/cnt,0.0,0,""});
    }
    sort(symbols.begin(), symbols.end(),cmp);

    double sum=0.0;
    map<char,string> dict;
    
    for (auto& x:symbols){
        x.sumProb=sum;
        x.len=max(1, (int)ceil(-log2(x.prob))); 
        x.code=decToBin(x.sumProb,x.len); 
        dict[x.symbol]=x.code;
        sum+=x.prob;
    }

    cout << "--- BANG MA SHANNON ---\n";
    for (const auto& x:symbols) {
        cout<<"Ky tu: '"<<x.symbol<<"' | Xac suat: "<<x.prob<<" | F(x): "<<x.sumProb<<" | Do dai: "<<x.len<<" | Ma: "<<x.code<<endl;
    }
    cout << "-----------------------"<<endl;
    return dict;
}

string encode(const string& text, const map<char,string>& dict){
    string encodedText="";
    cout<<"\n--- QUA TRINH MA HOA ---\n";
    cout<<left<<setw(10)<<"Ky tu"<<setw(15)<<"Ma"<<setw(20)<<"Chuoi tich luy"<<endl;
    for(char c:text){
        encodedText+=dict.at(c); //khong dung dict[c] do neu chua co c thi no se chen them vao dict
        cout<<left<<setw(10)<<c<<setw(15)<<dict.at(c)<<encodedText<<endl;
    }
    return encodedText;
}

string decode(const string& encodedText, const map<char, string>& dict) {
    map<string, char> reverseDict;
    for(auto const& x:dict){
        reverseDict[x.second]=x.first;
    }
    string decodedText="";
    string curCode="";
    cout<<"\n--- QUA TRINH GIAI MA ---\n";
    cout<<left<<setw(10)<<"Bit"<<setw(15)<<"Chuoi tam"<<setw(15)<<"Trang thai"<<setw(20)<<"Da giai ma"<<endl;
    for(char bit:encodedText) {
        curCode+=bit;
        cout<<left<<setw(10)<<bit<<setw(15)<<curCode;
        if (reverseDict.find(curCode)!=reverseDict.end()){
            decodedText+=reverseDict[curCode];
            string found="Tim thay '";
            found+=reverseDict[curCode];
            found+="'";
            cout<<left<<setw(15)<<found<<setw(20)<<decodedText<<endl;
            curCode = "";
        }
        else {
            cout<<left<<setw(15)<<"_"<<setw(20)<<decodedText<<endl;
        }
    }
    return decodedText;
}

int main() {
    freopen("8.in","r",stdin);
    freopen("8.out","w",stdout);
    string S; cin>>S;
    cout<<"Van ban goc: "<<S<<endl;
    map<char, string> dict=buildDict(S);
    string encoded=encode(S,dict);
    cout<<"\nChuoi ma hoa:\n"<<encoded<<endl;
    string decoded=decode(encoded, dict);
    cout<<"\nChuoi giai ma:\n"<<decoded<<endl;
    return 0;
}
