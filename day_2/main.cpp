#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
using namespace std;


string vrniinput(){
    string filename = "./input.txt";
    ifstream file(filename);
    
    string input;

    if(!file.is_open()){
        cout<<"Error opening File!"<<endl;
        return "";
    }
    
    getline(file,input);

    file.close();

    return input;

}

int izracun(string input){

    string map="roygbv";

    int count = 0;
    int solve = 0;

    for(int i=0;i!=input.length();i++){
       
         int pozicija = map.find(input[i]);
         int razadlja = (pozicija - count + 6) % 6;
         count = pozicija;
         if(razadlja == 0) razadlja = 6;
         solve+=razadlja;
    }

    return solve;

}


int main(){

    string input = vrniinput();

    
    int solve = izracun(input);
    cout<<"Resitev 1 dela: "<<solve<<endl;
    
    string map = "rvbgyo";
    string newinput = "";
    
    for(int j=0;j!=map.length();j++){
        for(int i=0;i!=input.length();i++){
            if(input[i]==map[j]){
                newinput+=input[i];
            }
        }
    }
       
    solve = izracun(newinput);
    cout<<"Resitev 2 dela: "<<solve<<endl;
    
}