#include<iostream>
#include<mutex>
#include<string>
#include<thread>
#include<condition_variable>

std::mutex mtx;
std::condition_variable cv;
std::string da;
bool ready = false;
bool processed = false;

void workerThread(){
	std::unique_lock lk(mtx);
	cv.wait(lk, [] {return ready; });
	std::cout<< "Worker thread is processing data\n";
	da += " After processing";
	processed = true;
	std::cout<< "Worker thread signals data processing Completed \n";
	cv.notify_one();
}

int main(){
	std::thread worker(workerThread);
	da = "Some Data";
	{
		std::lock_guard lk(mtx);
		ready = true;
		std::cout<< "Main () signals Data ready for processing\n";
	}
	cv.notify_one();
	{
		std::unique_lock lk(mtx);
		cv.wait(lk, []{return processed;});
	}
	std::cout<< "Back to Main () , data = " <<da << std::endl;
	worker.join();
	return 0;
}
