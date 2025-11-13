#include<iostream>
#include<chrono>
#include<semaphore>
#include<thread>

std::binary_semaphore 
	smphSignalMainToThread{0}, 
	smphSignalThreadToMain{0};

void ThreadProc(){
	smphSignalMainToThread.acquire();
	std::cout<<"[thread] Got the signal\n";
	using namespace std::literals;
	std::this_thread::sleep_for(3s);
	std::cout<<"[thread] send the signal\n";
	smphSignalThreadToMain.release();
}
int main(){
	std::thread thrWorker(ThreadProc);
	std::cout<<"[main] send the signal\n";
	smphSignalMainToThread.release();
	smphSignalThreadToMain.acquire();
	std::cout<<"[main] got the signal\n";
	thrWorker.join();
	return 0;
}
