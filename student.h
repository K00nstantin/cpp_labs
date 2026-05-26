#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

struct Student {
    std::string fullName;
    int age;
    std::string group;
    int grade;
};

extern std::vector<Student> students;

#endif 