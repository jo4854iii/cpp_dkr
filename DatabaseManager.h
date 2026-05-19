#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <string>
#include <vector>
#include <mysql.h>
#include "Book.h"
#include "Logger.h"

class DatabaseManager {
private:
    MYSQL* conn;
    Logger& logger;
    
    std::string escapeSQL(const std::string& str);

public:

    DatabaseManager(const std::string& host, const std::string& user, 
                    const std::string& password, const std::string& dbName, Logger& logger);
    ~DatabaseManager();

    void createTable();
    void saveBooks(const std::vector<Book>& books);
};

#endif 