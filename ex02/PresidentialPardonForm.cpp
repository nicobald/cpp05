#include "PresidentialPardonForm.hpp"

PresidentialPardonForm ::~PresidentialPardonForm ()
{
    std::cout << "Constructor Called" << std::endl;
}

PresidentialPardonForm ::PresidentialPardonForm () : _name("Default"), _signed(0), _gradeExec(5), _gradeSignIn(25)
{
    std::cout << "Default constructor Called" << std::endl;
}

PresidentialPardonForm ::PresidentialPardonForm (std::string _name, int sign, int exec) : _name(_name), _signed(0), _gradeExec(exec), _gradeSignIn(sign)
{
    std::cout << "Constructor called" << std::endl;
}
PresidentialPardonForm ::PresidentialPardonForm(PresidentialPardonForm  &other)  : _name(other._name), _signed(0), _gradeExec(other._gradeExec), _gradeSignIn(other._gradeSignIn)
{
    std::cout << "Copy Constructor called" << std::endl;
}
PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm  &other)
{
    std::cout << "Operator overload" << std::endl;
    if (this != &other)
        _signed = other._signed;
    return(*this);
}

std::string PresidentialPardonForm::getName() const
{
    return(_name);
}

int PresidentialPardonForm::getSign() const
{
    return(_gradeSignIn);
}

int PresidentialPardonForm::getExec() const
{
    return(_gradeExec);
}
bool PresidentialPardonForm::getSigned() const
{
    return(_signed);
}

void PresidentialPardonForm::setSigned() 
{
    _signed = 1;
}
void PresidentialPardonForm::beSigned(Bureaucrat &bur)
{
    std::cout << "be Signed " << std::endl;
    if (this->getSigned() == 1)
        throw(AlreadySigned());
    if (bur.getGrade() > this->getSign())
        throw(GradeTooLowException());
    this->setSigned();
    return;
}

void PresidentialPardonForm::Fexecute(Bureaucrat const & executor)
{
    std::cout << "Exec Presidential creation Form" << std::endl;
    //checker si il est signer
    if (this->getSigned() == 0)
        throw(NotSigned());
    //checker si e bur a le grade pour signer
    if (executor.getGrade() > this->getExec())
        throw(GradeTooHighException());
    //exec
    std::cout << *this << " has been pardoned by Zaphod Beeblebrox" << std::endl;
}

const char *PresidentialPardonForm::GradeTooHighException::what() const throw()
{
    return("GradeTooHigh");
}
const char *PresidentialPardonForm::GradeTooLowException::what() const throw()
{
    return("GradeTooLow");
}

const char *PresidentialPardonForm::AlreadySigned::what() const throw()
{
    return("AlreadySigned");
}

const char *PresidentialPardonForm::NotSigned::what() const throw()
{
    return("NotSigned");
}