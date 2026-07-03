#pragma once

#include <iostream>
#include <string>
#include <exception>
#include <fstream>
class AForm;

class Bureaucrat
{
private:
    std::string _name;
	int _grade;
public:
    Bureaucrat();
	Bureaucrat(const std::string name, int grade);
	Bureaucrat(const Bureaucrat& other);
	Bureaucrat& operator=(const Bureaucrat& other);
    ~Bureaucrat();
	std::string getName() const;
	int getGrade() const;
	void incGrade(const int grade);
	void decGrade(const int grade);
	void signForm(AForm &For);
	void executeForm(AForm const &form);
	class GradeToHigh : public std::exception 
	{
		const char* what() const throw();
	};
	class GradeToLow : public std::exception 
	{
		const char* what() const throw();
	};
};

std::ostream& operator<<(std::ostream& out, Bureaucrat& n);