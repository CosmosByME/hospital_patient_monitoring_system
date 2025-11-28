#include <iostream>

using namespace std;

void show()
{
    cout << "===== HOSPITAL PATIENT MONITORING SYSTEM =====" << endl;
    cout << "1. Enter patient data" << endl;
    cout << "2. Display all records" << endl;
    cout << "3. Analyze data" << endl;
    cout << "4. Sort patient" << endl;
    cout << "5. Search patient" << endl;
    cout << "6. Exit" << endl;
}

void enter(int* p, int number, int* sizeOfArray)
{
    cout << "Enter heart rate for each patient: " << endl;
    int temp = *sizeOfArray;
    for (int i = *sizeOfArray; i < number + temp; i++) {
        do {
            cout << "Patient " << i + 1 << ": ";
            cin >> *(p + i);
            if (*(p + i) < 0) {
                cout << "Invalid data!. Try again." << endl;
                continue;
            }
            if (*(p + i) == 0) {
                cout << "Unfortunately we lost this patient. Rest in peace." << endl;
                continue;
            }
        } while (*(p + i) <= 0);
        *sizeOfArray += 1;
    }
    cout << "Patient data entered successfully." << endl;
}

void displayRecords(int* p, int sizeOfArray)
{
    cout << "--- Patient Records ---" << endl << endl;
    for (int i = 0; i < sizeOfArray; i++) {
        cout << "Patient " << i + 1 << ": heart rate = " << *(p + i) << "\t address = " << (p + i) << endl;
    }
}


void analyze(int* p, int sizeOfArray, int* minimum, int* maximum, double* average)
{
    *minimum = *p;
    *maximum = *p;
    *average = *p;
    for (int i = 1; i < sizeOfArray; i++) {
        if (*(p + i) <= *minimum) {
            *minimum = *(p + i);
        }
        else if (*(p + i) >= *maximum) {
            *maximum = *(p + i);
        }

        *average += *(p + i);
    }
    cout << "--- Data Analysis ---" << endl << endl;
    cout << "Lowest heart rate\t= " << *minimum << endl;
    cout << "Highest heart rate\t= " << *maximum << endl;
    cout << "Average heart rate\t= " << *average / sizeOfArray << endl;
}

void sortPatient(int* p, int sizeOfArray)
{
    for (int pass = 0; pass < sizeOfArray - 1; pass++) {
        for (int i = 1; i < sizeOfArray; i++) {
            if (*(p + i - 1) >= *(p + i)) {
                int temp = *(p + i);
                *(p + i) = *(p + i - 1);
                *(p + i - 1) = temp;
            }
        }
    }
    cout << "Patient sorted successfully." << endl;
}

void searchPatient(int* p, int sizeOfArray, int heartRate)
{
    int result = -1;
    for (int i = 0; i < sizeOfArray; i++) {
        if (*(p + i) == heartRate) {
            result = i + 1;
            cout << "Heart rate " << heartRate << " found for patient #" << result << endl;
        }
    }
    if (result == -1) {
        cout << "No patient found with heart rate " << heartRate << endl;
    }
}

int main()
{
    int patientData[30] = {};
    int sizeOfArray = 0;
    int choice;
    int number;
    int heartRate;
    int minimum = 0;
    int maximum = 0;
    double averag = 0.0;
    do {
        show();
        cout << "Choose option: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            do {
                cout << endl;
                cout << "--- Reception ---" << endl << endl;
                cout << "How many patients? ";
                cin >> number;
                if (number <= 30 && number > 0) {
                    enter(patientData, number, &sizeOfArray);
                    cout << endl;
                    continue;
                }
                if (number > 30 || sizeOfArray > 30) {
                    cout << "Invalid number of patients! Our hospital can have 30 people only." << endl;
                }
                if (number < 0) {
                    cout << "Invalid input! please try again." << endl;
                }
            } while (number > 30 && number <= 0);
            continue;
        case 2:
            if (sizeOfArray == 0) {
                cout << "No data available to show." << endl;
                continue;
            }
            cout << endl;
            displayRecords(patientData, sizeOfArray);
            cout << endl;
            continue;
        case 3:
            cout << endl;
            if (sizeOfArray == 0) {
                cout << "No data available to analyze." << endl;
                continue;
            }
            analyze(patientData, sizeOfArray, &minimum, &maximum, &averag);
            cout << endl;
            continue;
        case 4:
            cout << endl;
            cout << "--- Data Sorting ---" << endl << endl;
            if (sizeOfArray == 0) {
                cout << "No patients to sort." << endl;
                continue;
            }
            sortPatient(patientData, sizeOfArray);
            cout << endl;
            continue;
        case 5:
            cout << endl;
            cout << "--- Archive ---" << endl << endl;
            if (sizeOfArray == 0) {
                cout << "No data available to search." << endl;
                continue;
            }
            cout << "Enter heart rate to search: ";
            cin >> heartRate;
            searchPatient(patientData, sizeOfArray, heartRate);
            cout << endl;
            continue;
        case 6:
            cout << endl;
            cout << "Thank you! Program ended." << endl;
            break;
        default:
            cout << endl;
            cout << "Invalid choice! Please try again." << endl;
            cout << endl;
            continue;
        }
    } while (choice != 6);
    return 0;
}
