#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class Person {
protected:
    string name;
    int age;
    char gender;
public:
    void inputPerson() {
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Gender (M/F): ";
        cin >> gender;
    }

    void displayPerson() const {
        cout << "Name: " << name << "\nAge: " << age << "\nGender: " << gender << endl;
    }
};

class Patient : public Person {
    int patientID;
    string disease;
    int roomNo;
public:
    void inputPatient() {
        cout << "Enter Patient ID: ";
        cin >> patientID;
        inputPerson();
        cout << "Enter Disease: ";
        cin.ignore();
        getline(cin, disease);
        cout << "Enter Room Number: ";
        cin >> roomNo;
    }

    void displayPatient() const {
        cout << "\nPatient ID: " << patientID << endl;
        displayPerson();
        cout << "Disease: " << disease << "\nRoom No: " << roomNo << endl;
    }

    int getID() const { return patientID; }

    void saveToFile() const {
        ofstream file("patients.txt", ios::app);
        file << patientID << "," << name << "," << age << "," << gender << "," 
             << disease << "," << roomNo << endl;
        file.close();
    }

    static void displayAllPatients() {
        ifstream file("patients.txt");
        string line;
        if (!file) {
            cout << "No records found!\n";
            return;
        }
        cout << "\n--- All Patient Records ---\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }

    static void searchPatientByID(int id) {
        ifstream file("patients.txt");
        if (!file) {
            cout << "No records found!\n";
            return;
        }
        string line;
        bool found = false;
        while (getline(file, line)) {
            size_t pos = line.find(',');
            int storedID = stoi(line.substr(0, pos));
            if (storedID == id) {
                cout << "\nRecord Found: " << line << endl;
                found = true;
                break;
            }
        }
        if (!found)
            cout << "Patient with ID " << id << " not found!\n";
        file.close();
    }
};

int main() {
    int choice;
    do {
        cout << "\n--- Hospital Patient Record System ---\n";
        cout << "1. Add New Patient\n2. Display All Patients\n3. Search Patient by ID\n4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        Patient p;
        switch (choice) {
        case 1:
            p.inputPatient();
            p.saveToFile();
            cout << "Patient record saved successfully!\n";
            break;
        case 2:
            Patient::displayAllPatients();
            break;
        case 3:
            int id;
            cout << "Enter Patient ID to search: ";
            cin >> id;
            Patient::searchPatientByID(id);
            break;
        case 4:
            cout << "Exiting the system...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}