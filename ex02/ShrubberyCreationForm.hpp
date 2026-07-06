#pragma once

#include "AForm.hpp"

class ShrubberyCreationForm : public AForm
{
private:
    const std::string _name;
    bool _signed;
    const int _gradeSignIn;
    const int _gradeExec;
public:
    ShrubberyCreationForm();
    ShrubberyCreationForm(std::string _name, int sign, int exec);
    ShrubberyCreationForm(ShrubberyCreationForm &other);
    ShrubberyCreationForm& operator=(const ShrubberyCreationForm &other);
    ~ShrubberyCreationForm();
    std::string getName() const;
    bool getSigned() const;
    void setSigned();
	int getSign() const;
    int getExec() const;
    void beSigned(Bureaucrat &bur);
    void Fexecute(Bureaucrat const & executor) const;
    class GradeTooHighException : std::exception
    {
        const char *what() const throw();
    };
    class GradeTooLowException : public std::exception
    {
        const char* what() const throw();
    };
    class AlreadySigned : public std::exception
    {
        const char* what() const throw();
    };
    class NotSigned : public std::exception
    {
        const char* what() const throw();
    };
};

std::ostream& operator<<(std::ostream &out, AForm &n);