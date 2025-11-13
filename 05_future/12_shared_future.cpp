#include<iostream>
#include<future>
#include<thread>
#include<chrono>

using namespace std;

int factorial(std::shared_future<int> f){
	int res = 1;
	int N = f.get();
	for(int i = N; i > 1 ; i--)
		res *= i;
	cout << "Result=====>> " << res << endl;
	return res;
}
int main(){
	promise<int> p;
	std::promise<int> p2 = std::move(p); //Only moveable, not copyable obj;
	
	std::future<int> f = p2.get_future();
	std::shared_future<int> sf = f.share();

	//=-=-=-=-=-=-=-=-=-=-=-=-=
	//Brocast Communication
	//=-=-=-=-=-=-=-=-=-=-=-=-=
	std::future<int> fu = std::async(std::launch::async, factorial,sf);
	std::future<int> fu1 = std::async(std::launch::async, factorial, sf);
	std::future<int> fu2 = std::async(std::launch::async, factorial, sf);
	std::future<int> fu3 = std::async(std::launch::async, factorial, sf);

	std::this_thread::sleep_for(std::chrono::milliseconds(400));
	p2.set_value(4);

	int x = fu.get();
	cout<<"Getting result from child thread One " << x << endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(400));
	int x1 = fu1.get();
	cout<<"Getting result from child thread Two " << x1 << endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(400));
	int x2 = fu2.get();
	cout<<"Getting result form child thread Three " << x2 << endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(400));
	int x3 = fu3.get();
	cout<<"Getting result from child thread Four " << x3 << endl;

	return 0;
}
