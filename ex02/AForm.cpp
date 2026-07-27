#include "AForm.hpp"

AForm::AForm() : _name("Default"), _signed(0), _gradeSignIn(50), _gradeExec(50)
{
    std::cout << "Constructor called for " << (*this) << std::endl;
}

AForm::~AForm()
{
    std::cout << "Destructor called for " << (*this) << std::endl;
}

AForm::AForm(std::string name, int sign, int exec) : _name(name), _signed(0), _gradeSignIn(sign), _gradeExec(exec)
{
    if (sign < 1 || exec < 1)
        throw(AForm::GradeTooHighException());
    if (sign > 150 || exec > 150)
        throw(AForm::GradeTooLowException());
    std::cout << "Constructor called for " << (*this) << std::endl;
}

AForm::AForm(const AForm &other) : _name(other._name), _signed(other._signed), _gradeSignIn(other._gradeSignIn), _gradeExec(other._gradeExec)
{
    std::cout << "Destructor called for " << (*this) << std::endl;
}
AForm& AForm::operator=(const AForm &other)
{
    std::cout << "Surcharge operator called" << std::endl;
    if(this != &other)
        _signed = other._signed;
    return(*this);
}

std::string AForm::getName() const
{
    return(_name);
}

int AForm::getSign() const
{
    return(_gradeSignIn);
}

int AForm::getExec() const
{
    return(_gradeExec);
}
bool AForm::getSigned() const
{
    return(_signed);
}

void AForm::setSigned() 
{
    _signed = 1;
}
void AForm::beSigned(const Bureaucrat &bur)
{
    std::cout << "be Signed " << std::endl;
    if (this->getSigned() == 1)
        throw(AlreadySigned());
    if (bur.getGrade() > this->getSign())
        throw(GradeTooLowException());
    this->setSigned();
    return;
}

void AForm::checkExecutionRights(const Bureaucrat& executor) const
{
    if (this->getSigned() == 0)
        throw(NotSigned());
    if (executor.getGrade() > this->getExec())
        throw(GradeTooHighException());
}

const char *AForm::GradeTooHighException::what() const throw()
{
    return("GradeTooHigh");
}
const char *AForm::GradeTooLowException::what() const throw()
{
    return("GradeTooLow");
}

const char *AForm::AlreadySigned::what() const throw()
{
    return("AlreadySigned");
}

const char *AForm::NotSigned::what() const throw()
{
    return("NotSigned");
}

std::ostream& operator<<(std::ostream &out, const AForm &n)
{
    out << "AForm " << n.getName() << " signGrade " << n.getSign() << " execGrade " << n.getExec();
    return(out);
}
