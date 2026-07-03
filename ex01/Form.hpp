#pragma once

#include "Bureaucrat.hpp"
#include <string>

class Form
{
private:
    const std::string _name;
    bool _signed;
    const int _gradeSignIn;
    const int _gradeExec;
public:
    Form();
    Form(std::string _name, int sign, int exec);
    Form(Form &other);
    Form& operator=(const Form &other);
    ~Form();
    std::string getName() const;
    bool getSigned() const;
    void setSigned();
	int getSign() const;
    int getExec() const;
    void beSigned(Bureaucrat &bur);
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
};


std::ostream& operator<<(std::ostream &out, Form &n);