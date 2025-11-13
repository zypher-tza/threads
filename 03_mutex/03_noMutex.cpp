#include<iostream>
#include<thread>

int myAccount = 0;
void addMoney(){
	for(int i = 0; i < 100000; i++){
		++myAccount;
	}
}
int main(){
	std::thread t1(addMoney);
	std::thread t2(addMoney);

	t1.join();
	t2.join();

	std::cout<< myAccount << std::endl;
	return 0;
}
