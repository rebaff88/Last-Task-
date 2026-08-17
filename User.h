#ifndef USER_H
#define USER_H

#include <string>

enum class Role {
    USER,
    ADMIN
};

struct User {
    int id;
    std::string name;
    std::string email;
    Role role;
};

std::string roleToString(Role role);

#endif
