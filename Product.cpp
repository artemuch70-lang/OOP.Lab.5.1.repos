#include "Product.h"
#include <sstream>

Product::Product() throw() : first(100), second(1.0) {}

Product::Product(int f, double s) throw(CalorieException*, MassException) {
    Init(f, s);
}

Product::Product(const Product& other) throw() : first(other.first), second(other.second) {}

Product::~Product() throw() {}

void Product::setFirst(int f) throw(CalorieException*) {
    if (f <= 0) {
        throw new CalorieException("Помилка: Калорiйнiсть повинна бути додатним числом!");
    }
    first = f;
}

void Product::setSecond(double s) throw(MassException) {
    if (s <= 0) {
        throw MassException("Помилка: Маса повинна бути бiльшою за нуль!");
    }
    second = s;
}

int Product::getFirst() const throw() { return first; }
double Product::getSecond() const throw() { return second; }

void Product::Init(int f, double s) throw(CalorieException*, MassException) {
    setFirst(f);
    setSecond(s);
}

void Product::Read() throw(std::invalid_argument, CalorieException*, MassException) {
    int f; double s;
    cout << "Введiть калорiйнiсть (ккал на 100г): ";
    if (!(cin >> f)) {
        cin.clear(); cin.ignore(10000, '\n');
        throw std::invalid_argument("Помилка: Введено не число!");
    }
    cout << "Введiть масу (кг): ";
    if (!(cin >> s)) {
        cin.clear(); cin.ignore(10000, '\n');
        throw std::invalid_argument("Помилка: Введено не число!");
    }
    Init(f, s);
}

void Product::Display() const throw() {
    cout << "Продукт [Калорiйнiсть(100г): " << first << " ккал, Маса: " << second << " кг]" << endl;
}

double Product::power() const throw() {
    return first * (second * 10.0);
}

Product::operator string() const {
    stringstream ss;
    ss << "Product(" << first << " ккал, " << second << " кг)";
    return ss.str();
}

Product& Product::operator=(const Product& other) {
    if (this != &other) {
        first = other.first;
        second = other.second;
    }
    return *this;
}

Product& Product::operator++() throw(CalorieException*) {
    setFirst(first + 10);
    return *this;
}

Product& Product::operator--() throw(CalorieException*) {
    setFirst(first - 10);
    return *this;
}

Product Product::operator++(int) throw(MassException) {
    Product temp(*this);
    setSecond(second + 0.1);
    return temp;
}

Product Product::operator--(int) throw(MassException) {
    Product temp(*this);
    setSecond(second - 0.1);
    return temp;
}

ostream& operator<<(ostream& out, const Product& p) {
    return out << (string)p;
}

istream& operator>>(istream& in, Product& p) throw(std::invalid_argument, CalorieException*, MassException) {
    p.Read();
    return in;
}

Product makeProduct(int f, double s) throw(std::invalid_argument, CalorieException*, MassException) {
    if (f == 0 && s == 0) {
        throw std::invalid_argument("makeProduct: Аргументи не можуть бути нулями одночасно!");
    }
    return Product(f, s);
}

void triggerBadException() throw(std::bad_exception) {
    throw std::bad_exception();
}
