#include "RobotomyRequestForm.hpp"

RobotomyRequestForm ::~RobotomyRequestForm ()
{
    std::cout << "Constructor Called" << std::endl;
}

RobotomyRequestForm ::RobotomyRequestForm () : _name("Default"), _signed(0), _gradeExec(45), _gradeSignIn(72)
{
    std::cout << "Default constructor Called" << std::endl;
}

RobotomyRequestForm ::RobotomyRequestForm (std::string _name, int sign, int exec) : _name(_name), _signed(0), _gradeExec(exec), _gradeSignIn(sign)
{
    std::cout << "Constructor called" << std::endl;
}
RobotomyRequestForm ::RobotomyRequestForm(RobotomyRequestForm  &other)  : _name(other._name), _signed(0), _gradeExec(other._gradeExec), _gradeSignIn(other._gradeSignIn)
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

std::string RobotomyRequestForm::getName() const
{
    return(_name);
}

int RobotomyRequestForm::getSign() const
{
    return(_gradeSignIn);
}

int RobotomyRequestForm::getExec() const
{
    return(_gradeExec);
}
bool RobotomyRequestForm::getSigned() const
{
    return(_signed);
}

void RobotomyRequestForm::setSigned() 
{
    _signed = 1;
}
void RobotomyRequestForm::beSigned(Bureaucrat &bur)
{
    std::cout << "be Signed " << std::endl;
    if (this->getSigned() == 1)
        throw(AlreadySigned());
    if (bur.getGrade() > this->getSign())
        throw(GradeTooLowException());
    this->setSigned();
    return;
}

void RobotomyRequestForm::Fexecute(Bureaucrat const & executor)
{
    //checker si il est signer
    if (this->getSigned() == 0)
        throw(NotSigned());
    //checker si e bur a le grade pour signer
    if (executor.getGrade() > this->getExec())
        throw(GradeTooHighException());
    //exec
    std::cout << "*Drilling noises*" << std::endl;
    if (std::rand() % 2 == 0)
    {
        std::cout << this->_name << " as been robotomized" << std::endl;
    }
    else
    {
        std::cout << this->_name << " robotomization as failed" << std::endl;
    }
    std::cout << "Exec Shrubbery creation Form" << std::endl;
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