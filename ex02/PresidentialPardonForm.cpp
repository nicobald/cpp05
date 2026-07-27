#include "PresidentialPardonForm.hpp"

PresidentialPardonForm ::~PresidentialPardonForm ()
{
    std::cout << "Constructor Called" << std::endl;
}

PresidentialPardonForm ::PresidentialPardonForm () : AForm("Default", 25, 5)
{
    std::cout << "Default constructor Called" << std::endl;
}

PresidentialPardonForm ::PresidentialPardonForm (std::string _name, int sign, int exec) : AForm(_name, sign, exec)
{
    std::cout << "Constructor called" << std::endl;
}
PresidentialPardonForm ::PresidentialPardonForm(const PresidentialPardonForm  &other)  :AForm(other._name, other._gradeSignIn, other._gradeExec)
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

void PresidentialPardonForm::execute(Bureaucrat const & executor) const
{
    this->checkExecutionRights(executor);
    std::cout << this->_name << " has been pardoned by Zaphod Beeblebrox." << std::endl;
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
