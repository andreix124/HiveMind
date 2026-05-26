#pragma once

class Error {
    const char* msg;
public:
    Error(const char* m) : msg(m) {}
    const char* what() const {
         return msg; 
        }
};
