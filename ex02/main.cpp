#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"

int main()
{
	std::cout << "---TEST DOUBLE SIGN---" << std::endl;
	Bureaucrat Bur1("Bur1", 50);
	AForm Form1("Form1", 50, 40);
	try {
		Bur1.signForm(Form1);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	try {
		Bur1.signForm(Form1);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	std::cout << "---TEST GRAGE TOO LOW---" << std::endl;
	Bureaucrat Bur2("Bur2", 10);
	AForm Form2("Form2", 9, 8);
	try {
		Bur2.signForm(Form2);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	std::cout << "---TEST GRAGE TOO HIGH---" << std::endl;
	Bureaucrat Bur3("Bur3", 1);
	AForm Form3("Form3", 9, 8);
	ShrubberyCreationForm Fform3("Fform3", 100, 75);
	try {
		Bur3.incGrade(1);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	std::cout << "---TEST GRAGE EXEC---" << std::endl;
	try 
	{
		Bur3.signForm(Fform3);
		Bur3.executeForm(Fform3);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	// try {
	// 	Bureaucrat Bur1("Manu", 151);
	// }
	// catch (const std::exception& e) {
	// 	std::cerr << "Exception caught: "<< e.what() << std::endl;
	// }
	// try {
	// 	Bureaucrat Bur1("Pab", 50);
	// 	Bur1.decGrade(200);
	// }
	// catch (const std::exception& e) {
	// 	std::cerr << "Exception caught: "<< e.what() << std::endl;
	// }
	// try {
	// 	Bureaucrat Bur1("Sam", 50);
	// 	Bur1.incGrade(200);
	// }
	// catch (const std::exception& e) {
	// 	std::cerr << "Exception caught: "<< e.what() << std::endl;
	// }
    return (0);
}
