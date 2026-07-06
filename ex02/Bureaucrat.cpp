#include "Bureaucrat.hpp"
#include "AForm.hpp"

Bureaucrat::Bureaucrat() : _name("bob"), _grade(10)
{
    std::cout << "Constructor called for " << (*this) << std::endl;
}

Bureaucrat::~Bureaucrat()
{
        std::cout << "destructor called for " << (*this) << std::endl;
}

Bureaucrat::Bureaucrat(const std::string name, int grade) : _name(name), _grade(grade)
{
    if (grade < 1)
        throw(GradeToHigh());
    else if (grade > 150)
        throw(GradeToLow());
    std::cout << "Constructor called for " << (*this) << std::endl;
}
Bureaucrat::Bureaucrat(const Bureaucrat& other) : _name(other._name), _grade(other._grade)
{
    std::cout << "Copy Constructor called for " << (*this) << std::endl;
}
Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other)
{
    std::cout << "Bureaucrat Copy assignment operator called" << std::endl;
    if (this != &other)
        _grade = other._grade;
    return(*this);
}

std::string Bureaucrat::getName() const
{
    return (_name);
}
	
int Bureaucrat::getGrade() const
{
    return (_grade);
}
void Bureaucrat::incGrade(const int grade)
{
    _grade -= grade;
    if (_grade < 1)
        throw(GradeToHigh());
    std::cout << "incGrade called" << std::endl;
}
void Bureaucrat::decGrade(const int grade)
{
    _grade += grade;
    if (_grade > 150)
        throw(GradeToLow());
    std::cout << "decGrade called" << std::endl;
}
const char *Bureaucrat::GradeToHigh::what() const throw()
{
	return("grade too high");
};
const char *Bureaucrat::GradeToLow::what() const throw()
{
	return("grade too low");
};

void Bureaucrat::executeForm(AForm const &form)
{
    std::cout << "ExecuteForm called" << std::endl;
    try
    {
        form.execute(*this);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
}

void Bureaucrat::signForm(AForm& form)
{
    try
    {
        form.beSigned(*this);
        std::cout << _name << " signed " << form.getName() << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << _name << " couldn't sign " << form.getName() << " because " << e.what() << std::endl;
    }
}

std::ostream& operator<<(std::ostream& out, Bureaucrat& n)
{
    out << "Bureaucrat " << n.getName() << " grade " << n.getGrade() << std::endl;
    return (out); 
}