#include "securekey.h"
#include "eidlib.h"
#include <cstring>

char* hashCCNumber(const char* ccNumber, const unsigned char* pepper) {
    unsigned char* hash = static_cast<unsigned char*>(sodium_malloc(HASH_SIZE));
    char* hexHash = static_cast<char*>(sodium_malloc(HASH_HEX_SIZE));
    
    // Same CC + same pepper = same hash (deterministic for lookup)
    crypto_generichash(hash, HASH_SIZE,
                      reinterpret_cast<const unsigned char*>(ccNumber), strlen(ccNumber),
                      pepper, PEPPER_SIZE);
    
    sodium_bin2hex(hexHash, HASH_HEX_SIZE, hash, HASH_SIZE);
    
    sodium_memzero(hash, HASH_SIZE);
    sodium_free(hash);
    
    return hexHash;  //clean up achieved by destructor
}

SecureKey::SecureKey(eIDMW::PTEID_EIDCard &card, const char* salt) {
    unsigned char* inputHash = static_cast<unsigned char*>(sodium_malloc(HASH_SIZE));
    unsigned char* derivedKey = static_cast<unsigned char*>(sodium_malloc(HASH_SIZE));
    m_key = static_cast<char*>(sodium_malloc(HASH_HEX_SIZE));
    
    crypto_generichash(inputHash, HASH_SIZE,
                      reinterpret_cast<const unsigned char*>(salt), strlen(salt),
                      nullptr, 0);
    
    eIDMW::PTEID_ByteArray hashBytes(inputHash, HASH_SIZE);
    eIDMW::PTEID_ByteArray signature = card.Sign(hashBytes, false);
    
    crypto_generichash(derivedKey, HASH_SIZE,
                      signature.GetBytes(), signature.Size(),
                      nullptr, 0);
    
    sodium_bin2hex(m_key, HASH_HEX_SIZE, derivedKey, HASH_SIZE);
    
    sodium_memzero(inputHash, HASH_SIZE);
    sodium_memzero(derivedKey, HASH_SIZE);
    sodium_free(inputHash);
    sodium_free(derivedKey);
}