#include<iostream>
#include<future>
#include<thread>
#include<chrono>

using namespace std;

int factorial(std::shared_future<int> f){
	int res = 1;
	int N = f.get();
	for(int i = N; i > 1; i--){
		res *= i;
	}
	cout<<"Result ==>> " << res <<endl;
	return res;
}
int addSomeValue(std::shared_future<int> f){
	return f.get()+1;
}
int main(){
	std::promise<int> p;
	std::future<int> f = p.get_future();
	std::shared_future<int> sf = f.share();
	std::future<int> fu1 = std::async(std::launch::async, factorial, sf);
	std::future<int> fu3 = std::async(std::launch::async, factorial, sf);
	std::future<int> fu2 = std::async(std::launch::async, addSomeValue, sf);
	std::this_thread::sleep_for(std::chrono::milliseconds(400));

	p.set_value(5);
	int x = fu1.get();
	int y = fu2.get();
	int z = fu3.get();
	std::cout<<"Getting result from child Thread ==> " << x << std::endl;
	std::cout<<"Getting result from Future Obj No.2  ==> " << y << std::endl;
	std::cout<<"Getting result from Future Obj No.3 ==> " << z << std::endl;
	return 0;
}
