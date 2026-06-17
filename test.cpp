// ============================================================
//   HOSPITAL PATIENT RECORD SYSTEM
//   Duplicate Finder using SORTING + LINEAR SCAN Paradigm
//   Algorithm Analysis Project
//   ** Guardian Field Added for Strong Duplicate Detection **
// ============================================================

#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <iomanip>
using namespace std;

// ============================================================
//  CONSTANTS / LIMITATIONS  (data is NOT open-ended)
// ============================================================
const int    MAX_PATIENTS  = 20;
const int    MAX_NAME_LEN  = 30;
const int    MIN_AGE       = 1;
const int    MAX_AGE       = 120;
const string VALID_BLOOD[] = {"A+","A-","B+","B-","AB+","AB-","O+","O-"};
const int    BLOOD_COUNT   = 8;
const string VALID_WARDS[] = {"Cardiology","Orthopedics","Neurology",
                               "General","Pediatrics"};
const int    WARD_COUNT    = 5;
const string VALID_RELATIONS[] = {"Father","Mother","Brother",
                                   "Sister","Spouse","Son","Daughter"};
const int    RELATION_COUNT = 7;

// ============================================================
//  DATA STRUCTURE  —  One Patient Record
// ============================================================
struct Patient {
    int    patientID;         // 4-digit: 1000-9999
    string name;              // max 30 chars
    int    age;               // 1-120
    string bloodGroup;        // one of 8 valid groups
    string ward;              // one of 5 valid wards
    string disease;           // max 30 chars
    // --- Guardian Info ---
    string guardianName;      // max 30 chars
    string guardianRelation;  // one of 7 valid relations
};

// ============================================================
//  GLOBAL STORAGE
// ============================================================
Patient records[MAX_PATIENTS];
int     totalPatients = 0;

// ============================================================
//  HELPERS: Validators
// ============================================================
bool isValidBlood(const string& bg) {
    for (int i = 0; i < BLOOD_COUNT; i++)
        if (VALID_BLOOD[i] == bg) return true;
    return false;
}

bool isValidWard(const string& w) {
    for (int i = 0; i < WARD_COUNT; i++)
        if (VALID_WARDS[i] == w) return true;
    return false;
}

bool isValidRelation(const string& r) {
    for (int i = 0; i < RELATION_COUNT; i++)
        if (VALID_RELATIONS[i] == r) return true;
    return false;
}

bool idExists(int id) {
    for (int i = 0; i < totalPatients; i++)
        if (records[i].patientID == id) return true;
    return false;
}

// ============================================================
//  CORE DUPLICATE CHECK — Name + Age + Blood + Guardian
//  Returns index of matching record, -1 if no match
// ============================================================
int findExistingPatient(const Patient& p) {
    for (int i = 0; i < totalPatients; i++) {
        bool nameSame     = (records[i].name          == p.name);
        bool ageSame      = (records[i].age           == p.age);
        bool bloodSame    = (records[i].bloodGroup    == p.bloodGroup);
        bool guardianSame = (records[i].guardianName  == p.guardianName);

        if (nameSame && ageSame && bloodSame && guardianSame)
            return i;
    }
    return -1;
}

// ============================================================
//  HELPER: Print a single record row
// ============================================================
void printRow(const Patient& p) {
    cout << "| " << setw(5)  << right << p.patientID
         << " | " << setw(18) << left  << p.name
         << " | " << setw(3)  << right << p.age
         << " | " << setw(5)  << left  << p.bloodGroup
         << " | " << setw(12) << left  << p.ward
         << " | " << setw(14) << left  << p.disease
         << " | " << setw(15) << left  << p.guardianName
         << " | " << setw(10) << left  << p.guardianRelation
         << " |" << endl;
}

void printHeader() {
    cout << string(105, '-') << endl;
    cout << "| " << setw(5)  << right << "ID"
         << " | " << setw(18) << left  << "Patient Name"
         << " | " << setw(3)  << right << "Age"
         << " | " << setw(5)  << left  << "Blood"
         << " | " << setw(12) << left  << "Ward"
         << " | " << setw(14) << left  << "Disease"
         << " | " << setw(15) << left  << "Guardian"
         << " | " << setw(10) << left  << "Relation"
         << " |" << endl;
    cout << string(105, '-') << endl;
}

// ============================================================
//  FEATURE 1: Add New Patient
// ============================================================
void addPatient() {
    cout << "\n===== ADD NEW PATIENT =====" << endl;

    if (totalPatients >= MAX_PATIENTS) {
        cout << "[LIMIT REACHED] System can hold max "
             << MAX_PATIENTS << " patients only." << endl;
        return;
    }

    Patient p;

    // --- Patient ID ---
    cout << "Enter Patient ID (4-digit, 1000-9999): ";
    cin >> p.patientID;
    if (p.patientID < 1000 || p.patientID > 9999) {
        cout << "[ERROR] Invalid ID. Must be 1000-9999." << endl;
        return;
    }
    if (idExists(p.patientID)) {
        cout << "=============================================" << endl;
        cout << "  !! DUPLICATE ID DETECTED !!"               << endl;
        cout << "  Patient ID [" << p.patientID << "] already exists." << endl;
        cout << "=============================================" << endl;
        return;
    }

    // --- Patient Name ---
    cout << "Enter Patient Name (max 30 chars): ";
    cin.ignore();
    getline(cin, p.name);
    if (p.name.empty() || p.name.length() > MAX_NAME_LEN) {
        cout << "[ERROR] Name must be 1-30 characters." << endl;
        return;
    }

    // --- Age ---
    cout << "Enter Age (1-120): ";
    cin >> p.age;
    if (p.age < MIN_AGE || p.age > MAX_AGE) {
        cout << "[ERROR] Age must be 1-120." << endl;
        return;
    }

    // --- Blood Group ---
    cout << "Enter Blood Group (A+/A-/B+/B-/AB+/AB-/O+/O-): ";
    cin >> p.bloodGroup;
    if (!isValidBlood(p.bloodGroup)) {
        cout << "[ERROR] Invalid blood group." << endl;
        return;
    }

    // --- Ward ---
    cout << "Wards: Cardiology | Orthopedics | Neurology | General | Pediatrics" << endl;
    cout << "Enter Ward: ";
    cin.ignore();
    getline(cin, p.ward);
    if (!isValidWard(p.ward)) {
        cout << "[ERROR] Invalid ward." << endl;
        return;
    }

    // --- Disease ---
    cout << "Enter Disease (max 30 chars): ";
    getline(cin, p.disease);
    if (p.disease.empty() || p.disease.length() > 30) {
        cout << "[ERROR] Disease must be 1-30 characters." << endl;
        return;
    }

    // -------------------------------------------------------
    //  GUARDIAN INFORMATION
    // -------------------------------------------------------
    cout << "\n--- Guardian Information ---" << endl;

    cout << "Enter Guardian Name (max 30 chars): ";
    getline(cin, p.guardianName);
    if (p.guardianName.empty() || p.guardianName.length() > MAX_NAME_LEN) {
        cout << "[ERROR] Guardian name must be 1-30 characters." << endl;
        return;
    }

    cout << "Relations: Father | Mother | Brother | Sister | Spouse | Son | Daughter" << endl;
    cout << "Enter Guardian Relation: ";
    getline(cin, p.guardianRelation);
    if (!isValidRelation(p.guardianRelation)) {
        cout << "[ERROR] Invalid relation." << endl;
        return;
    }

    // -------------------------------------------------------
    //  REAL-TIME DUPLICATE CHECK — Name + Age + Blood + Guardian
    // -------------------------------------------------------
    int dupIndex = findExistingPatient(p);
    if (dupIndex != -1) {
        cout << "\n=====================================================" << endl;
        cout << "  !! PATIENT ALREADY REGISTERED !!"                     << endl;
        cout << "=====================================================" << endl;
        cout << "  Existing Record Found:"                               << endl;
        cout << "  Existing ID   : " << records[dupIndex].patientID      << endl;
        cout << "  Patient Name  : " << records[dupIndex].name           << endl;
        cout << "  Age           : " << records[dupIndex].age            << endl;
        cout << "  Blood Group   : " << records[dupIndex].bloodGroup     << endl;
        cout << "  Guardian      : " << records[dupIndex].guardianName   << endl;
        cout << "  Relation      : " << records[dupIndex].guardianRelation << endl;
        cout << "-----------------------------------------------------"  << endl;
        cout << "  Matched On    : Name + Age + Blood + Guardian"        << endl;
        cout << "  Action        : Entry BLOCKED. Cannot register again."<< endl;
        cout << "=====================================================" << endl;
        return;
    }

    // Save record
    records[totalPatients++] = p;
    cout << "\n[SUCCESS] Patient ID " << p.patientID
         << " registered successfully!" << endl;
}

// ============================================================
//  FEATURE 2: Display All Records
// ============================================================
void displayAll() {
    cout << "\n===== ALL PATIENT RECORDS ("
         << totalPatients << "/" << MAX_PATIENTS << ") =====" << endl;
    if (totalPatients == 0) { cout << "No records found." << endl; return; }
    printHeader();
    for (int i = 0; i < totalPatients; i++) printRow(records[i]);
    cout << string(105, '-') << endl;
}

// ============================================================
//  FEATURE 3: Duplicate Finder — Sorting + Linear Scan
// ============================================================
void findDuplicates() {
    cout << "\n===== DUPLICATE FINDER — SORTING + LINEAR SCAN =====" << endl;
    if (totalPatients < 2) {
        cout << "Need at least 2 records." << endl;
        return;
    }

    bool found;

    // --- [1] Same Patient — Different ID (Name + Age + Blood + Guardian) ---
    found = false;
    vector<Patient> s1(records, records + totalPatients);
    sort(s1.begin(), s1.end(), [](const Patient& a, const Patient& b){
        if (a.name == b.name) return a.guardianName < b.guardianName;
        return a.name < b.name;
    });
    cout << "\n[1] SAME PATIENT registered with DIFFERENT ID:" << endl;
    cout << string(60, '-') << endl;
    for (int i = 0; i < (int)s1.size()-1; i++) {
        if (s1[i].name         == s1[i+1].name     &&
            s1[i].age          == s1[i+1].age       &&
            s1[i].bloodGroup   == s1[i+1].bloodGroup &&
            s1[i].guardianName == s1[i+1].guardianName) {
            cout << "  >> Patient  : " << s1[i].name
                 << " | Age: "        << s1[i].age
                 << " | Guardian: "   << s1[i].guardianName << endl;
            cout << "     ID " << s1[i].patientID
                 << " and ID " << s1[i+1].patientID
                 << " — SAME PATIENT registered TWICE!" << endl;
            found = true;
        }
    }
    if (!found) cout << "  No same-patient duplicates found." << endl;

    // --- [2] Same Guardian — Multiple Patients ---
    found = false;
    vector<Patient> s2(records, records + totalPatients);
    sort(s2.begin(), s2.end(), [](const Patient& a, const Patient& b){
        return a.guardianName < b.guardianName;
    });
    cout << "\n[2] SAME GUARDIAN — Multiple Patients:" << endl;
    cout << string(60, '-') << endl;
    for (int i = 0; i < (int)s2.size()-1; i++) {
        if (s2[i].guardianName == s2[i+1].guardianName) {
            cout << "  >> Guardian : " << s2[i].guardianName << endl;
            cout << "     Patient 1: " << s2[i].name
                 << " [ID: " << s2[i].patientID << "]" << endl;
            cout << "     Patient 2: " << s2[i+1].name
                 << " [ID: " << s2[i+1].patientID << "]" << endl;
            found = true;
        }
    }
    if (!found) cout << "  No shared guardians found." << endl;

    // --- [3] Duplicate Disease ---
    found = false;
    vector<Patient> s3(records, records + totalPatients);
    sort(s3.begin(), s3.end(), [](const Patient& a, const Patient& b){
        return a.disease < b.disease;
    });
    cout << "\n[3] DUPLICATE DISEASES:" << endl;
    cout << string(60, '-') << endl;
    for (int i = 0; i < (int)s3.size()-1; i++) {
        if (s3[i].disease == s3[i+1].disease) {
            cout << "  >> Disease : " << s3[i].disease << endl;
            cout << "     " << s3[i].name << " [ID:" << s3[i].patientID << "]"
                 << "  &  " << s3[i+1].name << " [ID:" << s3[i+1].patientID << "]" << endl;
            found = true;
        }
    }
    if (!found) cout << "  No duplicate diseases found." << endl;

    // --- [4] Same Blood Group in Same Ward ---
    found = false;
    vector<Patient> s4(records, records + totalPatients);
    sort(s4.begin(), s4.end(), [](const Patient& a, const Patient& b){
        if (a.ward == b.ward) return a.bloodGroup < b.bloodGroup;
        return a.ward < b.ward;
    });
    cout << "\n[4] SAME BLOOD GROUP IN SAME WARD:" << endl;
    cout << string(60, '-') << endl;
    for (int i = 0; i < (int)s4.size()-1; i++) {
        if (s4[i].ward == s4[i+1].ward && s4[i].bloodGroup == s4[i+1].bloodGroup) {
            cout << "  >> Ward: " << s4[i].ward
                 << " | Blood: " << s4[i].bloodGroup << endl;
            cout << "     " << s4[i].name << " [ID:" << s4[i].patientID << "]"
                 << "  &  " << s4[i+1].name << " [ID:" << s4[i+1].patientID << "]" << endl;
            found = true;
        }
    }
    if (!found) cout << "  No same blood group in same ward." << endl;

    cout << "\n[ALGORITHM] Sorting  = O(n log n)" << endl;
    cout << "[ALGORITHM] Scanning = O(n)"         << endl;
    cout << "[TOTAL]     Time: O(n log n)  |  Space: O(n)" << endl;
}

// ============================================================
//  PRELOADED SAMPLE DATA
// ============================================================
void loadSampleData() {
    //               ID      Name             Age   Blood    Ward            Disease          Guardian        Relation
    records[0] = {1001, "Ahmed Khan",      35, "A+",  "Cardiology",  "Hypertension", "Tariq Khan",   "Father" };
    records[1] = {1002, "Sara Malik",      28, "B+",  "General",     "Fever",        "Imran Malik",  "Brother"};
    records[2] = {1003, "Ahmed Khan",      35, "A+",  "Neurology",   "Migraine",     "Tariq Khan",   "Father" }; // same patient diff ID
    records[3] = {1004, "Usman Ali",       55, "A+",  "Cardiology",  "Hypertension", "Kamran Ali",   "Son"    };
    records[4] = {1005, "Fatima Noor",     19, "AB+", "Pediatrics",  "Asthma",       "Noor Ahmed",   "Father" };
    records[5] = {1006, "Bilal Raza",      60, "B-",  "Orthopedics", "Fracture",     "Sana Raza",    "Spouse" };
    records[6] = {1007, "Hina Tariq",      33, "B+",  "General",     "Fever",        "Imran Malik",  "Brother"}; // same guardian
    records[7] = {1008, "Zara Sheikh",     47, "O+",  "Neurology",   "Epilepsy",     "Ali Sheikh",   "Spouse" };
    totalPatients = 8;
    cout << "[INFO] 8 sample records loaded." << endl;
}

// ============================================================
//  MAIN MENU
// ============================================================
int main() {
    cout << "=================================================" << endl;
    cout << "     HOSPITAL PATIENT RECORD SYSTEM"              << endl;
    cout << "     Duplicate Finder — Sort + Linear Scan"       << endl;
    cout << "     Max Capacity : " << MAX_PATIENTS << " Patients" << endl;
    cout << "=================================================" << endl;

    loadSampleData();

    int choice;
    do {
        cout << "\n-------- MENU --------"     << endl;
        cout << "1. Add New Patient"           << endl;
        cout << "2. Display All Records"       << endl;
        cout << "3. Find All Duplicates"       << endl;
        cout << "4. Exit"                      << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addPatient();     break;
            case 2: displayAll();     break;
            case 3: findDuplicates(); break;
            case 4: cout << "Exiting. Goodbye!" << endl; break;
            default: cout << "[ERROR] Enter 1-4 only." << endl;
        }
    } while (choice != 4);

    return 0;
}