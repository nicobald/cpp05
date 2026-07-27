#include "ShrubberyCreationForm.hpp"

ShrubberyCreationForm::ShrubberyCreationForm() : AForm("Default", 145, 137)
{
    std::cout << "Default constructor Called" << std::endl;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
    std::cout << "Constructor Called" << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm(std::string _name, int sign, int exec) : AForm(_name, sign, exec)
{
    std::cout << "Constructor called" << std::endl;
}
ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)  : AForm(other.getName(), other.getSign(), other.getExec())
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

void ShrubberyCreationForm::execute(Bureaucrat const & executor) const
{
    this->checkExecutionRights(executor);
    std::cout << "Exec Shrubbery creation Form" << std::endl;
    std::string filename = this->_name + "_shrubbery";
    std::ofstream file(filename.c_str());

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