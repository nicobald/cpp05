#include "ShrubberyCreationForm.hpp"

ShrubberyCreationForm::ShrubberyCreationForm() : _name("Default"), _signed(0), _gradeExec(137), _gradeSignIn(145)
{
    std::cout << "Default constructor Called" << std::endl;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
    std::cout << "Constructor Called" << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm(std::string _name, int sign, int exec) : _name(_name), _signed(0), _gradeExec(exec), _gradeSignIn(sign)
{
    std::cout << "Constructor called" << std::endl;
}
ShrubberyCreationForm::ShrubberyCreationForm(ShrubberyCreationForm &other)  : _name(other._name), _signed(0), _gradeExec(other._gradeExec), _gradeSignIn(other._gradeSignIn)
{
    std::cout << "Copy Constructor called" << std::endl;
}
ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
    std::cout << "Operator overload" << std::endl;
    if (this != &other)
        _signed = other._signed;
    return(*this);
}

std::string ShrubberyCreationForm::getName() const
{
    return(_name);
}

int ShrubberyCreationForm::getSign() const
{
    return(_gradeSignIn);
}

int ShrubberyCreationForm::getExec() const
{
    return(_gradeExec);
}
bool ShrubberyCreationForm::getSigned() const
{
    return(_signed);
}

void ShrubberyCreationForm::setSigned() 
{
    _signed = 1;
}
void ShrubberyCreationForm::beSigned(Bureaucrat &bur)
{
    std::cout << "be Signed " << std::endl;
    if (this->getSigned() == 1)
        throw(AlreadySigned());
    if (bur.getGrade() > this->getSign())
        throw(GradeTooLowException());
    this->setSigned();
    return;
}

void ShrubberyCreationForm::Fexecute(Bureaucrat const & executor)
{
    std::cout << "Exec Shrubbery creation Form" << std::endl;
    //checker si il est signer
    if (this->getSigned() == 0)
        throw(NotSigned());
    //checker si e bur a le grade pour signer
    if (executor.getGrade() > this->getExec())
        throw(GradeTooHighException());
    //exec
    std::string filename = this->_name + "_shrubbery";
    std::ofstream file(filename.c_str()); // ofstream veut un const char*, pas std::string, en C++98

    if (!file.is_open())
    {
        std::cerr << "Error: could not create file " << filename << std::endl;
        return;
    }
    file << "        *\n";
    file << "       ***\n";
    file << "      *****\n";
    file << "     *******\n";
    file << "    *********\n";
    file << "         |\n";
    file << "         |\n";
    file.close();
}

const char *ShrubberyCreationForm::GradeTooHighException::what() const throw()
{
    return("GradeTooHigh");
}
const char *ShrubberyCreationForm::GradeTooLowException::what() const throw()
{
    return("GradeTooLow");
}

const char *ShrubberyCreationForm::AlreadySigned::what() const throw()
{
    return("AlreadySigned");
}

const char *ShrubberyCreationForm::NotSigned::what() const throw()
{
    return("NotSigned");
}