#include "Form.hpp"

Form::Form() : _name("Default"), _signed(0), _gradeSignIn(50), _gradeExec(50)
{
    std::cout << "Constructor called for " << (*this) << std::endl;
}

Form::~Form()
{
    std::cout << "Destructor called for " << (*this) << std::endl;
}

Form::Form(std::string name, int sign, int exec) : _name(name), _signed(0), _gradeSignIn(sign), _gradeExec(exec)
{
    if (sign < 1 || exec < 1)
        throw(Form::GradeTooHighException());
    if (sign > 150 || exec > 150)
        throw(Form::GradeTooLowException());
    std::cout << "Constructor called for " << (*this) << std::endl;
}

Form::Form(const Form &other) : _name(other._name), _signed(other._signed), _gradeSignIn(other._gradeSignIn), _gradeExec(other._gradeExec)
{
    std::cout << "Destructor called for " << (*this) << std::endl;
}
Form& Form::operator=(const Form &other)
{
    std::cout << "Surcharge operator called" << std::endl;
    if(this != &other)
        _signed = other._signed;
    return(*this);
}

std::string Form::getName() const
{
    return(_name);
}

int Form::getSign() const
{
    return(_gradeSignIn);
}

int Form::getExec() const
{
    return(_gradeExec);
}
bool Form::getSigned() const
{
    return(_signed);
}

void Form::setSigned() 
{
    _signed = 1;
}
void Form::beSigned(const Bureaucrat &bur)
{
    std::cout << "be Signed " << std::endl;
    if (this->getSigned() == 1)
        throw(AlreadySigned());
    if (bur.getGrade() > this->getSign())
        throw(GradeTooLowException());
    this->setSigned();
    return;
}

const char *Form::GradeTooHighException::what() const throw()
{
    return("GradeTooHigh");
}
const char *Form::GradeTooLowException::what() const throw()
{
    return("GradeTooLow");
}

const char *Form::AlreadySigned::what() const throw()
{
    return("AlreadySigned");
}

std::ostream& operator<<(std::ostream &out, const Form &n)
{
    out << "Form " << n.getName() << " signGrade " << n.getSign() << " execGrade " << n.getExec();
    return(out);
}
