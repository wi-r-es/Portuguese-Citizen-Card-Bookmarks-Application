#ifndef SECURE_KEY_H
#define SECURE_KEY_H

#include <sodium.h>
#include <cstddef>

namespace eIDMW {
    class PTEID_EIDCard;
}

constexpr size_t HASH_HEX_SIZE = 65; // keysize + null terminator (64+1)
constexpr size_t HASH_SIZE = 32;
constexpr size_t PEPPER_SIZE = 32;

bool initSecureMemory();

// Hash CC number for storage/lookup
char* hashCCNumber(const char* ccNumber, const unsigned char* pepper);

class SecureKey {
private:
    char* m_key;

public:
    SecureKey(eIDMW::PTEID_EIDCard &card, const char* salt);
    
    ~SecureKey() {
        if (m_key) {
            sodium_memzero(m_key, HASH_HEX_SIZE);
            sodium_free(m_key);
        }
    }
    
    // No copy
    SecureKey(const SecureKey&) = delete;
    SecureKey& operator=(const SecureKey&) = delete;
    
    const char* get() const { return m_key; }
};

#endif