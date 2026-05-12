#include <iostream>
#include <vector>
#include <string>
#include "circuit.h"

using namespace std;

int main() {
    Logger appLogger;
    CryptoStorage fileStorage;

    appLogger.log("System started!");

    Resistor r1("R1", 120.0);
    Capacitor c1("C1", 0.00022);
    Inductor l1("L1", 0.15);

    vector<Component*> circuit;

    circuit.push_back(&r1);
    circuit.push_back(&c1);
    circuit.push_back(&l1);

    appLogger.log("Added 3 components to circuit.");

    double frequencyHz = 50.0; 
    double sumReal = 0.0;
    double sumImag = 0.0;
    string reportData = "";

    cout << "Circuit components:" << endl;

    for (int i = 0; i < circuit.size(); i++) {
        Component* current = circuit[i];

        cout << *current << endl;

        string currentInfo = current->toString();
        reportData = reportData + currentInfo + "\n";

        double r = current->getReal();
        double x = current->getImag(frequencyHz);

        sumReal = sumReal + r;
        sumImag = sumImag + x;
    }

    cout << endl;
    cout << "Results for f = " << frequencyHz << " Hz:" << endl;
    cout << "Total Real (R): " << sumReal << " Ohm" << endl;
    cout << "Total Imaginary (X): " << sumImag << " Ohm" << endl;

    appLogger.log("Impedance calculated.");

    fileStorage.saveToFile(reportData);
    appLogger.log("Data encrypted and saved to saved_data.txt");

    appLogger.log("System stopped!");

    return 0;
}