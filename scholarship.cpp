#include <iostream>
#include <string>
#include <cctype> // cctype helps us conversion into lower or uppercase characters
#include <iomanip> // iomanip means input/output manipulator, which helps us in spacing, text alignment etc.

using namespace std;

const int student_count = 5; // const means constant, its value is fixed
const int sub_count = 3;

int calculate_total(const int sub_marks[]) // user defined function to calculate total marks of one student
{
    int total = 0;
    for (int subject = 0; subject < sub_count; subject++)
    {
        total += sub_marks[subject];
    }
    return total;
}
double calc_percent(int total){
    return (total / 300.0) * 100;
}
inline bool is_eligible(double percentage, const int sub_marks[]){
    if (percentage < 85)
    {
        return false;
    }

    for (int subject = 0; subject < sub_count; subject++){
        if (sub_marks[subject] < 75){
            return false;}
    }
 return true;}
void processName(string name)
{
    int vowel_count = 0;
    int char_count = 0;
    int length = name.length(); // gives length of characters in the name

    for (int i = 0; i < length; i++)
    {
        name[i] = toupper(name[i]); // convert each letter of a name to uppercase

        if (name[i] == 'A' || name[i] == 'E' || name[i] == 'I' ||
            name[i] == 'O' || name[i] == 'U'){
            vowel_count++; // counts the vowels in the name
        }
if (name[i] != ' '){
            char_count++; // counts the characters except spaces in the name
        }}
    cout << "Name in uppercase: " << name << endl;
    cout << "Number of vowels: " << vowel_count << endl;
    cout << "Characters excluding spaces: " << char_count << endl;
}
void input_student(string names[], int marks[][sub_count]) // inputs the name and marks of each student
{
    for (int student = 0; student < student_count; student++){
        cout << "\nEnter the full name of student " << student + 1 << ": ";
        getline(cin, names[student]); // reads the full line (with spaces) and stores it in names[student]

        cout << "Enter marks for FOCP, Math, and ICT: ";
        cin >> marks[student][0] >> marks[student][1] >> marks[student][2]; // each mark goes in its own column
        cin.ignore(10000, '\n'); // after typing marks, Enter stays in the buffer; this clears it so getline can read the next name
    }
}

void disp_performance(const string names[],const int marks[][sub_count]) //read 2D marks table[name][marks], and const means that it will fixed and not changable

{
    cout << "\n_________Student Performance Report_________\n";
    cout << fixed << setprecision(2); // we used iomanip header or we can say library to set precision of decimal points to 2

    for (int student = 0; student < student_count; student++)
    {
        int total = calculate_total(marks[student]); // here we calculate total marks of one student, marks[student] is one row (3 marks) of the table
        double percentage = calc_percent(total); // here we make percentage from that total, we use calc_percent function for this

        cout << "\nStudent: " << names[student] // print name of student, names[student] is the name of current student
             << "\nTotal marks: " << total << " / 300" // print total marks out of 300 on new line
             << "\nPercentage: " << percentage << "%\n"; // print percentage with 2 decimal and percent sign

        processName(names[student]); // we send name to processName function, it show uppercase name, vowels, and characters
    }  
} 

void displ_class_info(const string names[],
                            const int marks[][sub_count]) // this function show topper, average and eligible students of class
{
    double percentages[student_count]; // array for save percentage of all 5 students
    double percentage_total = 0; // here we add all percentage, it start from zero, we use it for average
    double highest_percentage = 0; // here we keep the biggest percentage, it start from zero

    for (int student = 0; student < student_count; student++) // loop for all students
    {
        int total = calculate_total(marks[student]); // calculate total marks of current student
        percentages[student] = calc_percent(total); // tell percentage and save it in percentages array
        percentage_total += percentages[student]; // add this percentage in the sum to get average

        if (percentages[student] > highest_percentage) // check if this student percentage is more than student which have highest percentage in previus loop, if yes then this student have highest percentage
        {
            highest_percentage = percentages[student]; // if yes, then this become new highest percentage
        }
    }
    cout<< "\n________ Class details_________\n";
    cout<< "Class topper:\n";

    for (int student = 0; student < student_count; student++) 
    {

        if (percentages[student] == highest_percentage) // if student percentage have highest, he is topper
        {
        	cout << "\nScholarship eligible students:\n"; 
            cout << names[student] << " - " // print name of topper student
                 << percentages[student] << "%\n"; // print percentage, if there are more than 1 student all toppers will print
        }
    }

    cout << "Class average: " 
         << percentage_total / student_count << "%\n"; //  sum percentage of 5 students divide by 5 student. give us average

    
    bool eligible_student = false; //we used false means that at start we don't know how many are eligible

    for (int student = 0; student < student_count; student++) 
    {
        if (is_eligible(percentages[student], marks[student])) // is_eligible give true if percentage 85 or more and in every subject 75 or more
        {
            cout << names[student] << " - " 
                 << percentages[student] << "%\n"; 
            eligible_student = true; // here eligible_student become true because we have one eligible student
        }
    }
} 

int main() // program start from here
{
    string names[student_count]; // I used string to save names of 5 students
    int marks[student_count][sub_count]; // 2D array of 5 rows for students and 3 columns for subjects

    cout << "University Student Scholarship System\n";
    cout << "Enter marks out of 100 for each subject.\n"; 

    input_student(names, marks); // I used calling function to take names and marks from user
    disp_performance(names, marks); // I used calling function to show report of every student
    displ_class_info(names, marks); // I used calling function to show topper, average and eligible students

    return 0; 
}
