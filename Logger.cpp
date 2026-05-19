#include "Logger.h"
#include <iostream>
using namespace std;

Logger::Logger(const string& filename) {
    logFile.open(filename, ios::app);
    if (!logFile.is_open()) {
        cerr << "Помилка відкриття файлу логів!" << endl;
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const string& message) {
    if (logFile.is_open()) {
        logFile << "[LOG]: " << message << endl;
    }
}