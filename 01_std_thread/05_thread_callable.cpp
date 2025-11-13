/*
 * C++ program to demonstrate
 * multithreading using this program.
 * Different callables functions
 */
#include<iostream>
#include<thread>
using namespace std;

void foo(int Z){
	for(int i = 0; i < Z; i++){
		cout<<"Thread using function pointer as callable\n";
	}
}
class thread_obj{
	public:
		void operator()(int x){
			for(int i = 0; i < x; i++)
				cout<<"Thread using function Object as callable\n";
		}
};
//Class Definition
class Base{
	public:
		void foo(){
			cout<<"Thread using non-static member function as callable"<<endl;
		}
		static void fooOne(){
			cout<<"Thread using static member function as callable"<<endl;
		}
};
int main(){
	cout<<"Threads One and Two and Three Operating independently"<<endl;
	thread thOne(foo,3);
	thread thTwo(thread_obj(),3);
	auto f = [](int x){
		for(int i = 0; i < x; i++){
			cout<<"Thread using lambda expression as Callable.\n";
		}
	};
	thread thThree(f,3);
	Base b;
	thread th4(&Base::foo, &b);
	thread th5(&Base::fooOne);

	thOne.join();
	thTwo.join();
	thThree.join();
	th4.join();
	th5.join();

	return 0;
}
