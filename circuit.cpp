#include "circuit.h"
#include <fstream>

// Реалізація логування важливих моментів роботи програми у файл
void Logger::log(string message) {
    ofstream file;
    // Відкриваємо файл у режимі додавання
    file.open("log.txt", ios::app);
    
    if (file.is_open()) {
        file << message << endl;
        file.close();
    }
}

// Реалізація збереження даних у файл із шифруванням
void CryptoStorage::saveToFile(string data) {
    ofstream file;
    file.open("saved_data.txt");
    
    if (file.is_open()) {
        // Простий алгоритм шифрування шляхом зміщення символів
        for(int i = 0; i < data.length(); i++) {
            char currentSymbol = data[i];
            char encryptedSymbol = currentSymbol + 1;
            data[i] = encryptedSymbol;
        }
        
        file << data;
        file.close();
    }
}

// Специфікація базового класу Component
Component::Component(string n, double v) {
    m_name = n;
    m_value = v;
}

double Component::getReal() {
    // Базова реалізація для абстрактного компонента
    return 0.0;
}

double Component::getImag(double freq) {
    // Базова реалізація для абстрактного компонента
    return 0.0;
}

string Component::toString() {
    // Розгорнуте формування рядка з даними об'єкта
    string info = m_name;
    info = info + " (";
    info = info + to_string(m_value);
    info = info + ")";
    return info;
}

// Перевантаження оператора « для виводу даних
ostream& operator<<(ostream& os, Component& comp) {
    string output = comp.toString();
    os << output;
    return os;
}

// Клас Resistor для розрахунку імпедансу
Resistor::Resistor(string n, double v) : Component(n, v) {
    // Конструктор передає дані в базовий клас
}

double Resistor::getReal() {
    // Для резистора активний опір дорівнює його номіналу
    double r = m_value;
    return r;
}

string Resistor::toString() {
    string result = "Resistor " + m_name;
    result = result + ": " + to_string(m_value);
    result = result + " Ohm";
    return result;
}

// Клас Capacitor для розрахунку імпедансу
Capacitor::Capacitor(string n, double v) : Component(n, v) {
}

double Capacitor::getImag(double freq) {
    // Розрахунок реактивного опору конденсатора: Xc = -1 / (2*pi*f*C)
    double pi = 3.1415;
    double denominator = 2 * pi * freq * m_value;
    double xc = -1.0 / denominator;
    return xc;
}

string Capacitor::toString() {
    string result = "Capacitor " + m_name;
    result = result + ": " + to_string(m_value);
    result = result + " F";
    return result;
}

// Клас Inductor для розрахунку імпедансу
Inductor::Inductor(string n, double v) : Component(n, v) {
}

double Inductor::getImag(double freq) {
    // Розрахунок реактивного опору котушки: Xl = 2*pi*f*L
    double pi = 3.1415;
    double xl = 2 * pi * freq * m_value;
    return xl;
}

string Inductor::toString() {
    string result = "Inductor " + m_name;
    result = result + ": " + to_string(m_value);
    result = result + " H";
    return result;
}