#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

Intern::Intern()
{
}

Intern::Intern(const Intern & other)
{
    (void)other;
}

Intern & Intern::operator=(const Intern & other)
{
    (void)other;
    return (*this);
}

Intern::~Intern()
{
}

AForm *Intern::makeForm(std::string name, std::string target)
{
    const std::string formNames[3] = {
        "shrubbery creation",
        "robotomy request",
        "presidential pardon"
    };
    int index = -1;

    for (int i = 0; i < 3; i++)
    {
        if (name == formNames[i])
            index = i;
    }

    switch (index)
    {
        case 0:
            std::cout << "Intern creates " << name << std::endl;
            return (new ShrubberyCreationForm(target, 145, 137));
        case 1:
            std::cout << "Intern creates " << name << std::endl;
            return (new RobotomyRequestForm(target, 72, 45));
        case 2:
            std::cout << "Intern creates " << name << std::endl;
            return (new PresidentialPardonForm(target, 25, 5));
        default:
            std::cerr << "Intern: unknown form '" << name << "'" << std::endl;
            return (NULL);
    }
}
