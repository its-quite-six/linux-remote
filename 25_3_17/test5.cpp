#include<iostream>
#include<vector>
using namespace std;

void test_vector_erase()
{
	vector<int> v;
	const int n = 10;
	for (size_t i = 0; i < n; i++)
	{
		v.push_back(i);
	}
	vector<int>::iterator it = v.begin();
	v.erase(it);
	v.erase(it);
	for (int ch : v)
	{
		cout << ch << " ";
	}
	cout << endl;
}

int main()
{
	test_vector_erase();
	return 0;
}
