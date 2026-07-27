#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"

int main()
{
    Intern someIntern;
    Bureaucrat bob("Bob", 1);

    std::string formTypes[] = {
        "shrubbery creation",
        "robotomy request",
        "presidential pardon",
        "unknown form"
    };

    for (int i = 0; i < 4; i++)
    {
        std::cout << "---TEST " << formTypes[i] << "---" << std::endl;
        AForm *form = someIntern.makeForm(formTypes[i], "Bender");
        if (!form)
            continue;
        try
        {
            bob.signForm(*form);
            bob.executeForm(*form);
        }
        catch (const std::exception & e)
        {
            std::cerr << "Exception caught: " << e.what() << std::endl;
        }
        delete form;
    }
    return (0);
}
