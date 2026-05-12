#pragma once
#include <string>
#include <iostream>
#include <vector>

using namespace std;

// Клас для логування
class Logger {
public:
    void log(string message);
};

// Клас для шифрування
class CryptoStorage {
public:
    void saveToFile(string data);
};

// Базовий клас
class Component {
protected:
    string m_name;
    double m_value;
public:
    Component(string n, double v);
    virtual ~Component() {} 
    virtual double getReal();
    virtual double getImag(double freq);
    virtual string toString();
    friend ostream& operator<<(ostream& os, Component& comp);
};

// Резистор
class Resistor : public Component {
public:
    Resistor(string n, double v);
    double getReal();
    string toString();
};

// Конденсатор
class Capacitor : public Component {
public:
    Capacitor(string n, double v);
    double getImag(double freq);
    string toString();
};

// Котушка
class Inductor : public Component {
public:
    Inductor(string n, double v);
    double getImag(double freq);
    string toString();
};