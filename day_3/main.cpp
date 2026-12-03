#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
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

int main(){

    vector<string> map = vrniinput();

    int count = 0;

    for(int j = 0; j < map.size(); j++){
        for(int i = 0; i < map[j].length(); i++){
            if(map[j][i] == '#'){
                for(int size = 1; j + size < map.size() && i + size < map[j].length(); size++){            
                    if(map[j + size][i] == '#' && map[j][i + size] == '#' && map[j + size][i + size] == '#'){
                        count++;
                    }
                }
            }
        }
    }

    cout<<"Resitev 1. dela: "<<count<<endl;


    count = 0;
    vector<pair<int,int>> koordinate;
    unordered_set<string> hashMap;
    unordered_set<string> najdeniKvadrati;

    for(int i=0;i!=map.size();i++){
        for(int j=0;j!=map[i].length();j++){
            if(map[i][j]=='#'){
                koordinate.push_back({j,i});
                hashMap.insert(to_string(j) + "," + to_string(i));
            }
        }
    }

    for(int i = 0; i < koordinate.size(); i++){
        for(int j = i + 1; j < koordinate.size(); j++){

            int x1 = koordinate[i].first;
            int y1 = koordinate[i].second;

            int x2 = koordinate[j].first;
            int y2 = koordinate[j].second;

            int dx = x2 - x1;
            int dy = y2 - y1;

            for(int smer = -1; smer <= 1; smer += 2){

                int x3 = x2 - smer * dy;
                int y3 = y2 + smer * dx;

                int x4 = x1 - smer * dy;
                int y4 = y1 + smer * dx;

                string p3 = to_string(x3) + "," + to_string(y3);
                string p4 = to_string(x4) + "," + to_string(y4);

                if(hashMap.count(p3) > 0 && hashMap.count(p4) > 0){

                    vector<pair<int,int>> kvadrat;

                    kvadrat.push_back({x1, y1});
                    kvadrat.push_back({x2, y2});
                    kvadrat.push_back({x3, y3});
                    kvadrat.push_back({x4, y4});

                    sort(kvadrat.begin(), kvadrat.end());

                    string kljuc = "";

                    for(int k = 0; k < kvadrat.size(); k++){
                        kljuc += to_string(kvadrat[k].first) + "," + to_string(kvadrat[k].second) + ";";
                    }
                
                    najdeniKvadrati.insert(kljuc);
                }
            }
        }
    }

    count = najdeniKvadrati.size();
    cout<<"Resitev 2. dela: "<<count<<endl;

}