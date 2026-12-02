#include <iostream>
#include <string>
#include <algorithm>
#include <map>

using namespace std;



int main() {
    int ans = 0;
    string instructions = "boborroboovbrvbyyvorbbbboyoobrvrovyrrvyryoyrbooyyyvbyyorvyboyovroyvoroyyoyrvbbyyvooybyrvbobrbobvbyrbbbyyyoovyrbryoyrrovbbvybbyobryovybovryobryoyryyyyyvyyyvrbbyyobvyoyvyyyvyybbrrryybrvvbyyrrrybvbybobyyryybyyyorvryobrbryvrorrovvbrorooyrroybyrbobbyrbrbbyybvobyrybyobbbryyorbyobbbbbbvorrbrrrvryvybrybbrrbbrrryoyryorrrbrvrrybrbyorrooborrryobryvybryyroyoybyyoboboryryobvyroybyvyyorryroyyyyyrobryoyvyoovroryoooyyrooobbvyrvyyborbyyyorrorbobbovbroyyyryvbryboyoyyyoovrbrrvbyyrorvrbyyyvoyybryoybbrovyryyvobybryovyrrryyvrrbryyybbyyrroyvroboybyryboyyoryyrbyvbrvbybryboryvybvyyvooyrryyyvvyrbyoyrbyobryvbyoybvbbyrrrybovbbrybrrvybvbvorrooborbbobyrryvyvbbyyvbrbrboyrovbyyrbbryobroyyyobrvyvvyovyryrbrovvyyoyybyooryvobborbvoybyybyoyovrbyryyrrobybbyooryvoyyooyoryryoyoryyyyyrrobyvyoyyorvrobyyrvyoyooyyyrvobyyvrbbovvoyrboybbyyyyrryyorobyyrbrrbbbrrbbvybovrooyryvyoryoybryvryyboovryorobrrvyboyrovbobyyrvrobryvbyryybooorryvybvybvobyrbryrryyrby";
    // each string has an absolute distance from each other
    // r from b is 4 but then b from r is 2, etc, just make a map from letter to letter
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