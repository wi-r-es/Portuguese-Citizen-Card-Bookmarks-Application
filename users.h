#ifndef USERS_H
#define USERS_H

#include <iostream>
#include <string>

#include <pqxx/pqxx>
#include <pqxx/except.hxx>

using namespace std;

// pepper = secret key. same as salt, but it is not saved in the database.
bool initPepper();
const unsigned char* getPepper();
string registerUser(const char* ccNumber);
optional<string> findUser(const char* ccNumber);

class SecureHash {
    char* m_hash;
    public:
        SecureHash(const char* ccNumber, const unsigned char* pepper);
        ~SecureHash();
        const char* get() const { return m_hash; }
        
        // No copy
        SecureHash(const SecureHash&) = delete;
        SecureHash& operator=(const SecureHash&) = delete;
};


#endif