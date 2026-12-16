#include <exception>
#include <iostream>

#include "Application.h"

int main(){
	try{
		Application application;
		application.run();
	} catch(const std::exception& error){
		std::cerr << "Критическая ошибка: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
