#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string publisher;
    int year;
    int pages;
    double price;
    std::string bindingType;

public:
    Book();
    Book(int id, std::string title, std::string author, std::string publisher,
         int year, int pages, double price, std::string bindingType);

    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    int getYear() const;
    int getPages() const;
    double getPrice() const;
    std::string getBindingType() const;

    void setId(int id);
    void setTitle(std::string title);
    void setAuthor(std::string author);
    void setPublisher(std::string publisher);
    void setYear(int year);
    void setPages(int pages);
    void setPrice(double price);
    void setBindingType(std::string bindingType);

    std::string toString() const;

    friend std::ostream& operator<<(std::ostream& os, const Book& book);
};

#endif 