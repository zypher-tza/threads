#include<iostream>
#include<mutex>
#include<thread>

struct Box{
	explicit Box(int num) : num_things{num}{}
	int num_things;
	std::mutex m;
};
void transfer(Box& from, Box& to, int num){
	std::unique_lock lock1{from.m, std::defer_lock};
	std::unique_lock lock2{to.m, std::defer_lock};

	std::lock(lock1, lock2);

	from.num_things -= num;
	to.num_things += num;
}
int main(){
	
	Box accOne{100};
	Box accTwo{200};

	std::thread t1{transfer, std::ref(accOne), std::ref(accTwo), 10};
	std::thread t2{transfer, std::ref(accTwo), std::ref(accOne),20};

	t1.join();
	t2.join();

	std::cout<<"Acc One : " << accOne.num_things << "\nAcc Two : " << accTwo.num_things << std::endl;

	return 0;
}
