#include "User.h"

std::string roleToString(Role role) {
    return role == Role::ADMIN ? "ADMIN" : "USER";
}
