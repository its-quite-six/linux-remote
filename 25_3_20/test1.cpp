#include<iostream>
#include<set>
#include<map>
using namespace std;

void test_set_insert()
{
	set<int> s({ 1,2,3,4,5,6,7,8 });
	set<int>::iterator it = s.begin();
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;
	s.insert(9);
	s.insert(10);
	s.insert(s.begin(), 0);
	for (auto& ch : s)
	{
		cout << ch << " ";
	}
	cout << endl;
}

int main()
{
	test_set_insert();
	return 0;
}
