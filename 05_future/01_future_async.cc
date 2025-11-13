#include<iostream>
#include<future>
#include<thread>
#include<chrono>

int computeSum(int a, int b){
	std::this_thread::sleep_for(std::chrono::microseconds(5));
	return a+b;
}
int main(){
	
	std::future<int> futureResult = std::async(std::launch::async, computeSum, 5, 10);
	std::cout<<"Computing the sum asynchronously.......\n";
	int result = futureResult.get();
	std::cout<< "Result = " << result << std::endl;
	//std::cout<< "Result = " << futureResult.get();
	return 0;
}
