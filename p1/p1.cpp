#include <iostream>
#include <fstream>
#include <algorithm>
#include <queue>
#include <vector>
#include <map>

using namespace std;


// use priority queue to count top 3 and pop off based on k
int p1(vector<int>& data, int k) {
    vector<int> holder;
    unordered_map<int, int> mp;
    // get id, occurences
    for(int i = 0; i < data.size(); i++) {
        mp[data[i]]++;
    }    
    // push into priority queue
    priority_queue<pair<int, int>> max_pq; 
    for(auto it : mp) {
        max_pq.push({it.second, it.first});
    }

    while(k) {
        k--;
        holder.push_back(max_pq.top().second);
        max_pq.pop();
    }
    int ansToP = holder[0];
    for (int i = 1; i < holder.size(); i++) {
        ansToP = holder[i] * ansToP;
    }
    return ansToP;
}

int main() {
    // take in input.txt
    ifstream file("input.txt");
    vector<int> data;
    int value;
    while (file >> value) {
        data.push_back(value);
    }

    cout << p1(data, 3) << endl;
}
