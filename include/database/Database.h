
#pragma once

#include <memory>
#include <string>

#include <pqxx/pqxx>

class Database
{
public:
    explicit Database(const std::string& connectionString);

    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool isConnected() const;

    pqxx::connection& getConnection();

private:
    std::unique_ptr<pqxx::connection> connection_;
};
