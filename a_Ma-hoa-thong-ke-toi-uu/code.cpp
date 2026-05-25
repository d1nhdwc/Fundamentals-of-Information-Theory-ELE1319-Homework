#include<iostream>
using namespace std;

int n;
double p[25];
double ps[25];
int id[25];
int l[25],ans[25],res[25];
double best;
const double eps=1e-9;

double mu(int x){
	double s=1;
	for(int i=1;i<=x;i++) s*=2;
	return 1.0/s;
}

void Try(int i,int pre,double kraft,double tb){
	if(kraft>1.0+eps) return;
	if(tb>=best) return;
	
	if(i==n){
		if(tb<best){
			best=tb;
			for(int j=0;j<n;j++) ans[j]=l[j];
		}
		return;
	}
	
	for(int d=pre;d<=2*n;d++){
		l[i]=d;
		Try(i+1,d,kraft+mu(d),tb+ps[i]*d);
	}
}

int main(){
	cin>>n;
	
	if(n<=0||n>24){
		cout<<"Du lieu khong hop le: so ky hieu n phai nam trong khoang 1 den 24"<<endl;
		return 0;
	}
	
	double tongP=0;
	bool hopLe=true;
	
	for(int i=0;i<n;i++){
		cin>>p[i];
		
		if(p[i]<=0||p[i]>1){
			hopLe=false;
		}
		
		tongP+=p[i];
		ps[i]=p[i];
		id[i]=i;
	}
	
	cout<<"Kiem tra xac suat dau vao:"<<endl;
	for(int i=0;i<n;i++){
		cout<<"p"<<i+1<<" = "<<p[i]<<endl;
	}
	cout<<"Tong xac suat = "<<tongP<<endl;
	
	if(!hopLe){
		cout<<"Du lieu khong hop le: moi xac suat phai thoa man 0 < p(i) <= 1"<<endl;
		return 0;
	}
	
	if(tongP<1.0-eps||tongP>1.0+eps){
		cout<<"Du lieu khong hop le: tong xac suat phai bang 1"<<endl;
		return 0;
	}
	
	cout<<"=> Xac suat hop le"<<endl;
	
	cout<<endl;
	cout<<"Xac suat ban dau:"<<endl;
	for(int i=0;i<n;i++){
		cout<<"x"<<i+1<<": p="<<p[i]<<endl;
	}
	
	for(int i=0;i<n-1;i++){
		for(int j=i+1;j<n;j++){
			if(ps[i]<ps[j]){
				double tmp=ps[i];
				ps[i]=ps[j];
				ps[j]=tmp;
				
				int tmpid=id[i];
				id[i]=id[j];
				id[j]=tmpid;
			}
		}
	}
	
	cout<<endl;
	cout<<"Sau khi sap xep giam dan theo xac suat:"<<endl;
	for(int i=0;i<n;i++){
		cout<<"x"<<id[i]+1<<": p="<<ps[i]<<endl;
	}
	
	best=1e18;
	Try(0,1,0,0);
	
	cout<<endl;
	cout<<"Tap do dai toi uu theo thu tu da sap xep:"<<endl;
	for(int i=0;i<n;i++){
		cout<<"x"<<id[i]+1<<": l="<<ans[i]<<endl;
	}
	
	for(int i=0;i<n;i++){
		res[id[i]]=ans[i];
	}
	
	cout<<endl;
	cout<<"Tap do dai toi uu theo thu tu ban dau:"<<endl;
	for(int i=0;i<n;i++){
		cout<<"x"<<i+1<<": l="<<res[i]<<endl;
	}
	
	cout<<endl;
	cout<<"Kiem tra bat dang thuc Kraft:"<<endl;
	double kraft=0;
	for(int i=0;i<n;i++){
		double gt=mu(res[i]);
		kraft+=gt;
		cout<<"2^(-"<<res[i]<<") = "<<gt;
		if(i<n-1) cout<<", tong tam thoi = "<<kraft<<endl;
		else cout<<", tong Kraft = "<<kraft<<endl;
	}
	
	if(kraft<=1.0+eps){
		cout<<"=> Thoa man Kraft: ton tai ma tien to"<<endl;
	}
	else{
		cout<<"=> Khong thoa man Kraft"<<endl;
	}
	
	cout<<endl;
	cout<<"Tinh do dai trung binh:"<<endl;
	double tb=0;
	for(int i=0;i<n;i++){
		double gt=p[i]*res[i];
		tb+=gt;
		cout<<"p"<<i+1<<"*l"<<i+1<<" = "<<p[i]<<"*"<<res[i]<<" = "<<gt;
		if(i<n-1) cout<<", tong tam thoi = "<<tb<<endl;
		else cout<<", Ltb = "<<tb<<endl;
	}
	
	cout<<endl;
	cout<<"Ket qua cuoi cung:"<<endl;
	cout<<"Tap do dai: ";
	for(int i=0;i<n;i++){
		cout<<res[i]<<" ";
	}
	cout<<endl;
	cout<<"Do dai trung binh nho nhat = "<<best<<endl;
	cout<<"Tong Kraft = "<<kraft<<endl;
}
