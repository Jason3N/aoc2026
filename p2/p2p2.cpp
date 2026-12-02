#include <iostream>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

int countDistance(string instructions) {
    int ans = 0;
    map<char, map<char, int>> mp;
    mp['r'].insert({{'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}, {'r', 6}});
    mp['o'].insert({{'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}, {'r', 5}});
    mp['y'].insert({{'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}, {'r', 4}});
    mp['g'].insert({{'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}, {'r', 3}});
    mp['b'].insert({{'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}, {'r', 2}});
    mp['v'].insert({{'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}, {'r', 1}});
    // do the first step r -> b
    ans += mp['r'][instructions[0]];
    for(int i = 1; i < instructions.length(); i++) {
        ans += mp[instructions[i-1]][instructions[i]];
    }
    return ans;
}

int main() {
    int ans = 0;
    string instructions = "boborroboovbrvbyyvorbbbboyoobrvrovyrrvyryoyrbooyyyvbyyorvyboyovroyvoroyyoyrvbbyyvooybyrvbobrbobvbyrbbbyyyoovyrbryoyrrovbbvybbyobryovybovryobryoyryyyyyvyyyvrbbyyobvyoyvyyyvyybbrrryybrvvbyyrrrybvbybobyyryybyyyorvryobrbryvrorrovvbrorooyrroybyrbobbyrbrbbyybvobyrybyobbbryyorbyobbbbbbvorrbrrrvryvybrybbrrbbrrryoyryorrrbrvrrybrbyorrooborrryobryvybryyroyoybyyoboboryryobvyroybyvyyorryroyyyyyrobryoyvyoovroryoooyyrooobbvyrvyyborbyyyorrorbobbovbroyyyryvbryboyoyyyoovrbrrvbyyrorvrbyyyvoyybryoybbrovyryyvobybryovyrrryyvrrbryyybbyyrroyvroboybyryboyyoryyrbyvbrvbybryboryvybvyyvooyrryyyvvyrbyoyrbyobryvbyoybvbbyrrrybovbbrybrrvybvbvorrooborbbobyrryvyvbbyyvbrbrboyrovbyyrbbryobroyyyobrvyvvyovyryrbrovvyyoyybyooryvobborbvoybyybyoyovrbyryyrrobybbyooryvoyyooyoryryoyoryyyyyrrobyvyoyyorvrobyyrvyoyooyyyrvobyyvrbbovvoyrboybbyyyyrryyorobyyrbrrbbbrrbbvybovrooyryvyoryoybryvryyboovryorobrrvyboyrovbobyyrvrobryvbyryybooorryvybvybvobyrbryrryyrby";
    // sort the instructions by roygbv
    // so r -> r is longest, go by which characters are present, since it looks like each character is in here
    // we would go r -> r, then r -> v
    // then r -> b, b -> g, g -> y, y-> o
    // so rvbgyo, so then get count and then concatenate
    string order = "rvbgyo";
    map<char, int> mp;
    for(int i = 0; i < instructions.size(); i++) {
        mp[instructions[i]]++;
    }
    // create instructions
    string new_instructions = "";
    for(int i = 0; i < order.length(); i++) {
        new_instructions += string(mp[order[i]], order[i]);
    }

    cout << countDistance(new_instructions);
    
}