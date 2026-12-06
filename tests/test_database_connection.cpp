
#include "database/Database.h"

#include <cstdlib>
#include <iostream>
#include <exception>

int main()
{
    const char *connectionString = std::getenv("SMH_DB_CONNECTION");

    if (connectionString == nullptr || connectionString[0] == '\0')
    {
        std::cerr << "Environment variable SMH_DB_CONNECTION is not set.\n";
        return 1;
    }

    try
    {
        Database database(connectionString);

        if (database.isConnected())
        {
            std::cout << "Successfully connected to PostgreSQL!\n";
            return 0;
        }

        std::cerr << "Database connection failed.\n";
        return 1;
    }
    catch (const std::exception &exception)
    {
        std::cerr << "Database error: " << exception.what() << '\n';
        return 1;
    }
}
