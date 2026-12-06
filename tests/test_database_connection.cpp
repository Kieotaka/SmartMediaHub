#include "database/Database.h"

#include <iostream>
#include <exception>

int main()
{
    try
    {
        Database database(
            "host=localhost "
            "port=5432 "
            "dbname=smart_media_hub "
            "user=smh_user "
            "password=smh_local_2026");

        if (database.isConnected())
        {
            std::cout << "Successfully connected to PostgreSQL!"
                      << std::endl;
            return 0;
        }

        std::cerr << "Database connection failed." << std::endl;
        return 1;
    }
    catch (const std::exception &exception)
    {
        std::cerr << "Database error: "
                  << exception.what() << std::endl;
        return 1;
    }
}