#include "Book.h"
#include <sstream>

using namespace std;

Book::Book() : id(0), title(""), author(""), publisher(""), year(0), pages(0), price(0.0), bindingType("") {}

Book::Book(int id, string title, string author, string publisher,
     int year, int pages, double price, string bindingType)
    : id(id), title(title), author(author), publisher(publisher),
     year(year), pages(pages), price(price), bindingType(bindingType) {}

int Book::getId() const { 
    return id; 
}
string Book::getTitle() const {
     return title; 
}
string Book::getAuthor() const {
     return author; 
}
string Book::getPublisher() const { 
    return publisher; 
}
int Book::getYear() const {
     return year; 
    }
int Book::getPages() const {
     return pages; 
    }
double Book::getPrice() const {
     return price; 
    }
string Book::getBindingType() const {
     return bindingType; 
    }

void Book::setId(int id) {
     this->id = id; 
    }
void Book::setTitle(string title) {
     this->title = title; 
    }
void Book::setAuthor(string author) { 
    this->author = author; 
}
void Book::setPublisher(string publisher) { 
    this->publisher = publisher; 
}
void Book::setYear(int year) {
     this->year = year; 
    }
void Book::setPages(int pages) { 
    this->pages = pages; 
}
void Book::setPrice(double price) { 
    this->price = price; 
}
void Book::setBindingType(string bindingType) { 
    this->bindingType = bindingType; 
}

std::string Book::toString() const {
    stringstream ss;
    ss << "ID: " << id << " | Name: '" << title 
       << "' | Author: " << author << " | Publisher: " << publisher 
       << " | Year: " << year << " | Pages: " << pages 
       << " | Price: " << price << " | bindingType: " << bindingType;
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Book& book) {
    os << book.toString();
    return os;
}