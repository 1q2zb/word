#include <bits/stdc++.h>
using namespace std;

const long long MAXN=1e5+5;

struct Word{
    string english,chinese;
    int numc,nume;
    vector<string>combination,examples;
}word[MAXN];

int sum=0;

void write(){
    ofstream fout("words");
    for(int i=1;i<=sum;i++){
        fout<<i<<" "<<word[i].english<<endl<<word[i].chinese<<endl<<word[i].nume<<" "<<word[i].numc<<endl;
        for(auto j:word[i].examples){
            fout<<j<<endl;
        }
        for(auto j:word[i].combination){
            fout<<j<<endl;
        }
    }
    fout<<0<<endl;
    fout.close();
}
void get(){
    ifstream fin("words");
    if(!fin.is_open()){return;}
    int tmp;
    while(1){
        fin>>tmp;
        if(!tmp)break;
        string a;
        fin>>word[tmp].english;
        fin.ignore();
        getline(fin,word[tmp].chinese);
        fin>>word[tmp].nume>>word[tmp].numc;
        fin.ignore();
        for(int i=1;i<=word[tmp].nume;i++){
            getline(fin,a);
            word[tmp].examples.push_back(a);
        }
        for(int i=1;i<=word[tmp].numc;i++){
            getline(fin,a);
            word[tmp].combination.push_back(a);
        }
        sum++;
    }
    fin.close();
}
void clear(){for(int i=1;i<=50;i++)cout<<endl;}

void start(){
    cout<<"================================="<<endl;
    cout<<"press keys to do"<<endl;
    cout<<"1. add"<<endl;
    cout<<"2. test"<<endl;
    cout<<"press any else keys to exit"<<endl;
    cout<<"================================="<<endl;
    cout<<"press the key:";
}
void add(){
    clear();
    Word tmp;
    string s;
    int i;
    cout<<"english word:";
    cin>>tmp.english;
    cout<<"chinese meaning:";
    cin.ignore();
    getline(cin,tmp.chinese);
    cout<<"examples(one at a line, press 0 to end):";
    i=0;
    while(1){
        getline(cin,s);
        if(s=="0")break;
        i++;
        tmp.examples.push_back(s);
    }
    tmp.nume=i;
    cout<<"combination(one at a line, press 0 to end):";
    i=0;
    while(1){
        getline(cin,s);
        if(s=="0")break;
        i++;
        tmp.combination.push_back(s);
    }
    tmp.numc=i;
    word[++sum]=tmp;
    write();
}
void del(int i){
    for(;i<=sum;i++){
        word[i]=word[i+1];
    }
    sum--;
    write();
}
void tst(){
    clear();
    srand(time(0));
    if(sum==0){
        cout << "No words available"<<endl;
        return;
    }
    int rd=rand()%sum+1;
    cout<<word[rd].english<<endl;
    cout<<"press any key to continue:";
    char a;
    cin>>a;
    clear();
    Word wd=word[rd];
    cout<<wd.english<<" "<<wd.chinese<<endl;
    for(auto i:wd.examples){
        cout<<i<<endl;
    }cout<<endl;
    for(auto i:wd.combination){
        cout<<i<<endl;
    }
    cout<<endl;
    cout<<"if remember, press 'd' to delete. if not remember, press a to add it again:";
    while(1){
        cin>>a;
        if(a=='d'){del(rd);return;}
        else if(a=='a'){word[++sum]=word[rd];write();return;}
        else{
            cout<<"illegal, press again:";
        }
    }
}

int main(){
    get();
    while(1){
        clear();
        start();
        int getvalue;
        cin>>getvalue;
        if(getvalue==1)add();
        else if(getvalue==2)tst();
        else return 0;
    }
}