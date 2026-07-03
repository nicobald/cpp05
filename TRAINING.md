# C++ Module 05 — Training Guide
## Repetition and Exceptions

---

## Notions Required

### 1. Exceptions — the basics

```cpp
try {
    // code that may throw
} catch (std::exception& e) {
    std::cout << e.what() << std::endl;
}
```

`throw` stops execution and unwinds the stack until a matching `catch` is found.
If no `catch` matches, `std::terminate()` is called and the program crashes.

**Always catch by reference** (`catch (MyEx& e)`) — catching by value causes *object slicing*
and `what()` may return the wrong string.

---

### 2. Custom exception classes

Inherit from `std::exception` and override `what()`:

```cpp
#include <exception>

class MyException : public std::exception {
public:
    const char* what() const throw() {
        return "something went wrong";
    }
};
```

`const throw()` is the C++98 way of declaring that `what()` itself will never throw.
It is **not** the same as `throw MyException()` — it is a no-throw *specification*.

> Note from the subject: **exception classes do not have to follow Orthodox Canonical Form.**
> Every other class in the module must.

---

### 3. Nested exception classes

The subject requires exceptions as inner classes of `Bureaucrat` and `Form`:

```cpp
class Bureaucrat {
public:
    class GradeTooHighException : public std::exception {
    public:
        const char* what() const throw() { return "grade too high"; }
    };
    class GradeTooLowException : public std::exception {
    public:
        const char* what() const throw() { return "grade too low"; }
    };
};
```

Thrown as:
```cpp
throw Bureaucrat::GradeTooHighException();
```

Caught as:
```cpp
try { ... }
catch (std::exception& e) { std::cout << e.what(); }
```

---

### 4. `const` members and the member initializer list

`const` members **cannot** be assigned inside the constructor body — they must be set
in the *member initializer list*:

```cpp
class Form {
private:
    const std::string _name;
    const int         _gradeToSign;
    bool              _signed;
public:
    Form(std::string name, int gradeToSign)
        : _name(name), _gradeToSign(gradeToSign), _signed(false)
    {
        // validation can go here — throw if out of range
        if (gradeToSign < 1)
            throw Form::GradeTooHighException();
    }
};
```

The copy constructor of a class with `const` members must also use the initializer list:

```cpp
Form(const Form& other)
    : _name(other._name), _gradeToSign(other._gradeToSign), _signed(other._signed) {}
```

---

### 5. `operator<<` overload

The subject requires printing objects with `<<`. Implement it as a free function:

```cpp
// in Bureaucrat.hpp
std::ostream& operator<<(std::ostream& os, const Bureaucrat& b);

// in Bureaucrat.cpp
std::ostream& operator<<(std::ostream& os, const Bureaucrat& b) {
    os << b.getName() << ", bureaucrat grade " << b.getGrade() << ".";
    return os;
}
```

Always return `os` so chaining works: `std::cout << a << b`.

---

### 6. Abstract classes and pure virtual functions

A pure virtual function forces derived classes to provide an implementation:

```cpp
class AForm {
public:
    virtual void execute(Bureaucrat const& executor) const = 0;
    virtual ~AForm() {}   // virtual destructor — mandatory
};
```

- `AForm` cannot be instantiated directly.
- Any derived class that does not override `execute()` is also abstract.
- A `AForm*` or `AForm&` can point to any concrete form — this is polymorphism.

```cpp
AForm* f = new ShrubberyCreationForm("home");
f->execute(bob);   // calls ShrubberyCreationForm::execute()
delete f;
```

Without `virtual ~AForm()`, `delete f` only calls `AForm`'s destructor — memory leak.

---

### 7. Factory pattern without if/else chains (ex03)

The subject explicitly forbids messy if/else chains in `Intern::makeForm()`.
The idiomatic C++98 solution is a table of structs mapping names to creator functions:

```cpp
// A function pointer type that creates an AForm*
typedef AForm* (*FormCreator)(const std::string& target);

struct FormEntry {
    const char*  name;
    FormCreator  create;
};

static AForm* makeShrubbery(const std::string& t) { return new ShrubberyCreationForm(t); }
static AForm* makeRobotomy (const std::string& t) { return new RobotomyRequestForm(t); }
static AForm* makePardon   (const std::string& t) { return new PresidentialPardonForm(t); }

AForm* Intern::makeForm(std::string name, std::string target) {
    FormEntry table[] = {
        { "shrubbery creation", makeShrubbery },
        { "robotomy request",   makeRobotomy  },
        { "presidential pardon",makePardon    },
    };
    for (int i = 0; i < 3; i++) {
        if (name == table[i].name) {
            std::cout << "Intern creates " << name << std::endl;
            return table[i].create(target);
        }
    }
    std::cerr << "Intern: unknown form '" << name << "'" << std::endl;
    return NULL;
}
```

---

### 8. Orthodox Canonical Form reminder

Every non-exception class must implement:

```cpp
class Foo {
public:
    Foo();
    Foo(const Foo& other);
    Foo& operator=(const Foo& other);
    ~Foo();
};
```

For classes with `const` members, `operator=` cannot reassign them.
The canonical workaround is to copy only the non-const state, or to not assign them at all.

---

## Exercises (easy → ex03 level)

---

### Exercise A — Basic throw/catch `[easy]`

Write a function `int safeDivide(int a, int b)`.
- If `b == 0`, throw a `std::string` `"division by zero"`.
- Otherwise return `a / b`.

In `main`, call it three times and catch any thrown string.

**What to learn:** basic throw/catch syntax, catching non-class types.

---

### Exercise B — `std::exception` subclass `[easy]`

Create `OutOfRangeException` inheriting from `std::exception`.
Its `what()` returns `"value out of range"`.

Write `void checkAge(int age)` that throws `OutOfRangeException` if `age < 0` or `age > 150`.

Catch it with `catch (std::exception& e)` and print `e.what()`.

**What to learn:** custom exception class, `const throw()` syntax, catching by base reference.

---

### Exercise C — `const` members + initializer list `[easy/medium]`

Create a class `Contract` with:
- `const std::string _company` (set at construction, never changes)
- `const int _salary` (set at construction, must be > 0 — throw `std::string` if not)
- `int _yearsWorked` (can increase)
- `operator<<` that prints `"Contract with <company>, salary: <salary>, years: <years>"`

Verify that you cannot do `_company = "x"` in the constructor body.

**What to learn:** const members require initializer lists; throwing from constructors.

---

### Exercise D — Nested exception classes `[medium]`

Create a class `BankAccount` with:
- `const std::string _owner`
- `double _balance`

Nested exceptions:
- `BankAccount::EmptyAccountException` — `what()` returns `"account is empty"`
- `BankAccount::NegativeAmountException` — `what()` returns `"amount must be positive"`

Methods:
- `deposit(double amount)` — throws `NegativeAmountException` if amount ≤ 0
- `withdraw(double amount)` — throws `NegativeAmountException` if amount ≤ 0, `EmptyAccountException` if balance < amount

Test all paths with `catch (std::exception& e)`.

**What to learn:** nested exception classes (same pattern as `Bureaucrat::GradeTooHighException`).

---

### Exercise E — `operator<<` + exception from constructor `[medium]`

This is a stripped-down version of **ex00**.

Create class `Rank`:
- `const std::string _title`
- `const int _level` (valid range: 1–10; throw `Rank::InvalidLevelException` otherwise)
- `operator<<` prints `"<title> [level <level>]"`

In `main`:
```cpp
try {
    Rank r1("Knight", 5);
    std::cout << r1 << std::endl;
    Rank r2("God", 0);       // throws
    std::cout << r2 << std::endl;
} catch (std::exception& e) {
    std::cout << "Exception: " << e.what() << std::endl;
}
```

**What to learn:** constructor validation + throw, const member init list, `operator<<`.

---

### Exercise F — Abstract class + pure virtual `[medium]`

Create abstract class `ALogger`:
- Pure virtual `void log(const std::string& msg) const`
- Pure virtual `std::string getType() const`
- Non-virtual `void logWithPrefix(const std::string& msg) const` — calls `log("[" + getType() + "] " + msg)`
- Virtual destructor

Implement:
- `ConsoleLogger` — prints to `std::cout`
- `ErrorLogger` — prints to `std::cerr`

In `main`, store both in an `ALogger*` array and call `logWithPrefix("hello")` on each.
Try to instantiate `ALogger` directly and observe the compile error.

**What to learn:** pure virtual, abstract class, polymorphism through base pointer, virtual destructor.

---

### Exercise G — ex00 replica: `Bureaucrat` `[ex00 level]`

Implement the exact `Bureaucrat` from the subject:

**Attributes:**
- `const std::string _name`
- `int _grade` (1 = highest, 150 = lowest)

**Nested exceptions:**
- `Bureaucrat::GradeTooHighException` — grade < 1
- `Bureaucrat::GradeTooLowException` — grade > 150

**Methods:**
- `getName()`, `getGrade()`
- `incrementGrade()` — decrements `_grade` by 1; throws if it would go below 1
- `decrementGrade()` — increments `_grade` by 1; throws if it would exceed 150
- `operator<<` — `"<name>, bureaucrat grade <grade>."`

**Test cases to cover:**
```
Bureaucrat("Alice", 1).incrementGrade()  → GradeTooHighException
Bureaucrat("Bob", 150).decrementGrade()  → GradeTooLowException
Bureaucrat("Carl", 0)                    → GradeTooHighException
Bureaucrat("Dave", 151)                  → GradeTooLowException
```

---

### Exercise H — ex01 replica: `Form` + `signForm` `[ex01 level]`

Add a `Form` class (reuse `Bureaucrat` from above):

**Attributes (all private):**
- `const std::string _name`
- `bool _signed` (false at construction)
- `const int _gradeToSign`
- `const int _gradeToExecute`

**Nested exceptions:**
- `Form::GradeTooHighException`
- `Form::GradeTooLowException`

**Methods:**
- Getters for all four attributes
- `operator<<` — prints all form info
- `beSigned(const Bureaucrat& b)` — signs if `b.getGrade() <= _gradeToSign`, else throws `Form::GradeTooLowException`

**Add to `Bureaucrat`:**
- `signForm(Form& f)` — calls `f.beSigned(*this)`, prints:
  - `"<name> signed <formName>"` on success
  - `"<name> couldn't sign <formName> because <reason>."` on failure

---

### Exercise I — ex02 replica: `AForm` + concrete forms `[ex02 level]`

Rename `Form` to `AForm`. Add pure virtual:
```cpp
virtual void execute(Bureaucrat const& executor) const = 0;
```

`execute()` must verify: form is signed **and** executor's grade ≤ `_gradeToExecute`.
Throw `Form::GradeTooLowException` otherwise (check in the base class for elegance).

Concrete forms (constructor takes `std::string target`):

| Class | gradeToSign | gradeToExecute | Action |
|---|---|---|---|
| `ShrubberyCreationForm` | 145 | 137 | writes ASCII trees to `<target>_shrubbery` |
| `RobotomyRequestForm` | 72 | 45 | 50% success message, 50% failure |
| `PresidentialPardonForm` | 25 | 5 | `"<target> has been pardoned by Zaphod Beeblebrox."` |

Add to `Bureaucrat`:
- `executeForm(AForm const& form)` — prints `"<name> executed <form>"` or error message

For `RobotomyRequestForm`, use `std::rand()` (seed with `std::srand(std::time(NULL))`).

---

### Exercise J — ex03 replica: `Intern` + factory without if/else `[ex03 level]`

Implement `Intern`:
- No name, grade, or unique characteristics
- OCF applies
- `AForm* makeForm(std::string formName, std::string target)`
  - Creates and returns the right form
  - Prints `"Intern creates <formName>"`
  - If name is unknown: print an error, return `NULL`
  - **No if/else chains** — use a lookup table (see section 7 above)

Test:
```cpp
Intern someIntern;
AForm* rrf = someIntern.makeForm("robotomy request", "Bender");
// use rrf, then delete it
delete rrf;
```

---

## Traps to Avoid

| Trap | Consequence | Fix |
|---|---|---|
| Catching by value `catch (MyEx e)` | Object slicing, wrong `what()` | Always catch by `const` reference |
| Missing `virtual` destructor | Memory leak on `delete base_ptr` | Add `virtual ~Base() {}` to any polymorphic base |
| Assigning `const` member in constructor body | Compile error | Use member initializer list |
| Forgetting self-assignment check in `operator=` | `delete _ptr; read freed memory` | Add `if (this != &other)` guard |
| Catch order: base before derived | Derived `catch` is unreachable | Always put derived catches first |
| Implementing functions in headers | Grade = 0 per the subject rules | Only declarations in `.hpp`, definitions in `.cpp` |
| Using `using namespace std;` | Grade = -42 per the subject rules | Always qualify: `std::cout`, `std::string` |
| STL containers (`std::vector`, etc.) | Grade = -42 (forbidden until mod 08) | Use raw arrays |
