#include "users.h"
#include "securekey.h"
#include "database.h"

namespace {
    unsigned char PEPPER[PEPPER_SIZE];
}

bool initPepper() {
    const char* hex = getenv("CC_HASH_PEPPER");
    if (!hex) return false;
    
    sodium_hex2bin(PEPPER, PEPPER_SIZE, hex, strlen(hex),
                   nullptr, nullptr, nullptr);
    return true;
}

const unsigned char* getPepper() {
    return PEPPER;
}


SecureHash::SecureHash(const char* ccNumber, const unsigned char* pepper) {
        m_hash = hashCCNumber(ccNumber, pepper);
}
/**
 * Deals with the memory cleanup with more ease than manually calling
 */
SecureHash::~SecureHash() {
    if (m_hash) {
        sodium_memzero(m_hash, HASH_HEX_SIZE);
        sodium_free(m_hash);
    }
}



// Register user
std::string registerUser(const char* ccNumber) {
    char* ccHash = hashCCNumber(ccNumber, PEPPER);
    cout << "[ccHash]: " << ccHash << "\n";
    
    pqxx::work w(Database::instance().connection());
    pqxx::result r = w.exec_prepared("user_insert", ccHash);
    w.commit();

    return r[0][0].as<string>();;
}

// Find user by CC number
optional<string> findUser(const char* ccNumber) {
    char* ccHash = hashCCNumber(ccNumber, PEPPER);
    
    pqxx::work w(Database::instance().connection());
    pqxx::result r = w.exec_prepared("user_select", ccHash);
    w.commit();

    if (r.empty()) return nullopt;
    return r[0][0].as<string>();
}