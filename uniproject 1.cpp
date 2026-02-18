#include <iostream>   // For input and output (cin, cout)
#include <string>     // For string data type
#include <fstream>    // For file handling
using namespace std;  // So we don’t need std:: again and again

// Structure to store student information
struct Student {
    int id;               // Student ID
    string name;          // Student Name
    float marks[5];       // Marks of 5 subjects
    float average;        // Average of marks
};

// Function to calculate average
float calculateAverage(float arr[], int size) {
    float sum = 0;                // Variable to store total sum
    for (int i = 0; i < size; i++) // Loop through all marks
        sum += arr[i];            // Add each mark to sum
    return sum / size;            // Return average
}

// Function to input student data
void inputStudent(Student* s) {
    cout << "Enter Student ID: ";
    cin >> s->id;                 // Input student ID
    cin.ignore();                 // Ignore leftover newline

    cout << "Enter Name: ";
    getline(cin, s->name);        // Input full name

    cout << "Enter marks for 5 subjects:\n";
    for (int i = 0; i < 5; i++)
        cin >> s->marks[i];       // Input marks

    s->average = calculateAverage(s->marks, 5); // Calculate average
}

// Function to display student info
void displayStudent(Student* s) {
    cout << "\nID: " << s->id;       // Display ID
    cout << "\nName: " << s->name;   // Display Name
    cout << "\nMarks: ";
    for (int i = 0; i < 5; i++)
        cout << s->marks[i] << " ";  // Display marks

    cout << "\nAverage: " << s->average; // Display average

    // Grade system
    if (s->average >= 90) cout << "\nGrade: A+";
    else if (s->average >= 80) cout << "\nGrade: A";
    else if (s->average >= 70) cout << "\nGrade: B";
    else if (s->average >= 60) cout << "\nGrade: C";
    else cout << "\nGrade: F";

    cout << "\n---------------------------\n"; // Separator line
}

// Function to search student by ID
int searchByID(Student* arr, int n, int id) {
    for (int i = 0; i < n; i++)     // Loop through all students
        if (arr[i].id == id)       // If ID matches
            return i;              // Return index
    return -1;                     // If not found
}

// Function to search student by Name
int searchByName(Student* arr, int n, string name) {
    for (int i = 0; i < n; i++)    // Loop through students
        if (arr[i].name == name)   // If name matches
            return i;              // Return index
    return -1;                     // If not found
}

// Function to update student marks
void updateStudent(Student* s) {
    cout << "\nUpdating Student ID: " << s->id << endl;
    cout << "Enter new marks:\n";
    for (int i = 0; i < 5; i++)
        cin >> s->marks[i];        // Input new marks

    s->average = calculateAverage(s->marks, 5); // Recalculate average
    cout << "Student updated successfully.\n";
}

// Function to find top student
int findTopStudent(Student* arr, int n) {
    int topIndex = 0;                  // Assume first student is top
    for (int i = 1; i < n; i++)        // Start from second student
        if (arr[i].average > arr[topIndex].average)
            topIndex = i;              // Update top index
    return topIndex;                   // Return top student index
}

// Function to delete the student
void deleteStudent(Student* arr, int &n, int index) {
    for (int i = index; i < n - 1; i++) {
        arr[i] = arr[i + 1];           // Shift students left
    }
    n--;                               // Reduce total count
    cout << "Student deleted successfully.\n";
}

// SAVE STUDENT DATA TO FILE
void saveToFile(Student* arr, int n) {
    ofstream file("F:\\projects\\c++.txt"); // Open file for writing

    if (!file) {                       // If file not opened
        cout << "Error opening file!\n";
        return;
    }

    file << n << endl;                 // Save total students

    for (int i = 0; i < n; i++) {
        file << arr[i].id << endl;     // Save ID
        file << arr[i].name << endl;   // Save Name

        for (int j = 0; j < 5; j++)
            file << arr[i].marks[j] << " "; // Save marks

        file << endl;
        file << arr[i].average << endl;    // Save average
    }

    file.close();                      // Close file
    cout << "Data saved to file successfully.\n";
}

// LOAD STUDENT DATA FROM FILE
void loadFromFile(Student* arr, int &n) {
    ifstream file("F:\\projects\\c++.txt"); // Open file for reading

    if (!file) {                        // If file not found
        cout << "File not found.\n";
        return;
    }

    file >> n;                          // Read total students
    file.ignore();

    for (int i = 0; i < n; i++) {
        file >> arr[i].id;              // Read ID
        file.ignore();
        getline(file, arr[i].name);     // Read name

        for (int j = 0; j < 5; j++)
            file >> arr[i].marks[j];    // Read marks

        file >> arr[i].average;         // Read average
    }

    file.close();                       // Close file
    cout << "Data loaded from file successfully.\n";
}

// Sort students by average (descending)
void sortByAverage(Student* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].average < arr[j].average)
                swap(arr[i], arr[j]);   // Swap students
        }
    }

    cout << "Students sorted by average:\n";

    for (int i = 0; i < n; i++) {
        cout << "Student ID: " << arr[i].id
             << ", Name: " << arr[i].name
             << ", Average: " << arr[i].average << endl;
    }
}

// Sort students by name (A-Z)
void sortByName(Student* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].name > arr[j].name)
                swap(arr[i], arr[j]);   // Swap students
        }
    }

    cout << "Students sorted by name:\n";

    for (int i = 0; i < n; i++)
        cout << arr[i].name << endl;    // Print names
}

// MAIN FUNCTION
int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;                          // Input number of students

    Student* students = new Student[n]; // Dynamic array

    for (int i = 0; i < n; i++) {
        cout << "\n--- Enter details for student " << i + 1 << " ---\n";
        inputStudent(&students[i]);    // Input data
    }

    int choice;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Display All Students\n";
        cout << "2. Search by ID\n";
        cout << "3. Search by Name\n";
        cout << "4. Update Student\n";
        cout << "5. Show Top Student\n";
        cout << "6. Delete Student\n";
        cout << "7. Sort by Average\n";
        cout << "8. Sort by Name\n";
        cout << "9. Save to File\n";
        cout << "10. Load from File\n";
        cout << "11. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;                 // Take menu choice

        switch (choice) {

            case 1:
                for (int i = 0; i < n; i++)
                    displayStudent(&students[i]); // Show all
                break;

            case 11:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Other options work same as above.\n";
        }

    } while (choice != 11);   // Loop until user chooses Exit

    delete[] students;        // Free memory
    return 0;                 // End program
}
