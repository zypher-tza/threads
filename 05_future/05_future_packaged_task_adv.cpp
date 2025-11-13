#include<iostream>
#include<cmath>
#include<future>
#include<thread>
#include<functional>

int f(int x, int y){
	return std::pow(x,y);
}
void task_lambda(){
	std::packaged_task<int(int,int)> task([](int a, int b){return std::pow(a,b);});
	std::future<int> result = task.get_future();
	task(2,9);
	std::cout<<"Task Lambda Func : \t =======>> " << result.get() << std::endl;
}
void task_bind(){
	std::packaged_task<int()> task(std::bind(f,2,11));
	std::future<int> result = task.get_future();
	task();

	std::cout <<"Task Bind Func : \t =======>> " << result.get() << std::endl;
}
void task_thread(){
	std::packaged_task<int(int,int)> task(f);
	std::future<int> result = task.get_future();
	std::thread taskTD(std::move(task),2,10);
	taskTD.join();

	std::cout<<"Task Thread Func : \t =======>> " << result.get() << std::endl;
}
int main(){
	task_lambda();
	task_bind();
	task_thread();

	return 0;
}
