#include "Bureaucrat.hpp"

Bureaucrat::Bureaucrat() : _name("bob"), _grade(10)
{
    std::cout << "Constructor called for " << (*this) << std::endl;
}

Bureaucrat::~Bureaucrat()
{
        std::cout << "destructor called for " << (*this) << std::endl;
}

Bureaucrat::Bureaucrat(const std::string name, int grade) : _name(name), _grade(grade)
{
    if (grade < 1)
        throw(GradeTooHighException());
    else if (grade > 150)
        throw(GradeTooLowException());
    std::cout << "Constructor called for " << (*this) << std::endl;
}
Bureaucrat::Bureaucrat(const Bureaucrat& other) : _name(other._name), _grade(other._grade)
{
    std::cout << "Copy Constructor called for " << (*this) << std::endl;
}
Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other)
{
    std::cout << "Bureaucrat Copy assignment operator called" << std::endl;
    if (this != &other)
        _grade = other._grade;
    return(*this);
}

std::string Bureaucrat::getName() const
{
    return (_name);
}
	
int Bureaucrat::getGrade() const
{
    return (_grade);
}
void Bureaucrat::incGrade(const int grade)
{
    _grade -= grade;
    if (_grade < 1)
        throw(GradeTooHighException());
    std::cout << "incGrade called" << std::endl;
}
void Bureaucrat::decGrade(const int grade)
{
    _grade += grade;
    if (_grade > 150)
        throw(GradeTooLowException());
    std::cout << "decGrade called" << std::endl;
}
const char *Bureaucrat::GradeTooHighException::what() const throw()
{
	return("grade too high");
};
const char *Bureaucrat::GradeTooLowException::what() const throw()
{
	return("grade too low");
};

std::ostream& operator<<(std::ostream& out, Bureaucrat& n)
{
    out << "Bureaucrat " << n.getName() << " grade " << n.getGrade() << std::endl;
    return (out); 
}