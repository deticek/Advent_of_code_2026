#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
using namespace std;


vector<int> vrniinput(){
    string filename = "./input.txt";
    vector<int> numbers;
    ifstream file(filename);

    if(!file.is_open()){
        cout<<"Error opening File!"<<endl;
        return numbers;
    }

    int num;
    while(file>>num){
        numbers.push_back(num);
    }

    file.close();

    return numbers;

}

int main() {

    vector<int> num = vrniinput();

    unordered_map<int, int> numbers;

    for(int i = 0; i < num.size(); i++){
        numbers[num[i]]++;
    }
      
    int first=0;
    int sec=0;
    int thrt=0;

    int first_count=0;
    int sec_count=0;
    int thrt_count=0;

    for(auto x : numbers)
    {
            if(x.second > first_count){
                first=x.first;
                first_count=x.second;
            }
    }
    
    for(auto x : numbers)
    {
            if(x.first == first) continue;

            if(x.second > sec_count){
                sec=x.first;
                sec_count=x.second;
            }
    }

    for(auto x : numbers)
    {
            if(x.first == first) continue;
            if(x.first == sec) continue;

            if(x.second > thrt_count){
                thrt=x.first;
                thrt_count=x.second;
            }
    }

    cout<<"Prvi: "<<first<<endl<<"Drugi: "<<sec<<endl<<"Tretji: "<<thrt<<endl;

    cout<<"Resitev 1: "<<first*sec*thrt<<endl;

    // second half of puzzle
    cout<<"--------------------------------"<<endl;
    cout<<"   Second half of day 1 puzzle  "<<endl;
    cout<<"--------------------------------"<<endl;

    for(auto x : numbers)
    {
            if(x.second < first_count){
                first=x.first;
                first_count=x.second;
            }
    }
    
    for(auto x : numbers)
    {
            if(x.first == first) continue;

            if(x.second < sec_count){
                sec=x.first;
                sec_count=x.second;
            }
    }

    for(auto x : numbers)
    {
            if(x.first == first) continue;
            if(x.first == sec) continue;

            if(x.second < thrt_count){
                thrt=x.first;
                thrt_count=x.second;
            }
    }

    cout<<"Prvi: "<<first<<endl<<"Drugi: "<<sec<<endl<<"Tretji: "<<thrt<<endl;

    cout<<"Resitev 2: "<<first*sec*thrt;


    return 0;
}
