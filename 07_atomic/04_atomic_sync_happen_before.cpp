#include<iostream>
#include<vector>
#include<atomic>
#include<chrono>
#include<thread>

std::atomic<bool> dataReady = false;
std::vector<int> dataVector;

void readerFunc(){
	while(!dataReady)
		std::this_thread::sleep_for(std::chrono::seconds(1));
	std::cout<< dataVector[0] << std::endl;
}
void writerFunc(){
	dataVector.push_back(3);
	dataReady.store(true);
}
int main(){
	std::thread readerTh(readerFunc);
	std::thread writerTh(readerFunc);

	readerTh.join();
	writerTh.join();

	return 0;
}
