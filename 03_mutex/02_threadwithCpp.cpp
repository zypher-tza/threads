#include<iostream>
#include<algorithm>
#include<thread>
#include<chrono>

typedef unsigned long long ull;

void findEvenSum(ull start, ull stop, ull* evenSum){
	std::cout<<"FindEvenSum"<< std::endl;
	for(ull i=start; i <= stop; ++i){
		if((i&1) == 0)
			*(evenSum) += i;
	}
}
void findOddSum(ull start, ull stop, ull* oddSum){
	std::cout<<"FindOddEven"<<std::endl;
	for(ull i = start; i <= stop; ++i){
		if((i&1) == 0)
			*(oddSum) += i;
	}
}

int main(){
	ull start = 0, end = 1900000000;

	ull oddSum = 0;
	ull evenSum = 0;

	auto startTime = std::chrono::high_resolution_clock::now();

	std::thread t1(findEvenSum, start, end, &evenSum);
	std::thread t2(findOddSum, start, end, &oddSum);

	t1.join();
	t2.join();

	auto stopTime = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stopTime - startTime);

	std::cout << "Odd Sum : " << oddSum << std::endl;
	std::cout << "Even Sum : " << evenSum << std::endl;

	std::cout<< duration.count()/1000000 << " seconds" << std::endl;
	return 0;
}
