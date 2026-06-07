#ifndef DATABASE_H
#define DATABASE_H
#include <string>
#include <memory>
#include <iostream>
#include <pqxx/pqxx>
#include <mutex>


// inspired from https://refactoring.guru/design-patterns/singleton/cpp/example
class Database {
    private: 
        static std::unique_ptr<pqxx::connection> conn_;
        static std::mutex mutex_;
        Database() = default;
        ~Database() = default;

        void prepare_statements();

    public:
        // singleton should not be cloneable
        Database(const Database&) = delete;
        // singletons should be assignable
        Database& operator=(const Database&) = delete;

        static Database& instance();

        void connect(const std::string& conn_str);

        void disconnect();

        pqxx::connection& connection();
   
};
#endif
