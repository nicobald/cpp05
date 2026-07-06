#pragma once

#include "AForm.hpp"

class PresidentialPardonForm : public AForm
{
private:
    const std::string _name;
    bool _signed;
    const int _gradeSignIn;
    const int _gradeExec;
public:
    PresidentialPardonForm();
    PresidentialPardonForm(std::string _name, int sign, int exec);
    PresidentialPardonForm(PresidentialPardonForm &other);
    PresidentialPardonForm& operator=(const PresidentialPardonForm &other);
    ~PresidentialPardonForm();
    std::string getName() const;
    bool getSigned() const;
    void setSigned();
	int getSign() const;
    int getExec() const;
    void beSigned(Bureaucrat &bur);
    void Fexecute(const Bureaucrat & executor) const;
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