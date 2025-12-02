							// Welcome to My Project - Patient Management System
							// It allows user to add patients to the system with the following information:
							// First & Last name, Age, Diagnosis, Room Number and ID. 
							// My project allows user: 
							// 1. To change any information about any patient 
							// 2. To Display all patients in the system
							// 3. To display information about specific patient by their name or id. 
							// 4. Add, edit, and delete medications of the specific patient
							// 5. Print all patients with the same diagnosis or in the same room 
							// 6. Save all patients in the external txt document
#include <iostream>
#include "binarySearchTree.h"
#include <fstream>
#include <iomanip>
using namespace std; 

// Function to check is the admission date is valid

bool isValidDate(int month, int day, int year)
{
	if (year < 1900 || year > 2100)
		return false;

	if (month < 1 || month > 12)
		return false;

	int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

	if (day < 1 || day > daysInMonth[month - 1])
		return false;

	return true;
}
// Function to get information about the new patient

void enterPatient(bSearchTreeType<Patient>& patientTree) {
	Patient p;

	cout << "Enter first name of the patient: ";
	cin >> p.firstName;
	cout << endl; 

	cout << "Enter last name of the patient: ";
	cin >> p.lastName;
	cout << endl;

	// age

	cout << "Enter age of the patient: ";
	while (!(cin >> p.age)) {
		cout << "*** Invalid input. *** \nPlease enter a number: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}

	// Diagnosis

	cout << endl << "Enter diagnosis of the patient: ";
	cin.ignore();  
	getline(cin, p.diagnosis);

	// id

	cout << endl << "Assign ID to the patient: ";
	while (!(cin >> p.id)) {
		cout << "*** Invalid input. *** \nPlease enter a number: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}

	// room number

	cout << endl << "Enter room number of the patient: ";
	while (!(cin >> p.roomNumber)) {
		cout << "*** Invalid input. *** \nPlease enter a number: ";
		cin.clear();
		cin.ignore(1000, '\n');
	}

	// admission date

	int d, m, y;

	while (true)
	{
		cout << endl << "Enter admission date (MM DD YYYY): ";
		cin >> m >> d >> y;

		if (isValidDate(m, d, y))
			break;
		else
			cout << "*** Invalid date - please try again ***\n";
	}

	p.admissionDay = d;
	p.admissionMonth = m;
	p.admissionYear = y;

	patientTree.insert(p);
	cout << endl << "*** Patient added successfully! ***\n\n";
}
// Function to print menu of operations after every action

void printMenu() {
	cout << "1. Add a new patient" << endl;
	cout << "2. Display all patients" << endl;
	cout << "3. Search for patients" << endl;
	cout << "4. Change information about specific patient" << endl;
	cout << "5. Delete Spcific Patient" << endl; 
	cout << "6. Save all patients to the document" << endl;
	cout << "7. Manage medication for specific patient" << endl; 
	cout << "8. Exit" << endl;
	cout << "Choose option: ";
}

// Function to print information about all the patients in the system 

void printAllPatients(bSearchTreeType<Patient>& patientTree) {
	cout << endl;
	cout << "***List of Patients: ***" << endl;
	patientTree.printPatients();
}

// Function to search and print information for patients(by first/last name, id, diagnosis, and room number)

void patientSearch(bSearchTreeType<Patient>& patientTree) {
	cout << "How do you want to search for patients :" << endl; 
	cout << "1. Search for a specific patient by ID" << endl; 
	cout << "2. Search for a specific patient by first name" << endl; 
	cout << "3. Search for a spicific patient by last name" << endl; 
	cout << "4. Search for patients with the same diagnosis" << endl; 
	cout << "5. Search for patients by the room number" << endl << endl; 
	cout << "Please choose from the options above: "; 
	int searchChoise; 
	cin >> searchChoise; 

	if (searchChoise == 1) {
		int id;
		cout << "Please enter the id of the patient you are looking for: ";
		cin >> id;
		cout << endl;
		patientTree.searchById(id);
		cout << endl;
	}
	else if (searchChoise == 2) {
		string name;
		cout << "Please enter the first name of the patient you are looking for: ";
		cin >> name;
		cout << endl;
		patientTree.searchByName(name);
		cout << endl;
	}
	else if (searchChoise == 3) {
		string surname;
		cout << "Please enter the last name of the patient you are looking for: ";
		cin >> surname;
		cout << endl;
		patientTree.searchBySurname(surname);
		cout << endl;
	}
	else if (searchChoise == 4) {
		string diagnosis;
		cout << "Please enter the diagnosis you want to search: ";
		cin >> diagnosis;
		cout << endl;
		patientTree.printByDiagnosis(diagnosis);
		
	}
	else if (searchChoise == 5) {
		int room;
		cout << "Please enter the room you want to print: ";
		cin >> room;
		cout << endl;
		patientTree.printRoom(room);
	}
	else {
		cout << endl << "*** Invalid Choise ***" << endl << endl;
	}
}

// Function to change information for specific patient(searchs by id)

void changePatient(bSearchTreeType<Patient>& patientTree) {
	int id; 
	cout << "Please enter the id of the patient you want to change: "; 
	cin >> id; 
	cout << endl; 
	patientTree.changePatient(id); 
}

// Function to delete specific patients from the system(searchs by id)

void deletePatient(bSearchTreeType<Patient>& patientTree) {
	int id;
	cout << "Enter the ID of the patient to delete: ";
	cin >> id;

	Patient temp;
	temp.id = id;   // only ID matters for comparison
	patientTree.deleteNode(temp);
}

// Function to work with medications of the specific patient

void manageMedications(bSearchTreeType<Patient>& patientTree) {
	int id;
	cout << "Enter the ID of the patient to work with their medications: ";
	cin >> id;
	patientTree.manageMedications(id); 

}

int main() {
	bSearchTreeType<Patient> patientTree; 
	int n;
	cout << setw(80) << "--- Welcome to the Patient Management System ---" << endl;
	while (true){
		printMenu();
		cin >> n; 
		cout << endl; 
		if (n == 1) {
			enterPatient(patientTree);
		}
		else if (n == 2) {
			printAllPatients(patientTree); 
		}
		else if (n == 3) {
			patientSearch(patientTree);
		}
		else if (n == 4) {
			changePatient(patientTree);
		}
		else if (n == 5) {
			deletePatient(patientTree);
		}
		else if (n == 6) {
			string fileName;
			cout << "Please name the file :";
			cin >> fileName;
			patientTree.saveToFile(fileName);
		}
		else if (n == 7) {
			manageMedications(patientTree); 
		}
		else if (n == 8) {
			cout << endl << "** Thanks for using our system! Hope to see you soon ***" << endl;
			break; 
		}
		else {
			cout << "***Please enter a valid value from the following options!***" << endl << endl; 
		}
	}
	return 0; 
}