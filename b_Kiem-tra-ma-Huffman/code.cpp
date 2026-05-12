#include <bits/stdc++.h>
#include <cstdio>
using namespace std;

struct TrieNode{
    TrieNode *child[2];
    bool isLeaf;
    TrieNode(){
        child[0]=child[1]=NULL;
        isLeaf=false;
    }
};

// Kiem tra moi node trong co dung 2 con (full binary tree)
bool checkFull(TrieNode* node){
    if(node==NULL) return true;
    if(node->isLeaf) return true;
    // Node noi phai co dung 2 con
    if(node->child[0]==NULL||node->child[1]==NULL)
        return false;
    return checkFull(node->child[0])&&checkFull(node->child[1]);
}

int main(){
    int n; cin>>n;
    vector<string> codes(n);
    for(int i=0;i<n;i++){
        cin>>codes[i];
    }

    // Kiem tra ky tu hop le (chi chua 0 va 1)
    for(int i=0;i<n;i++){
        for(char c:codes[i]){
            if(c!='0'&&c!='1'){
                cout<<"Tu ma \""<<codes[i]<<"\" chua ky tu khong hop le!"<<endl;
                return 0;
            }
        }
    }

    // Kiem tra tu ma trung lap
    set<string> st(codes.begin(),codes.end());
    if((int)st.size()!=n){
        cout<<"=> KHONG phai ma Huffman: co tu ma bi trung lap."<<endl;
        return 0;
    }

    // Xay dung Trie
    TrieNode* root=new TrieNode();
    bool prefixFree=true;

    for(int i=0;i<n;i++){
        TrieNode* cur=root;
        for(int j=0;j<(int)codes[i].size();j++){
            int bit=codes[i][j]-'0';
            if(cur->child[bit]==NULL){
                cur->child[bit]=new TrieNode();
            }
            cur=cur->child[bit];
            // Neu di qua 1 la truoc khi ket thuc -> vi pham prefix
            if(cur->isLeaf&&j<(int)codes[i].size()-1){
                prefixFree=false;
            }
        }
        // Neu node nay da co con -> tu ma nay la prefix cua tu ma khac
        if(cur->child[0]!=NULL||cur->child[1]!=NULL){
            prefixFree=false;
        }
        cur->isLeaf=true;
    }

    // In bo ma
    cout<<"=== BO MA CAN KIEM TRA ==="<<endl;
    for(int i=0;i<n;i++){
        cout<<"  Tu ma "<<i+1<<": "<<codes[i]
            <<" (do dai = "<<codes[i].size()<<")"<<endl;
    }

    // Tinh Kraft sum
    double kraft=0;
    for(int i=0;i<n;i++){
        kraft+=pow(2,-(int)codes[i].size());
    }
    cout<<endl<<"Tong Kraft = "<<kraft<<endl;

    // Kiem tra dieu kien 1: Prefix-free
    cout<<endl<<"--- Kiem tra cac dieu kien ---"<<endl;
    if(!prefixFree){
        cout<<"[X] Vi pham tinh chat prefix-free"<<endl;
        cout<<"    (Ton tai tu ma la tien to cua tu ma khac)"<<endl;
        cout<<endl<<"=> KHONG phai ma Huffman."<<endl;
        return 0;
    }
    cout<<"[OK] Thoa man tinh chat prefix-free"<<endl;

    // Kiem tra dieu kien 2: Kraft = 1 (cay day du)
    if(fabs(kraft-1.0)>1e-9){
        cout<<"[X] Tong Kraft = "<<kraft<<" != 1"<<endl;
        if(kraft<1.0){
            cout<<"    (Cay ma chua day du - co the them tu ma)"<<endl;
        } else {
            cout<<"    (Vi pham bat dang thuc Kraft)"<<endl;
        }
        cout<<endl<<"=> KHONG phai ma Huffman."<<endl;
        return 0;
    }
    cout<<"[OK] Tong Kraft = 1 (cay ma day du)"<<endl;

    // Kiem tra dieu kien 3: Full binary tree (moi node noi co dung 2 con)
    if(!checkFull(root)){
        cout<<"[X] Cay ma khong phai full binary tree"<<endl;
        cout<<endl<<"=> KHONG phai ma Huffman."<<endl;
        return 0;
    }
    cout<<"[OK] Cay ma la full binary tree"<<endl;

    // Xu ly truong hop n=1 rieng
    if(n==1){
        if(codes[0].size()==1){
            cout<<endl<<"=> Bo ma nay CO THE la ket qua cua ma hoa Huffman"<<endl;
            cout<<"   (Truong hop dac biet: chi co 1 ky hieu nguon)"<<endl;
        } else {
            cout<<endl<<"=> KHONG phai ma Huffman."<<endl;
            cout<<"   (Chi 1 ky hieu nhung do dai tu ma > 1)"<<endl;
        }
        return 0;
    }

    cout<<endl<<"=> Bo ma nay CO THE la ket qua cua ma hoa Huffman."<<endl;
    return 0;
}
