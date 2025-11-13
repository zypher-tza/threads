#include<iostream>
#include<algorithm>
#include<future>
#include<mutex>
#include<numeric>
#include<string>
#include<vector>

std::mutex mtx;

struct X{
	void foo(int i, const std::string& str){
		std::lock_guard<std::mutex> lock(mtx);
		std::cout<< str << ' ' << i << std::endl;
	}
	void bar(const std::string& str){
		std::lock_guard<std::mutex> lock(mtx);
		std::cout<< str << std::endl;
	}
	int operator()(int i){
		std::lock_guard<std::mutex> lock(mtx);
		std::cout<< i << std::endl;
		return i+10;
	}
};
template<typename RandomIt>
int parallelSum(RandomIt beg, RandomIt end){
	auto len = end - beg;
	if(len < 1000)
		return std::accumulate(beg, end, 0);
	RandomIt mid = beg + len / 2;
	auto handle = std::async(std::launch::async, parallelSum<RandomIt>, mid, end);
	int sum = parallelSum(beg, mid);
	return sum+handle.get();
}
int main(){
	std::vector<int> v(10000,1);
	std::cout<<"The sum " << parallelSum(v.begin(), v.end()) << std::endl;
	X x;
	auto a1 = std::async(&X::foo, &x, 42, "Hello");
	auto a2 = std::async(std::launch::deferred, &X::bar, x, "World");
	auto a3 = std::async(std::launch::async, X(), 43);
	//a2.get();
	a2.wait();
	std::cout<< a3.get() << std::endl;

	return 0;
}
