#pragma once

#include "Bureaucrat.hpp"
#include <string>

class AForm
{
protected:
    const std::string _name;
    bool _signed;
    const int _gradeSignIn;
    const int _gradeExec;
    public:
    virtual void Fexecute(Bureaucrat const & executor) const = 0;
    AForm();
    AForm(std::string _name, int sign, int exec);
    AForm(AForm &other);
    AForm& operator=(const AForm &other);
    virtual ~AForm();
    std::string getName() const;
    bool getSigned() const;
    void setSigned();
	int getSign() const;
    int getExec() const;
    void beSigned(Bureaucrat &bur);
    virtual void execute(Bureaucrat const & bur) const;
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