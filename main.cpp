#include <iostream>
#include <vector>
#include <windows.h>
#include "Book.h"
#include "Logger.h"
#include "DatabaseManager.h"

using namespace std;

void printByAuthor(const vector<Book>& books, const string& author, Logger& logger) {
    logger.log("Req: books author " + author);
    cout << "\n--- author books " << author << " ---" << endl;
    for (const auto& book : books) {
        if (book.getAuthor() == author) cout << book << endl;
    }
}

void printByPublisher(const vector<Book>& books, const string& publisher, Logger& logger) {
    logger.log("Req: publisher books " + publisher);
    cout << "\n publisher books " << publisher << " ---" << endl;
    for (const auto& book : books) {
        if (book.getPublisher() == publisher) cout << book << endl;
    }
}

void printAfterYear(const vector<Book>& books, int year, Logger& logger) {
    logger.log("Req: books after " + to_string(year) + " year");
    cout << "\n--- books, published after " << year << " year ---" << endl;
    for (const auto& book : books) {
        if (book.getYear() > year) cout << book << endl;
    }
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    Logger logger("app_log.txt");
    logger.log("Start prog...");

    vector<Book> library;
    library.push_back(Book(1, "Тіні забутих предків", "Коцюбинський М.", "Фоліо", 2010, 320, 150.50, "Тверда"));
    library.push_back(Book(2, "Кобзар", "Шевченко Т.", "А-БА-БА-ГА-ЛА-МА-ГА", 2020, 400, 350.00, "Тверда"));
    library.push_back(Book(3, "Intermezzo", "Коцюбинський М.", "Основи", 2018, 120, 100.00, "М'яка"));
    library.push_back(Book(4, "Тигролови", "Багряний І.", "Фоліо", 2015, 280, 180.00, "Тверда"));
    
    printByAuthor(library, "Коцюбинський М.", logger);
    printByPublisher(library, "Фоліо", logger);
    printAfterYear(library, 2015, logger);

    DatabaseManager dbManager("localhost", "username", "password", "database", logger);
    
    dbManager.createTable();
    dbManager.saveBooks(library);

    logger.log("App ended execution.");
    return 0;
}