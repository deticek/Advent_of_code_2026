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

bool deluje(string row, int k){
    vector<char> predalcek(k, '?');

    for(int i = 0; i < row.size(); i++){
        char c = row[i];
        if(c == '?') continue;

        int p = i % k;
        if(predalcek[p] == '?'){
            predalcek[p] = c;
        } else if(predalcek[p] != c){
            return false;
        }
    }
    return true;
}

int najmanjsiK(string row){
    for(int k = 1; k <= row.size(); k++){
        if(deluje(row, k)) return k;
    }
    return row.size();
}

int main(){

    vector<string> input = vrniinput();

    int vsota = 0;
    for(string row : input){
        vsota += najmanjsiK(row);
    }

    cout<<"Prva resitev: "<<vsota<<endl;

    string barcode = "";

    for(string row : input){
        barcode+=row;
    }

    vsota = najmanjsiK(barcode);

    cout<<"Druga resitev: "<<vsota<<endl;

}