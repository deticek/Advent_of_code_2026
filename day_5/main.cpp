#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

vector<string> vrniinput(){
    string filename = "./input.txt";
    vector<string> map;
    ifstream file(filename);

    if(!file.is_open()){
        cout<<"Error opening File!"<<endl;
        return map;
    }

    string row;
    while(file>>row){
        map.push_back(row);
    }

    file.close();
    return map;
}

long long ConvertInt(string input){
    long long num = 0;
    for(int i = 0; i < input.length(); i++){
        num *= 10;
        num += input[i] - '0';
    }
    return num;
}

long long oktalno(long long n){
    long long rezultat = 0;
    long long mesto = 1;
    while(n > 0){
        rezultat += (n % 8) * mesto;
        mesto *= 10;
        n = n / 8;
    }
    return rezultat;
}

string brezOklepajev(string s){
    return s.substr(1, s.size() - 2);
}

long long pritisni(long long num, string gumb){
    string ukaz = brezOklepajev(gumb);

    if(ukaz == "oct"){
        return oktalno(num);
    }
    if(ukaz == "bksp"){
        return num / 10;
    }
    if(ukaz[0] == '*'){
        return num * ConvertInt(ukaz.substr(1));
    }
    if(ukaz[0] == '/'){
        return num / ConvertInt(ukaz.substr(1));
    }
    if(ukaz.find("->") != string::npos){
        char a = ukaz[0];                    
        char b = ukaz[ukaz.size() - 1];
        string s = to_string(num);
        for(int i = 0; i < s.size(); i++){
            if(s[i] == a){
                s[i] = b;
            }
        }
        return ConvertInt(s);
    }

    if(num == 0){
        return ConvertInt(ukaz);
    }
    return ConvertInt(to_string(num) + ukaz);
}

bool zeJe(vector<long long> seznam, long long n){
    for(int i = 0; i < seznam.size(); i++){
        if(seznam[i] == n) return true;
    }
    return false;
}

long long resitev1(vector<string> gumbi){

    vector<long long> vsa = {0};
    vector<long long> trenutni = {0};

    for(int krog = 0; krog < 3; krog++){

        vector<long long> naslednji;

        for(int i = 0; i < trenutni.size(); i++){
            for(int j = 0; j < gumbi.size(); j++){

                long long novo = pritisni(trenutni[i], gumbi[j]);

                naslednji.push_back(novo);
                if(!zeJe(vsa, novo)){
                    vsa.push_back(novo);
                }
            }
        }

        trenutni = naslednji;
    }

    long long vsota = 0;
    for(int i = 0; i < vsa.size(); i++){
        vsota += vsa[i];
    }
    return vsota;
}

long long resitev2(vector<string> gumbi){

    vector<long long> vsa = {0};
    vector<long long> trenutni = {0};

    while(trenutni.size() > 0){

        vector<long long> naslednji;

        for(int i = 0; i < trenutni.size(); i++){
            for(int j = 0; j < gumbi.size(); j++){

                long long novo = pritisni(trenutni[i], gumbi[j]);

                if(novo > 9999){
                    novo = trenutni[i];
                }

                if(!zeJe(vsa, novo)){
                    vsa.push_back(novo);
                    naslednji.push_back(novo);
                }
            }
        }

        trenutni = naslednji;
    }

    long long vsota = 0;
    for(int i = 0; i < vsa.size(); i++){
        vsota += vsa[i];
    }
    return vsota;
}

int main(){

    vector<string> gumbi = vrniinput();

    cout << "Prva resitev: " << resitev1(gumbi) << endl;
    cout << "Druga resitev: " << resitev2(gumbi) << endl;
}