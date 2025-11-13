#include<iostream>
#include<thread>
#include<shared_mutex>
#include<chrono>
#include<mutex>

std::shared_mutex sharedMtx;
int sharedResource = 0;

void reader(){
	std::shared_lock<std::shared_mutex> lock(sharedMtx);
	std::cout<<"Reader reads shared Resource: " << sharedResource << std::endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(100));
}
void writer(){
	std::unique_lock<std::shared_mutex> lock(sharedMtx);
	++sharedResource;
	std::cout<<"Writer increments shared Resource: " << sharedResource << std::endl;
	std::this_thread::sleep_for(std::chrono::milliseconds(150));
}

int main(){
	std::thread readerThread(reader);
	std::thread writerThread(writer);
	std::thread writerThread1(writer);
	std::thread readerThread1(reader);
	std::thread writerThread2(writer);
	std::thread readerThread2(reader);

	readerThread.join();
	writerThread.join();
	readerThread1.join();
	writerThread1.join();
	writerThread2.join();
	readerThread2.join();

	std::cout<<"Final Value of Shared Resources : " << sharedResource << std::endl;

	return 0;
}
