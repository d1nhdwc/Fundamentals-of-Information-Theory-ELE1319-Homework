#include <bits/stdc++.h>
#include <cstdio>
using namespace std;

struct Node{
    string symbol;
    double prob;
    Node *left,*right;
    Node(string s,double p){
        symbol=s;
        prob=p;
        left=right=NULL;
    }
};

struct cmp{
    bool operator()(Node* a,Node* b){
        return a->prob>b->prob;
    }
};

void build(Node* node,string code,map<string,string>& mp){
    if(node==NULL) return;
    if(node->left==NULL&&node->right==NULL){
        mp[node->symbol]=code;
    }
    
    build(node->left,code+"0",mp);
    build(node->right,code+"1",mp);
}
int main(){
    int n; cin>>n;
    priority_queue<Node*,vector<Node*>,cmp> pq;
    vector<pair<string,double>> vt;
    map<string,string> code;
    double sum=0;
    for(int i=0;i<n;i++){
        string s;
        double p;
        cin>>s>>p;
        while(p<=0){
            cout<<"Xac suat phai lon hon 0, vui long nhap lai p: ";
            cin>>p;
        }
        vt.push_back({s,p});
        pq.push(new Node(s,p));
        sum+=p;
    }
    
    if(fabs(sum-1.0)>1e-9){
        cout<<"Tong xac suat khong bang 1"<<endl;
        return 0;
    }
    
    if(n==1){
        Node* root=pq.top();
        code[root->symbol]="0";
    }
    while(pq.size()>1){
        Node* a=pq.top(); pq.pop();
        Node* b=pq.top(); pq.pop();
        Node* parent=new Node("",a->prob+b->prob);
        parent->left=a;
        parent->right=b;
        pq.push(parent);
    }
    Node* root=pq.top();
    if(n>1) build(root,"",code);
    cout<<"=== MA HUFFMAN ==="<<endl;
    for(auto x:vt){
        cout<<x.first<<" : ";
        cout<<code[x.first]<<endl;
    }
    double entropy=0,lenTB=0;
    for(auto x:vt){
        double p=x.second;
        entropy+=-p*log2(p);
        lenTB+=p*code[x.first].size();
    }

    cout<<"Entropy H(X) = ";
    cout<<entropy<<endl;
    cout<<"Do dai trung binh L = ";
    cout<<lenTB<<endl;
    return 0;
}