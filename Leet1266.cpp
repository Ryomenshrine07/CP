#include<bits/stdc++.h>
#include<iostream>
using namespace std;



int minTimeToVisitAllPoints(vector<vector<int>>& points) {
    int ans = 0;
    for (int i = 1; i < points.size(); i++) {
        int dx = abs(points[i][0] - points[i-1][0]);
        int dy = abs(points[i][1] - points[i-1][1]);
        ans += max(dx, dy);
    }
    return ans;
}



int main(){
    vector<vector<int>> points = {
        {1,1},
        {1,1},
        {-1,0},
    };
    int ans = minTimeToVisitAllPoints(points);
    cout<<ans<<endl;
}
