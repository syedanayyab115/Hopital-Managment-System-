#include <iostream>
#include <string>
#include <iomanip>
#include <queue>
#include <stack>
#include <list>
using namespace std;

class Patient;
class Doctor;
class Appointment;
class EmergencyPatient;

class Doctor {
public:
    string name, specialization;
    bool available;
    int id;
    Doctor(string n, string spec, int i) : name(n), specialization(spec), id(i), available(true) {}
};

class Patient {
public:
    string name, contact, department;
    int id;
    Patient(string n, string c, string d, int i) : name(n), contact(c), department(d), id(i) {}
};

class Appointment {
public:
    Patient* patient;
    Doctor* doctor;
    string paymentMethod;
    bool isCancelled;
    Appointment(Patient* p, Doctor* d, string payment) 
        : patient(p), doctor(d), paymentMethod(payment), isCancelled(false) {}
};

class EmergencyPatient {
public:
    string name, condition;
    int priority;
    EmergencyPatient(string n, string cond, int p) : name(n), condition(cond), priority(p) {}
    bool operator<(const EmergencyPatient& other) const {
        return priority > other.priority;
    }
};

class LabTest {
public:
    string testName;
    double price;
    LabTest(string name, double p) : testName(name), price(p) {}
};

class Medicine {
public:
    string name;
    double price;
    Medicine(string n, double p) : name(n), price(p) {}
};

class CafeteriaItem {
public:
    string name;
    double price;
    CafeteriaItem(string n, double p) : name(n), price(p) {}
};

class HospitalManagementSystem {
private:
    list<Appointment*> appointmentList;
    queue<string> waitingQueue;
    stack<string> rescheduleStack;             
    priority_queue<EmergencyPatient> emergencyQueue; 
    
    Doctor* doctors[10];
    LabTest* labTests[10];
    Medicine* medicines[10];
    CafeteriaItem* cafeteriaItems[10];
    
    int patientCounter = 1000;
    
public:
    HospitalManagementSystem() {
        initData();
    }
    
    ~HospitalManagementSystem() {
        for(auto appt : appointmentList) {
            delete appt->patient;
            delete appt;
        }
        for(int i = 0; i < 10; i++) {
            delete doctors[i];
            delete labTests[i];
            delete medicines[i];
            delete cafeteriaItems[i];
        }
    }
    
    void initData() {
        doctors[0] = new Doctor("Dr. Jannat", "Cardiology", 1);
        doctors[1] = new Doctor("Dr. Sarah ", "Neurology", 2);
        doctors[2] = new Doctor("Dr. Nayyab", "Orthopedics", 3);
        doctors[3] = new Doctor("Dr. Hamayal", "ENT", 4);
        doctors[4] = new Doctor("Dr. Maida", "Gynecology", 5);
        doctors[5] = new Doctor("Dr. Khadija", "Pediatrics", 6);
        doctors[6] = new Doctor("Dr. Hamna", "Dermatology", 7);
        doctors[7] = new Doctor("Dr. Amna", "Oncology", 8);
        doctors[8] = new Doctor("Dr. Ali", "Emergency", 9);
        doctors[9] = new Doctor("Dr. Usman", "General Medicine", 10);

        labTests[0] = new LabTest("Blood Test", 500);
        labTests[1] = new LabTest("Sugar Test", 300);
        labTests[2] = new LabTest("MRI", 5000);
        labTests[3] = new LabTest("X-Ray", 800);
        labTests[4] = new LabTest("ECG", 600);
        labTests[5] = new LabTest("CT Scan", 4000);
        labTests[6] = new LabTest("Urine Test", 250);
        labTests[7] = new LabTest("Covid Test", 1200);
        labTests[8] = new LabTest("Liver Test", 700);
        labTests[9] = new LabTest("Kidney Test", 750);

        medicines[0] = new Medicine("Paracetamol", 20);
        medicines[1] = new Medicine("Aspirin", 15);
        medicines[2] = new Medicine("Amoxicillin", 50);
        medicines[3] = new Medicine("Insulin", 200);
        medicines[4] = new Medicine("Metformin", 45);
        medicines[5] = new Medicine("Atorvastatin", 80);
        medicines[6] = new Medicine("Losartan", 60);
        medicines[7] = new Medicine("Sertraline", 70);
        medicines[8] = new Medicine("Omeprazole", 35);
        medicines[9] = new Medicine("Salbutamol", 40);

        cafeteriaItems[0] = new CafeteriaItem("Biriyani", 50);
        cafeteriaItems[1] = new CafeteriaItem("Sandwich", 70);
        cafeteriaItems[2] = new CafeteriaItem("Coke", 40);
        cafeteriaItems[3] = new CafeteriaItem("Tea", 20);
        cafeteriaItems[4] = new CafeteriaItem("Coffee", 30);
        cafeteriaItems[5] = new CafeteriaItem("Daal", 80);
        cafeteriaItems[6] = new CafeteriaItem("Pizza", 150);
        cafeteriaItems[7] = new CafeteriaItem("Burger", 120);
        cafeteriaItems[8] = new CafeteriaItem("Juice", 60);
        cafeteriaItems[9] = new CafeteriaItem("Salad", 90);
    }
    
    void mainMenu() {
        cout << "\n" << string(50, '=') << "\n";
        cout << "       HOSPITAL MANAGEMENT SYSTEM\n";
        cout << string(50, '=') << "\n";
        cout << "1.  Book Appointment\n";
        cout << "2.  Emergency Services\n";
        cout << "3.  Cafeteria\n";
        cout << "4.  Pharmacy\n";
        cout << "5.  Laboratory\n";
        cout << "6.  Ambulance\n";
        cout << "7.  View Appointments\n";
        cout << "8.  Cancel Appointment\n";
        cout << "9.  Reschedule\n";
        cout << "0.  EXIT\n";
        cout << string(50, '=') << "\nChoice: ";
    }
    
    void showDoctors() {
        cout << "\nDoctors List:\n";
        cout << left << setw(4) << "ID" << setw(20) << "Name" << setw(18) << "Specialty" << "Status\n";
        cout << string(45, '-') << "\n";
        for(int i = 0; i < 10; i++) {
            cout << left << setw(4) << doctors[i]->id 
                 << setw(20) << doctors[i]->name 
                 << setw(18) << doctors[i]->specialization 
                 << (doctors[i]->available ? "Available" : "Busy") << "\n";
        }
    }
    
    Doctor* getDoctor() {
        int id;
        cout << "Enter Doctor ID: ";
        cin >> id;
        for(int i = 0; i < 10; i++) {
            if(doctors[i]->id == id) return doctors[i];
        }
        cout << "Doctor not found!\n";
        return nullptr;
    }
    
    Patient* newPatient() {
        string name, contact, dept;
        cout << "Patient Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Contact Number: ";
        cin >> contact;
        cout << "Department: ";
        cin.ignore();
        getline(cin, dept);
        return new Patient(name, contact, dept, patientCounter++);
    }
    
    void bookAppointment() {
        cout << "\n=== BOOK APPOINTMENT ===\n";
        showDoctors();
        
        Doctor* doc = getDoctor();
        if(!doc) return;
        
        if(!doc->available) {
            cout << "Doctor is busy!\n";
            cout << "1. Choose another doctor\n";
            cout << "2. Join waiting queue\n";
            cout << "Choice: ";
            int ch; cin >> ch;
            if(ch == 2) {
                Patient* p = newPatient();
                waitingQueue.push("Patient " + p->name + " waiting for Dr. " + doc->name);
                cout << "Added to waiting queue!\n";
            }
            return;
        }
        
        Patient* patient = newPatient();
        cout << "\nPayment Method:\n";
        cout << "1. Online\n";
        cout << "2. Cash\n";
        cout << "Choice: ";
        int payChoice; cin >> payChoice;
        string payment = (payChoice == 1) ? "Online" : "Cash";
        
        Appointment* appt = new Appointment(patient, doc, payment);
        appointmentList.push_back(appt);
        doc->available = false;
        
        cout << "\nPPOINTMENT BOOKED SUCCESSFULLY!\n";
        cout << "Patient ID: " << patient->id << "\n";
        cout << "Doctor: " << doc->name << "\n";
        cout << "Payment: " << payment << "\n";
        cout << "Thank You!\n";
    }
    
    void emergencyServices() {
        cout << "\n=== EMERGENCY SYSTEM (Priority Queue) ===\n";
        string name;
        cout << "Patient Name: ";
        cin.ignore();
        getline(cin, name);
        
        cout << "Priority Level:\n";
        cout << "1. Heart Attack\n";
        cout << "2. Accident\n";
        cout << "3. Serious Injury\n";
        cout << "4. Normal\n";
        cout << "Choice: ";
        int priority; cin >> priority;
        
        emergencyQueue.push(EmergencyPatient(name, "Emergency", priority));
        cout << "patient '" << name << "' added (Priority " << priority << ")\n";

        if(!emergencyQueue.empty()) {
            auto nextPatient = emergencyQueue.top();
            cout << "NEXT TO SERVE: " << nextPatient.name << " (Priority " << nextPatient.priority << ")\n";
        }
    }
    
    void cafeteria() {
        cout << "\n=== CAFETERIA MENU ===\n";
        cout << left << setw(20) << "Item" << "Price" << endl;
        cout << string(25, '-') << endl;
        for(int i = 0; i < 10; i++) {
            cout << left << setw(20) << cafeteriaItems[i]->name 
                 << "Rs." << cafeteriaItems[i]->price << endl;
        }
        
        string item;
        cout << "\nEnter item to order: ";
        cin.ignore();
        getline(cin, item);
        
        cout << "Payment (Cash/Online): ";
        string payment;
        cin >> payment;
        
        cout << "\nOrder confirmed for '" << item << "'\n";
        cout << "Payment: " << payment << "\n";
    }
    
    void pharmacy() {
        cout << "\n=== PHARMACY ===\n";
        cout << left << setw(20) << "Medicine" << "Price" << endl;
        cout << string(25, '-') << endl;
        for(int i = 0; i < 10; i++) {
            cout << left << setw(20) << medicines[i]->name 
                 << "Rs." << medicines[i]->price << endl;
        }
        
        string medicine;
        cout << "\nEnter medicine name: ";
        cin.ignore();
        getline(cin, medicine);
        
        cout << "Payment (Cash/Online): ";
        string payment;
        cin >> payment;
        
        cout << "\nMedicine '" << medicine << "' dispensed\n";
        cout << "Payment: " << payment << "\n";
    }
    
    void laboratory() {
        cout << "\n=== LABORATORY TESTS ===\n";
        for(int i = 0; i < 10; i++) {
            cout << (i+1) << ". " << labTests[i]->testName 
                 << " - Rs." << labTests[i]->price << endl;
        }
        
        int testNum;
        cout << "\nSelect test (1-10): ";
        cin >> testNum;
        
        cout << "Urgent test? (y/n): ";
        char urgent;
        cin >> urgent;
        
        if(urgent == 'y' || urgent == 'Y') {
            emergencyQueue.push(EmergencyPatient("Lab Patient", "Urgent Test", 1));
            cout << "uRGENT test scheduled (Priority 1)\n";
        } else {
            cout << "? Test '" << labTests[testNum-1]->testName << "' scheduled normally\n";
        }
    }
    
    void ambulance() {
        cout << "\n=== AMBULANCE SERVICE ===\n";
        string location;
        cout << "Patient Location: ";
        cin.ignore();
        getline(cin, location);
        
        cout << " Ambulance dispatched to '" << location << "'\n";
        cout << "? Patient admitted to Emergency\n";
        emergencyQueue.push(EmergencyPatient("Ambulance Patient", "Critical", 1));
    }
    
    void viewAppointments() {
        cout << "\n=== ALL APPOINTMENTS (Linked List) ===\n";
        if(appointmentList.empty()) {
            cout << "No appointments booked yet!\n";
            return;
        }
        
        int count = 1;
        for(auto appt : appointmentList) {
            if(!appt->isCancelled) {
                cout << count++ << ". Patient: " << appt->patient->name 
                     << " | Doctor: " << appt->doctor->name 
                     << " | Payment: " << appt->paymentMethod << endl;
            }
        }
    }
    
    void showWaitingQueue() {
        cout << "\n=== WAITING QUEUE ===\n";
        if(waitingQueue.empty()) {
            cout << "No patients waiting!\n";
            return;
        }
        
        queue<string> tempQueue = waitingQueue;
        int position = 1;
        while(!tempQueue.empty()) {
            cout << position++ << ". " << tempQueue.front() << endl;
            tempQueue.pop();
        }
    }
    
    void cancelAppointment() {
        cout << "\n=== CANCEL APPOINTMENT ===\n";
        int patientId;
        cout << "Enter Patient ID: ";
        cin >> patientId;
        
        for(auto appt : appointmentList) {
            if(appt->patient->id == patientId && !appt->isCancelled) {
                appt->isCancelled = true;
                cout << "Appointment cancelled successfully!\n";
                return;
            }
        }
        cout << "appointment not found!\n";
    }
    
    void rescheduleAppointment() {
        cout << "\n=== RESCHEDULE APPOINTMENT ===\n";
        int patientId;
        cout << "Enter Patient ID: ";
        cin >> patientId;
        
        string history = "Rescheduled Patient ID: " + to_string(patientId);
        rescheduleStack.push(history);
        cout << "Appointment rescheduled! History saved in Stack.\n";
    }

    void run() {
        cout << "\n HOSPITAL MANAGEMENT SYSTEM\n";
        cout << "=============================\n";
        
        mainMenu();
        int choice;
        cin >> choice;
        
        switch(choice) {
            case 1: bookAppointment(); break;
            case 2: emergencyServices(); break;
            case 3: cafeteria(); break;
            case 4: pharmacy(); break;
            case 5: laboratory(); break;
            case 6: ambulance(); break;
            case 7: 
                viewAppointments();
                showWaitingQueue();
                break;
            case 8: cancelAppointment(); break;
            case 9: rescheduleAppointment(); break;
            case 0: 
                cout << "\n Thank you for using Hospital Management System!\n";
                return;
            default: 
                cout << "\ninvalid choice!\n";
        }
        
    }
};

int main() {
    HospitalManagementSystem hospital;
    hospital.run();
    return 0;
}
