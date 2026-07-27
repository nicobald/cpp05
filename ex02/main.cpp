#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"

int main()
{
	std::cout << "---TEST DOUBLE SIGN---" << std::endl;
	Bureaucrat Bur1("Bur1", 50);
	AForm *Form1 = new PresidentialPardonForm("Form", 25, 5);

	try {
		Bur1.signForm(*Form1);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	try {
		Bur1.signForm(*Form1);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	std::cout << "---TEST GRAGE TOO LOW---" << std::endl;
	Bureaucrat Bur2("Bur2", 10);
	AForm *Form2 = new RobotomyRequestForm("Form2", 25, 5);
	try {
		Bur2.signForm(*Form2);
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	std::cout << "---TEST GRAGE TOO HIGH---" << std::endl;
	Bureaucrat Bur3("Bur3", 10);
	AForm *Form3 = new ShrubberyCreationForm("Form3", 25, 5);
	try {
		Bur3.incGrade();
	}
	catch (const std::exception& e) {
		std::cerr << "Exception caught: "<< e.what() << std::endl;
	}
	std::cout << "---TEST GRAGE EXEC---" << std::endl;
	try 
	{
		std::cout << "before sign: " << Form3->getSigned() << std::endl;
		Bur3.signForm(*Form3);
		std::cout << "after sign: " << Form3->getSigned() << std::endl;
		Bur3.executeForm(*Form3);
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
	delete Form1;
	delete Form2;
	delete Form3;
    return (0);
}
