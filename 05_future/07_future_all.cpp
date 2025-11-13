#include<iostream>
#include<future>
#include<thread>

int main(){
	std::packaged_task<int()> task([]{return 7;});
	std::future<int> fut = task.get_future();
	std::thread t(std::move(task));

	std::future<int> fut2 = std::async(std::launch::async, []{return 8;});

	std::promise<int> promise;
	std::future<int> fut3 = promise.get_future();
	std::thread([&promise]{promise.set_value_at_thread_exit(9); }).detach();

	std::cout<<"Waiting...." << std::flush;
	fut.wait();
	fut2.wait();
	fut3.wait();
	std::cout<<"Done!\nResult are : " << fut.get() << ' ' << fut2.get() << ' ' << fut3.get() << std::endl;

	t.join();

	return 0;
}
