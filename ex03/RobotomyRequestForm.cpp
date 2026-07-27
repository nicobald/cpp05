#include "RobotomyRequestForm.hpp"
#include <cstdlib>

RobotomyRequestForm ::~RobotomyRequestForm ()
{
    std::cout << "Constructor Called" << std::endl;
}

RobotomyRequestForm ::RobotomyRequestForm () : AForm("Default", 72, 45)
{
    std::cout << "Default constructor Called" << std::endl;
}

RobotomyRequestForm ::RobotomyRequestForm (std::string _name, int sign, int exec) : AForm(_name, sign, exec)
{
    std::cout << "Constructor called" << std::endl;
}
RobotomyRequestForm ::RobotomyRequestForm(const RobotomyRequestForm  &other) : AForm(other._name, other._gradeSignIn, other._gradeExec)
{
    std::cout << "Copy Constructor called" << std::endl;
}
RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm  &other)
{
    std::cout << "Operator overload" << std::endl;
    if (this != &other)
        _signed = other._signed;
    return(*this);
}

void RobotomyRequestForm::execute(Bureaucrat const & executor) const
{
    this->checkExecutionRights(executor);
    std::cout << "*Drilling noises*" << std::endl;
    if (std::rand() % 2 == 0)
    {
        std::cout << this->_name << " as been robotomized" << std::endl;
    }
    else
    {
        std::cout << this->_name << " robotomization as failed" << std::endl;
    }
}

const char *RobotomyRequestForm::NotSigned::what() const throw()
{
    return("NotSigned");
}

const char *RobotomyRequestForm::GradeTooHighException::what() const throw()
{
    return("GradeTooHigh");
}
const char *RobotomyRequestForm::GradeTooLowException::what() const throw()
{
    return("GradeTooLow");
}

const char *RobotomyRequestForm::AlreadySigned::what() const throw()
{
    return("AlreadySigned");
}