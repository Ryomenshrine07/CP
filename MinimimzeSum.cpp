#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int main(){

	const pair<double, string>p = {2.0, "Hola"};
	auto &[a, b] = p;
	cout<<a<<endl;
	cout<<b<<endl;
}