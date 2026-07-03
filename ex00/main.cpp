#include "Bureaucrat.hpp"

int main()
{
	try {
		Bureaucrat slave1("Daniel", 0);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	try {
		Bureaucrat Bur1("Manu", 151);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	try {
		Bureaucrat Bur1("Pab", 50);
		Bur1.decGrade(200);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	try {
		Bureaucrat Bur1("Sam", 50);
		Bur1.incGrade(200);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
    return (0);
}
