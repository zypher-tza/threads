#include<iostream>
#include<thread>

class Factor{
	public:
		void operator()(){
			for(int i=0; i>-100; i--)
				std::cout<<"From Thread One : " << i << std::endl;
		}
};

int main(){
	Factor facObj;
	std::thread threadOne((Factor()));
	try{
		for(int i=0; i<100; i++){
			std::cout<<"From Main Func : " << i << std::endl;
		}
	}catch(...){
		threadOne.join();
		throw;
	}	
	return 0;
}
