
#include "database/Database.h"

#include <stdexcept>
#include <utility>

Database::Database(const std::string& connectionString)
    : connection_(std::make_unique<pqxx::connection>(connectionString))
{
    if (!connection_->is_open())
    {
        throw std::runtime_error(
            "Failed to connect to PostgreSQL database.");
    }
}

Database::~Database() = default;

bool Database::isConnected() const
{
    return connection_ != nullptr && connection_->is_open();
}

pqxx::connection& Database::getConnection()
{
    if (!isConnected())
    {
        throw std::runtime_error(
            "Database connection is not available.");
    }

    return *connection_;
}
