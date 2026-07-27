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
    void checkExecutionRights(Bureaucrat const & executor) const;
    public:
    AForm();
    AForm(std::string _name, int sign, int exec);
    AForm(const AForm &other);
    AForm& operator=(const AForm &other);
    virtual ~AForm();
    std::string getName() const;
    bool getSigned() const;
    void setSigned();
	int getSign() const;
    int getExec() const;
    void beSigned(const Bureaucrat &bur);
    virtual void execute(Bureaucrat const & executor) const = 0;
    class GradeTooHighException : public std::exception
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


std::ostream& operator<<(std::ostream &out, const AForm &n);