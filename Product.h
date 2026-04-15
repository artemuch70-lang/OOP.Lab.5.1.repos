#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <exception>

#pragma warning(disable: 4290) // Відключаємо попередження про застарілі специфікації винятків

using namespace std;

// 1. Власний виняток (будемо передавати за вказівником)
class CalorieException {
    string message;
public:
    CalorieException(string msg) : message(msg) {}
    string what() const { return message; }
};

// 2. Виняток-нащадок від стандартного (будемо передавати за посиланням)
class MassException : public std::out_of_range {
public:
    MassException(const string& msg) : std::out_of_range(msg) {}
};

class Product {
private:
    int first;
    double second;

public:
    Product() throw();
    Product(int f, double s) throw(CalorieException*, MassException);
    Product(const Product& other) throw();
    ~Product() throw();

    void setFirst(int f) throw(CalorieException*);
    void setSecond(double s) throw(MassException);
    int getFirst() const throw();
    double getSecond() const throw();

    void Init(int f, double s) throw(CalorieException*, MassException);
    void Read() throw(std::invalid_argument, CalorieException*, MassException);
    void Display() const throw();

    double power() const throw();

    operator string() const;
    Product& operator=(const Product& other);

    Product& operator++() throw(CalorieException*);
    Product& operator--() throw(CalorieException*);
    Product operator++(int) throw(MassException);
    Product operator--(int) throw(MassException);

    friend ostream& operator<<(ostream& out, const Product& p);
    friend istream& operator>>(istream& in, Product& p) throw(std::invalid_argument, CalorieException*, MassException);
};

Product makeProduct(int f, double s) throw(std::invalid_argument, CalorieException*, MassException);

void triggerBadException() throw(std::bad_exception);

