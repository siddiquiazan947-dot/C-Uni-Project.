#include <iostream>
#include <string>
#include <limits>    
#include <cstdlib>   
#include <windows.h> 

using namespace std;

struct Patient 
{
    int id;
    string name;
    int age;
    string gender;
    string contact;
    string doctorName;
    string appointmentTime;
    string purpose;
    int total_bill;
};

const int MAX_PATIENTS = 100;
Patient records[MAX_PATIENTS]; 
int totalPatients = 0;          

string timeSlots[5] = 
{
    "10:30 am to 11:00 am", 
    "11:30 am to 12:00 pm", 
    "12:30 pm to 1:00 pm", 
    "4:00 pm to 4:30 pm", 
    "5:00 pm to 5:30 pm"
};
bool booked[5] = {false, false, false, false, false};

void showMainMenu();
void AppointmentProcess();
void InternshipProcess();
void displayRecords();

int main()
{   
    system("color 28");
    int choice;
    do {
        showMainMenu();
        cin >> choice;
        system("cls");

        switch (choice) {
            case 1:
                AppointmentProcess();
                break;
            case 2:
                InternshipProcess();
                break;
            case 3:
                cout << "\n--- Visiting Purpose ---\n" << endl;
                cout << "Visiting Hours: 04:00 PM to 07:00 PM Daily.\nPlease respect patient privacy.\nThankyou" << endl;
                cout << "\nPress Enter to return to main menu...";
                cin.ignore(); 
                cin.get(); 
                system("cls");
                break;
            case 4:
                displayRecords();
                break;
            case 5:
                cout << "Exiting... \n\tThank you!" << endl;
                break;
            default:
                cout << "Invalid Choice! Try again." << endl;
                Sleep(1500);
                system("cls");
        }
    } while (choice != 5);

    return 0;
}

void showMainMenu() {
    cout << "\t\t\t-------------------------------" << endl;
    cout << "\t\t\t===============================" << endl;
    cout << "\t\t\tWELLCOME TO THE CITY HOSPITAL.." << endl;
    cout << "\t\t\t-------------------------------" << endl;
    cout << "\t\t\t===============================" << endl;
    cout << "\nWhat Service Do you Need?\n" << endl;
    cout << "1. Need an Appointment" << endl;
    cout << "2. Learning & Internship Purpose" << endl;
    cout << "3. Visiting Purpose" << endl;
    cout << "4. Hospital Record Database" << endl;
    cout << "5. Exit System" << endl;
    cout << "\nEnter choice: ";
}

void AppointmentProcess() 
{
    string selection;
    cout << "Process Detail:\n" << endl;
    cout << "\t1. Registration.\n\t2. Select Doctor.\n\t3. Appointment Booking.\n\t4. Receipt Generation.\n" << endl;
    cout << "Do You Want To Start Process (Yes/No): ";
    cin >> selection;
    system("cls");

    if (selection != "Yes" && selection != "yes") 
    {
        return;
    }

    // Naye patient ka reference index variable mein lena
    Patient newPatient;
    newPatient.id = 101 + totalPatients;
    newPatient.purpose = "Appointment";

    // --- STEP 1: Registration ---
    cout << "----- Patient Registration -----" << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nEnter Patient Name: ";
    getline(cin, newPatient.name);
    
    cout << "Enter Age: ";
    cin >> newPatient.age;
    if (newPatient.age > 100 || newPatient.age < 0) 
    {
        cout << "\nInvalid Age! Cancelling process." << endl;
        Sleep(2000); 
        system("cls"); 
        return;
    }
    
    cout << "Enter Gender (Male/Female): ";
    cin >> newPatient.gender;
    if (newPatient.gender != "Male" && newPatient.gender != "male" && newPatient.gender != "Female" && newPatient.gender != "female") 
    {
        cout << "\nInvalid Gender! Cancelling process." << endl;
        Sleep(2000); 
        system("cls"); 
        return;
    }
    
    cout << "Enter Contact Number: ";
    cin >> newPatient.contact;
    cout << "\n--- Patient registered successfully! ---" << endl;
    Sleep(1500); 
    system("cls");

    // --- STEP 2: Doctor Selection ---
    cout << "----- Doctor Selection -----" << endl;
    int doctorChoice, doctorFee = 0;
    cout << "\n1. Cardiologist     (Rs. 2500)" << endl;
    cout << "2. Neurologist      (Rs. 2000)" << endl;
    cout << "3. General Physician (Rs. 1500)" << endl;
    cout << "4. Orthopedic       (Rs. 1800)" << endl;
    cout << "\nSelect Doctor (1-4): ";
    cin >> doctorChoice;

    if (doctorChoice == 1) 
    { 
        newPatient.doctorName = "Cardiologist"; 
        doctorFee = 2500; 
    }
    else if (doctorChoice == 2) 
    { 
        newPatient.doctorName = "Neurologist"; 
        doctorFee = 2000; 
    }
    else if (doctorChoice == 3) 
    { 
        newPatient.doctorName = "General Physician"; 
        doctorFee = 1500; 
    }
    else if (doctorChoice == 4) 
    { 
        newPatient.doctorName = "Orthopedic"; 
        doctorFee = 1800; 
    }
    else 
    {
        cout << "Invalid Doctor Selection! Cancelling process." << endl;
        Sleep(2000); 
        system("cls"); 
        return;
    }
    cout << "\n--- Doctor Selected: " << newPatient.doctorName << " ---" << endl;
    Sleep(1500); 
    system("cls");

    // --- STEP 3: Appointment Booking ---
    cout << "----- Appointment Booking -----" << endl;
    int slot;
    cout << "Available Slots:\n" << endl;
    for (int i = 0; i < 5; i++)
    {
        cout << i + 1 << ". " << timeSlots[i];

        if (booked[i])
            cout << " (Booked)";

        cout << endl;
    }
    cout << " " <<endl;
    cout << "Select time slot (1-5): ";
    cin >> slot;

    if (slot < 1 || slot > 5)
    {
        cout << "Invalid time slot!\n";
        cout << "\nPress Enter to return to Main Menu...";
        cin.ignore(); 
        cin.get(); 
        system("cls");
        return;
    }

    if (booked[slot - 1])
    {
        cout << "This slot is already booked!\n";
        cin.ignore(); 
        cin.get(); 
        system("cls");
        return;
    }

    newPatient.appointmentTime = timeSlots[slot - 1];

    booked[slot - 1] = true;
    records[totalPatients] = newPatient;
    totalPatients++;
    Sleep(1500); 
    system("cls");

    // --- STEP 4: Bill Generation ---
    int regFee = 500;
    newPatient.total_bill = regFee + doctorFee;

    cout << "\t\t--- PATIENT RECEIPT ---" << endl;
    cout << "\t\tPatient ID   : " << newPatient.id << endl;
    cout << "\t\tName         : " << newPatient.name << endl;
    cout << "\t\tAge          : " << newPatient.age << endl;
    cout << "\t\tGender       :" << newPatient.gender << endl;
    cout << "\t\tContact      : " << newPatient.contact << endl;
    cout << "\t\tDoctor       : " << newPatient.doctorName << endl;
    cout << "\t\tTiming       : " << newPatient.appointmentTime << endl;
    cout << "\t\tRegistration : Rs. " << regFee << endl;
    cout << "\t\tDoctor Fee   : Rs. " << doctorFee << endl;
    cout << "\t\t-----------------------" << endl;
    cout << "\t\tTotal Bill   : Rs. " << newPatient.total_bill << endl;
    cout << "\t\t-----------------------" << endl; 
   
    cout << "\nPress Enter to return to Main Menu...";
    cin.ignore(); 
    cin.get(); 
    system("cls");
}

void InternshipProcess()
{
    string Selection;
    cout << "Process Detail:\n" << endl;
    cout << "\t1. Register YourSelf.\n\t2. The duration of this internship is 2 months.\n\t3. Record.\n\t4. After Complete your Internship,We Provide You A Certificate .\n" << endl;
    cout << "Do You Want To Start Process/Apply (Yes/No): ";
    cin >> Selection;
    system("cls");

    if (Selection != "Yes" && Selection != "yes") 
    {
        return;
    }
    cout << "\t\t--------------------------------------------------------------------------------" << endl;
    cout << "\t\t================================================================================" << endl;
    cout << "\t\tWELLCOME TO THE CITY HOSPITAL Medical Training (Learning & Internship) Program.." << endl;
    cout << "\t\t--------------------------------------------------------------------------------" << endl;
    cout << "\t\t================================================================================" <<endl;
    string program;
    cout << "Which Program do you Relate?..(eg.MBBS,Nursing or Other): ";
    cin >> program;
    system("cls");
    if (program == "MBBS" || program == "mbbs" || program == "Mbbs" || program == "NURSING" || program == "nursing" || program == "Nursing")
    {
        cout << "\t\t--------------------------------------------------------------------------------" << endl;
        cout << "\t\t================================================================================" << endl;
        cout << "\t\tWELLCOME TO THE CITY HOSPITAL Medical Training (Learning & Internship) Program.." << endl;
        cout << "\t\t--------------------------------------------------------------------------------" << endl;
        cout << "\t\t================================================================================" << endl;
        // Naye patient ka reference index variable mein lena
        Patient newintern;
        newintern.id = 101 + totalPatients;
        newintern.purpose = "Internship";
        newintern.doctorName = "Not Applicable";
        newintern.appointmentTime = "10:00 AM - 12:00 PM";
        newintern.total_bill = 0;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nEnter Patient Name: ";
        getline(cin, newintern.name);
    
        cout << "Enter Age: ";
        cin >> newintern.age;
        if (newintern.age > 100 || newintern.age < 0) 
        {
            cout << "\nInvalid Age! Cancelling process." << endl;
            Sleep(2000); 
            system("cls"); 
            return;
        }
    
        cout << "Enter Gender (Male/Female): ";
        cin >> newintern.gender;
        if (newintern.gender != "Male" && newintern.gender != "male" && newintern.gender != "Female" && newintern.gender != "female") 
        {
            cout << "\nInvalid Gender! Cancelling process." << endl;
            Sleep(2000); 
            system("cls"); 
            return;
        }
    
        cout << "Enter Contact Number: ";
        cin >> newintern.contact;

        cout << " " <<endl;
        cout << "\n--- Internship Registerd Sucessfull ---" << endl;

        records[totalPatients] = newintern;
        totalPatients++;

        cout << "\n--- Internship registered successfully! ---" << endl;
        Sleep(1500); 
        system("cls");
        cout << "\t\t--- Internship Record ---" << endl;
        cout << "\t\tYour ID   : " << newintern.id << endl;
        cout << "\t\tName         : " << newintern.name << endl;
        cout << "\t\tAge          : " << newintern.age << endl;
        cout << "\t\tGender       :" << newintern.gender << endl;
        cout << "\t\tContact      : " << newintern.contact << endl;
        cout << "\t\tTiming       : " << newintern.appointmentTime << endl;
        cout << "\t\tDuration: 2 Months " << endl;
        cout << "\t\tRegistration : " << "Free" << endl;
        cout << "\t\t-----------------------" << endl;
   
        cout << "\nPress Enter to return to Main Menu...";
        cin.ignore(); 
        cin.get(); 
        system("cls");
    }
    else
    {
        cout << "Sorry!.. Programs available for MBBS & Nursing students." << endl;
        cout << "\nPress Enter to return to main menu..." << endl;
        cout << "Thank You..!";
        cin.ignore(); 
        cin.get(); 
        system("cls");
        return;
    }
    
}
void displayRecords()
{
    cout << "\n===== HOSPITAL RECORDS =====\n";

    if (totalPatients == 0)
    {
        cout << "No records found!\n";
    }
    else
    {
        for (int i = 0; i < totalPatients; i++)
        {
            cout << "\nPatient ID: " << records[i].id << endl;
            cout << "Name: " << records[i].name << endl;
            cout << "Purpose: " << records[i].purpose << endl;
            cout << "Age: " << records[i].age << endl;
            cout << "Gender: " << records[i].gender << endl;
            cout << "Contact: " << records[i].contact << endl;

            if (records[i].purpose == "Appointment")
            {
                cout << "Doctor: " << records[i].doctorName << endl;
                cout << "Time: " << records[i].appointmentTime << endl;
            }

            cout << "------------------------------------\n";
        }
    }
    cout << "\nPress Enter to continue...";
    cin.ignore(); 
    cin.get(); 
    system("cls");
}


