#include "database.h"

std::unique_ptr<pqxx::connection> Database::conn_ = nullptr;
std::mutex Database::mutex_;

Database& Database::instance(){
    static Database db;
    return db;
}

void Database::connect(const std::string& conn_str){
    std::lock_guard<std::mutex> lock(mutex_);
    conn_ = std::make_unique<pqxx::connection>(conn_str);
    if (!conn_->is_open()){
        throw std::runtime_error("Failed to connect to dartabse");
    }
    prepare_statements();
}

void Database::disconnect() {
    std::lock_guard<std::mutex> lock(mutex_);
    conn_->close();
    conn_.reset();            
}

pqxx::connection& Database::connection() {
    std::lock_guard<std::mutex> lock(mutex_);
    if(!conn_ || !conn_->is_open()) {
        throw std::runtime_error("Not connected to  datbase");
    }
    return *conn_;
}


void Database::prepare_statements(){
    conn_->prepare("user_select", 
                "SELECT id FROM users WHERE cc_hash=$1");
    conn_->prepare("user_insert", 
                "INSERT INTO users(id,cc_hash) VALUES (DEFAULT,$1) RETURNING id");
    conn_->prepare("bookmark_insert", 
                "INSERT INTO bookmarks VALUES (DEFAULT, $1, pgp_sym_encrypt($2, $3, 'cipher-algo=aes256'))");
    conn_->prepare("bookmarks_select", 
                "SELECT pgp_sym_decrypt(encrypted_bookmark::bytea,$1) ,created_at FROM bookmarks WHERE user_id=$2");
        
};