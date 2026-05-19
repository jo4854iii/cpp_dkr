#include "DatabaseManager.h"
#include <iostream>

using namespace std;

DatabaseManager::DatabaseManager(const string& host, const string& user, 
    const string& password, const string& dbName, Logger& log): logger(log) {
    conn = mysql_init(nullptr);
    if (conn == nullptr) {
        string err = "MySQL INIT ERROR";
        logger.log(err);
        cerr << err << endl;
        return;
    }

    if (mysql_real_connect(conn, host.c_str(), user.c_str(), password.c_str(), dbName.c_str(), 0, nullptr, 0) == nullptr) {
        string err = "MySQL Database connection error: ";
        err += mysql_error(conn);
        logger.log(err);
        cerr << err << endl;
    } else {
        logger.log("MySQL Database connection succcessful: " + dbName);
    }
}

DatabaseManager::~DatabaseManager() {
    if (conn != nullptr) {
        mysql_close(conn);
        logger.log("Closed MySQL connection.");
    }
}

string DatabaseManager::escapeSQL(const string& str) {
    if (!conn) return str;
    char* buffer = new char[str.length() * 2 + 1];
    mysql_real_escape_string(conn, buffer, str.c_str(), str.length());
    string escaped(buffer);
    delete[] buffer;
    
    return escaped;
}

void DatabaseManager::createTable() {
    if (!conn) return;

    string sql = "CREATE TABLE IF NOT EXISTS Books ("
                      "ID INT PRIMARY KEY, "
                      "Title VARCHAR(255) NOT NULL, "
                      "Author VARCHAR(255) NOT NULL, "
                      "Publisher VARCHAR(255) NOT NULL, "
                      "Year INT NOT NULL, "
                      "Pages INT NOT NULL, "
                      "Price DOUBLE NOT NULL, "
                      "BindingType VARCHAR(50) NOT NULL);";

    if (mysql_query(conn, sql.c_str())) {
        logger.log("Table creating error: " + string(mysql_error(conn)));
    } else {
        logger.log("Table Books ready.");
    }
}

void DatabaseManager::saveBooks(const vector<Book>& books) {
    if (!conn) return;

    for (const auto& book: books) {
        string sql = "INSERT INTO Books (ID, Title, Author, Publisher, Year, Pages, Price, BindingType) "
                          "VALUES (" + to_string(book.getId()) + ", '" 
                          + escapeSQL(book.getTitle()) + "', '" 
                          + escapeSQL(book.getAuthor()) + "', '" 
                          + escapeSQL(book.getPublisher()) + "', " 
                          + to_string(book.getYear()) + ", " 
                          + to_string(book.getPages()) + ", " 
                          + to_string(book.getPrice()) + ", '" 
                          + escapeSQL(book.getBindingType()) + "') "
                          "ON DUPLICATE KEY UPDATE "
                          "Title=VALUES(Title), Author=VALUES(Author), Publisher=VALUES(Publisher), "
                          "Year=VALUES(Year), Pages=VALUES(Pages), Price=VALUES(Price), BindingType=VALUES(BindingType);";

        if (mysql_query(conn, sql.c_str())) {
            logger.log("Inserting error for ID " + to_string(book.getId()) + ": " + string(mysql_error(conn)));
        }
    }
    logger.log("Books array saved in MySQL.");
}