#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// -------------------- BASE CLASS --------------------
class Person {
protected:
    string name;
    int age;

public:
    Person(string n = "", int a = 0) : name(n), age(a) {}

    virtual void display() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }

    virtual ~Person() {
        // Destructor
    }
};

// -------------------- PATIENT --------------------
class Patient : public Person {
protected:
    int id;

public:
    Patient(string n = "", int a = 0, int i = 0)
        : Person(n, a), id(i) {}

    virtual int getPriority() const {
        return 0;
    }

    virtual void display() override {
        Person::display();
        cout << "Patient ID: " << id << endl;
    }

    int getId() {
        return id;
    }
};

// -------------------- EMERGENCY PATIENT --------------------
class EmergencyPatient : public Patient {
private:
    int severity;

public:
    EmergencyPatient(string n = "", int a = 0, int i = 0, int s = 0)
        : Patient(n, a, i), severity(s) {}

    int getPriority() const override {
        return severity;
    }

    void display() override {
        Patient::display();
        cout << "Severity: " << severity << endl;
    }
};

// -------------------- DOCTOR --------------------
class Doctor : public Person {
private:
    string specialization;

public:
    Doctor(string n = "", int a = 0, string s = "")
        : Person(n, a), specialization(s) {}

    void display() override {
        Person::display();
        cout << "Specialization: " << specialization << endl;
    }
};

// -------------------- TEMPLATE CLASS --------------------
template <typename T>
class Registry {
private:
    vector<T> list;

public:
    void add(T obj) {
        list.push_back(obj);
    }

    void displayAll() {
        if (list.empty()) {
            cout << "No records found.\n";
            return;
        }

        for (auto &item : list) {
            item.display();
            cout << "-----------------------------\n";
        }
    }
};

// -------------------- PRIORITY COMPARATOR --------------------
struct Compare {
    bool operator()(Patient* a, Patient* b) {
        return a->getPriority() < b->getPriority();
    }
};

// -------------------- FUNCTION OVERLOADING --------------------
void assignDoctor(Patient* p) {
    cout << "Assigning General Doctor...\n";
}

void assignDoctor(EmergencyPatient* p) {
    cout << "Assigning Emergency Specialist!\n";
}

// -------------------- MAIN --------------------
int main() {

    priority_queue<Patient*, vector<Patient*>, Compare> pq;
    Registry<Doctor> doctors;

    int choice;

    do {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
        cout << "1. Register Normal Patient\n";
        cout << "2. Register Emergency Patient\n";
        cout << "3. Add Doctor\n";
        cout << "4. Show Doctors\n";
        cout << "5. Treat Next Patient\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        try {

            if (cin.fail()) {
                throw invalid_argument("Invalid input!");
            }

            switch (choice) {

            case 1: {
                string name;
                int age, id;

                cout << "Enter Name: ";
                cin >> name;

                cout << "Enter Age: ";
                cin >> age;

                cout << "Enter ID: ";
                cin >> id;

                if (age <= 0)
                    throw invalid_argument("Invalid age!");

                pq.push(new Patient(name, age, id));

                cout << "Patient registered!\n";
                break;
            }

            case 2: {
                string name;
                int age, id, severity;

                cout << "Enter Name: ";
                cin >> name;

                cout << "Enter Age: ";
                cin >> age;

                cout << "Enter ID: ";
                cin >> id;

                cout << "Enter Severity (1-10): ";
                cin >> severity;

                if (severity < 1 || severity > 10)
                    throw invalid_argument("Severity must be between 1-10!");

                pq.push(new EmergencyPatient(name, age, id, severity));

                cout << "Emergency patient registered!\n";
                break;
            }

            case 3: {
                string name, spec;
                int age;

                cout << "Enter Doctor Name: ";
                cin >> name;

                cout << "Enter Age: ";
                cin >> age;

                cout << "Enter Specialization: ";
                cin >> spec;

                doctors.add(Doctor(name, age, spec));

                cout << "Doctor added!\n";
                break;
            }

            case 4:
                doctors.displayAll();
                break;

            case 5: {

                if (pq.empty()) {
                    throw runtime_error("No patients available!");
                }

                Patient* p = pq.top();
                pq.pop();

                cout << "\n--- Treating Patient ---\n";

                p->display();

                // Polymorphism + Overloading
                EmergencyPatient* ep =
                    dynamic_cast<EmergencyPatient*>(p);

                if (ep)
                    assignDoctor(ep);
                else
                    assignDoctor(p);

                delete p;
                break;
            }

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
            }

        } catch (exception &e) {

            cout << "Error: " << e.what() << endl;

            cin.clear();
            cin.ignore(1000, '\n');
        }

    } while (choice != 6);

    return 0;
}