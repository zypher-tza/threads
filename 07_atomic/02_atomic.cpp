#include<iostream>
#include<atomic>
#include<thread>

std::atomic<int> counter(0);
std::atomic<int> y(0);
std::atomic<int> a(0);
std::atomic<int> c(12);

void incrementCounter(){
	for(int i = 0; i < 1000; i++)
		counter.fetch_add(1,std::memory_order_relaxed);
}
int main(){
	std::thread t1(incrementCounter);
	std::thread t2(incrementCounter);
	
	int x = y.load();
	int z = 9;
	int b = 42;
	int a0 = a.exchange(b);
	int a1 = c.exchange(b);


	y.store(z);
	
	std::cout<<"Value of B = " << b << std::endl;
	std::cout<<"Value of A0 = " << a0 << std::endl;
	std::cout<<"Value of A1 = " << a1 << std::endl;
	std::cout<<"Atomic exchanged value of a = " << a.load() << std::endl;
	std::cout<<"Atomic exchanged value of c = " << c.load() << std::endl;

	std::cout<<" Integer X = " << x << std::endl;
	std::cout<< " Atomic Y = " << y.load() << std::endl;
	

	t1.join();
	t2.join();

	std::cout<<"Final Counter Value : " << counter <<std::endl;
	return 0;
}
