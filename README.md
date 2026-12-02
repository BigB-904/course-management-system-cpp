# Course Management System (C++ OOP)

A console app for an online learning platform, written as our **Object-Oriented Programming semester project**. Admins manage courses and instructors, instructors set assignments and issue certificates, and students enroll, submit work, take a quiz and talk in study groups. Each OOP concept from the course brief is used somewhere real in the program.

## Authors

| Name | Roll number | GitHub |
| --- | --- | --- |
| Muhammad Bilal | 23i-0595 | [@BigB-904](https://github.com/BigB-904) |
| Tayyab Sulaiman | 23i-0542 | |

## What each role can do

**Admin**
- Add and remove courses
- Assign an instructor to a course
- Generate a system report (printed, and saved to a file)
- Issue certificates
- Broadcast notifications
- Compare two students' courses: shared courses with `&`, all courses with `|`
- List every user through `Person*` pointers (polymorphism)

**Instructor**
- Create assignments
- Monitor a student's progress
- Issue certificates
- Message students
- View their own profile and assigned courses

**Student**
- Enroll in courses
- Submit assignments
- Take a short multiple-choice OOP quiz
- View their profile and certificates
- Create, join and view study groups, and post to a group's discussion board

Each menu acts on whoever logged in. Everything the program records is written to plain text files under `data/output/`:
- `course_log.txt`
- `notifications.txt`
- `report.txt`
- `submissions.txt`
- `discussions.txt`

## OOP concepts and where they are

| Concept | Where it shows up |
| --- | --- |
| **Abstract class** | `Person` has three pure virtual functions (`displayInfo`, `getRole`, `sendNotification`), so a plain `Person` can't be created |
| **Public inheritance** | `Student : public Person` and `Instructor : public Person` |
| **Private inheritance** | `Admin : private Person`. Outside code can't treat an admin as a generic `Person`, and only `getName` is re-exposed with `using` |
| **Polymorphism** | Admin option 10 stores instructors and students in a `Person*` array. Each call runs the derived class's own `getRole()` |
| **Composition** | A `Course` owns copies of its `Module`s. They are created and destroyed with the course |
| **Aggregation** | An `Instructor` keeps the codes of the courses assigned to them. A course and its instructor exist on their own |
| **Association** | A `Course` keeps a roster of enrolled students, and a `Student` keeps the courses they enrolled in |
| **Operator overloading** | Students: `[]` `()` `&` `\|` `==` `<<` `>>`. Courses and groups: `+` `-`. Instructors: `+` announces an assignment. Most classes also overload `==` `=` `<<` `>>` |
| **Static members** | `Group::inc` hands out group IDs, `Group::liveGroups` counts live groups, and `Group::handleDiscussions()` is a static function |
| **Dynamic memory** | Every list (courses, students, sections, certificates, members) is a `new[]` array grown or shrunk by one. Copy constructors and `operator=` make deep copies (rule of three) |
| **File handling** | Logins are read from `data/*.txt`, and every action is appended to a log in `data/output/` |

## Class diagram

The diagram we drew for the project is in [docs/UML.pdf](docs/UML.pdf). Here is the code as it stands:

```mermaid
classDiagram
    class Person {
        <<abstract>>
        #name
        #ID
        #email
        +displayInfo()*
        +getRole()*
        +sendNotification()*
    }
    Person <|-- Student : public
    Person <|-- Instructor : public
    Person <|-- Admin : private

    Course *-- Module : composition
    Instructor o-- Course : aggregation
    Course --> Student : roster
    Student ..> Certificate : earns
    Instructor ..> Assignment : creates
    Student ..> Assessment : takes
    Admin ..> Notification : sends
    Group --> Student : members
```

## Build and run

Requirements: a C++17 compiler (g++, clang++ or MSVC). There are no other dependencies.

```bash
make        # builds ./cms
make run    # builds and runs it
```

Without `make`:

```bash
g++ -std=c++17 -O2 src/*.cpp -o cms
./cms
```

Run it from the project folder, because it reads the accounts in `data/`. On Windows with MinGW the same `g++` command works. Then run `cms.exe`.

### Demo accounts

All names and emails are made up.

| Role | Email | Password |
| --- | --- | --- |
| Admin | `admin@example.com` | `admin123` |
| Instructor | `sara.khan@example.com` | `sara123` |
| Student | `ali.raza@student.example.com` | `ali123` |
| Student | `fatima.noor@student.example.com` | `fatima123` |

The rest are in [data/](data/): five instructors and six students. To add an account, add an `email password` line to the right file.

When a certificate is issued, the program simulates whether the student passed the course (a 50/50 roll). Set `CMS_SEED` to a number to get the same results every run, for example `CMS_SEED=7 ./cms`.

## A short session

```
--- Student Operations ---
Enter your choice: 1
Course code: CS1004
Student enrolled: Ali Raza
Enrolled successfully

Enter your choice: 9
Groups: 1 (2 members) 2 (1 members)
Group ID: 1
Message: Hello team, quiz prep tonight?
Posted to group 1's discussion.
```

## Changes since we submitted it

The submitted version only ran on the laptop it was written on, and several features crashed or did nothing. This version keeps the same design and classes, with these fixes:

**Running it**
- File paths pointed to one laptop's Desktop. They are now relative paths under `data/`.
- Login checked the email against one file and the password against a shared password file, so any listed password worked for any account. Each account now has its own password on the same line.
- The student and instructor menus now act on the user who logged in.
- Choosing 0 in the student menu used to quit the whole program. It now logs out.
- Typing a letter where a number was expected sent the menus into an endless loop.

**Crashes and memory bugs**
- Removing a course with an unknown code replaced the whole course list with blank courses.
- Removing a student from an empty roster allocated `new string[-1]`.
- `Module`'s copy constructor wrote into an array it never allocated.
- `Student` and `Instructor` free their arrays in the destructor but had no copy constructor, so a copy freed the same array twice.
- `Student::setCertificates` deleted the wrong array.
- `Group::addMember` wrote past the end of its array and never kept the new member.
- Viewing a study group used the typed number as an unchecked array index.

**Wrong results**
- `Student::getStudentID` returned the GPA.
- `Assignment::setAssignmentID` overwrote the description.
- An `Instructor::operator()` overload had a default argument that made calls ambiguous.

**Other changes**
- The program builds cleanly with `-Wall -Wextra -pedantic`.
- It runs clean under AddressSanitizer.
- The real classmates' names in the sample data were replaced with made-up ones.

## Project structure

```
src/
  Person.h/.cpp        abstract base class
  Student, Instructor  public inheritance from Person
  Admin                private inheritance from Person
  Course, Module       composition
  Assignment, Assessment, Certificate, Group, Notification
  Paths.h              every file path in one place
  Main.cpp             logins, menus and sample data
data/                  demo accounts (data/output/ is created at run time)
docs/UML.pdf           our class diagram
```

## Note

We first drafted the class prototypes with ChatGPT. We wrote all the logic ourselves.

## License

[MIT](LICENSE)
