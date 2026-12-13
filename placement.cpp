
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include<limits>
using namespace std;

// ==========================================
// CLASS 1: STUDENT
// ==========================================

class Student
{
private:
    int id;
    string name;
    float cgpa;
    int backlogs;
    float skillScore;
    bool selected;

public:

    // Constructor
    Student()
    {
        id = 0;
        name = "";
        cgpa = 0;
        backlogs = 0;
        skillScore = 0;
        selected = false;
    }

    // Parameterized Constructor
    Student(int i, string n, float c, int b, float s)
    {
        if (c < 0 || c > 10)
            throw invalid_argument("Invalid CGPA!");

        if (s < 0 || s > 100)
            throw invalid_argument("Invalid Skill Score!");

        if (b < 0)
            throw invalid_argument("Invalid Backlogs!");

        id = i;
        name = n;
        cgpa = c;
        backlogs = b;
        skillScore = s;
        selected = false;
    }

    // Calculate Weighted Score
    float getScore() const
    {
        return (cgpa * 4) + (skillScore * 0.6);
    }

    // Getter Functions
    int getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    float getCGPA() const
    {
        return cgpa;
    }

    int getBacklogs() const
    {
        return backlogs;
    }

    float getSkillScore() const
    {
        return skillScore;
    }

    bool isSelected() const
    {
        return selected;
    }

    void markSelected()
    {
        selected = true;
    }

    // Overloading Greater Than Operator
    bool operator>(const Student& s) const
    {
        return getScore() > s.getScore();
    }

    // Overloading Equal Operator
    bool operator==(const Student& s) const
    {
        return getScore() == s.getScore();
    }

    // Overloading Insertion Operator
    friend ostream& operator<<(ostream& out, const Student& s)
    {
        out << left << setw(8) << s.id
            << setw(15) << s.name
            << setw(10) << s.cgpa
            << setw(10) << s.backlogs
            << setw(12) << s.skillScore
            << setw(12) << s.getScore();

        return out;
    }
};


// ==========================================
// CLASS 2: COMPANY
// ==========================================

class Company
{
private:
    string companyName;
    float minCGPA;
    int maxBacklogs;
    float minSkillScore;
    int vacancies;

public:

    // Constructor
    Company()
    {
        companyName = "";
        minCGPA = 0;
        maxBacklogs = 0;
        minSkillScore = 0;
        vacancies = 0;
    }

    Company(string n, float c, int b, float s, int v)
    {
        if (c < 0 || c > 10)
            throw invalid_argument("Invalid Company CGPA Criteria!");

        if (s < 0 || s > 100)
            throw invalid_argument("Invalid Company Skill Criteria!");

        if (b < 0 || v < 0)
            throw invalid_argument("Invalid Backlogs or Vacancies!");

        companyName = n;
        minCGPA = c;
        maxBacklogs = b;
        minSkillScore = s;
        vacancies = v;
    }

    // Check Student Eligibility
    bool isEligible(const Student& s) const
    {
        return s.getCGPA() >= minCGPA &&
               s.getBacklogs() <= maxBacklogs &&
               s.getSkillScore() >= minSkillScore;
    }

    string getName() const
    {
        return companyName;
    }

    int getVacancies() const
    {
        return vacancies;
    }

    // Display Company Details
    void display() const
    {
        cout << "\nCompany Name: " << companyName;
        cout << "\nMinimum CGPA: " << minCGPA;
        cout << "\nMaximum Backlogs: " << maxBacklogs;
        cout << "\nMinimum Skill Score: " << minSkillScore;
        cout << "\nVacancies: " << vacancies << endl;
    }
};


// ==========================================
// CLASS 3: PLACEMENT ENGINE
// ==========================================

class PlacementEngine
{
private:
    Student students[100];
    Company companies[10];

    int studentCount;
    int companyCount;

public:

    PlacementEngine()
    {
        studentCount = 0;
        companyCount = 0;
    }

    // Add Student
    void addStudent(const Student& s)
    {
        if (studentCount >= 100)
            throw runtime_error("Student limit reached!");

        students[studentCount++] = s;
    }

    // Add Company
    void addCompany(const Company& c)
    {
        if (companyCount >= 10)
            throw runtime_error("Company limit reached!");

        companies[companyCount++] = c;
    }

    // Display All Students
    void displayStudents() const
    {
        cout << "\n========== STUDENT RECORDS ==========\n";

        cout << left << setw(8) << "ID"
             << setw(15) << "Name"
             << setw(10) << "CGPA"
             << setw(10) << "Backlogs"
             << setw(12) << "Skills"
             << setw(12) << "Score" << endl;

        for (int i = 0; i < studentCount; i++)
        {
            cout << students[i] << endl;
        }
    }

    // Shortlisting Function
    void startShortlisting()
    {
        ofstream file("shortlist.txt");

        if (!file)
        {
            throw runtime_error("Unable to create shortlist.txt");
        }

        file << "CAMPUS PLACEMENT SHORTLIST REPORT\n";

        cout << "\n========== PLACEMENT SHORTLIST ==========\n";

        // Process Companies One By One
        for (int c = 0; c < companyCount; c++)
        {
            cout << "\n========================================\n";
            cout << "COMPANY: " << companies[c].getName() << endl;
            cout << "========================================\n";

            companies[c].display();

            // Temporary array of eligible students
            Student eligible[100];
            int eligibleCount = 0;

            // Filter Eligible Students
            for (int i = 0; i < studentCount; i++)
            {
                if (!students[i].isSelected() &&
                    companies[c].isEligible(students[i]))
                {
                    eligible[eligibleCount++] = students[i];
                }
            }

            // Sort Using Overloaded > Operator
            for (int i = 0; i < eligibleCount - 1; i++)
            {
                for (int j = i + 1; j < eligibleCount; j++)
                {
                    if (eligible[j] > eligible[i])
                    {
                        Student temp = eligible[i];
                        eligible[i] = eligible[j];
                        eligible[j] = temp;
                    }
                }
            }

            cout << "\nEligible Students (Ranked):\n";

            for (int i = 0; i < eligibleCount; i++)
            {
                cout << i + 1 << ". " << eligible[i] << endl;
            }

            // Shortlist Top N Students
            int selectedCount = 0;

            file << "\n----------------------------------------\n";
            file << "Company: " << companies[c].getName() << endl;

            for (int i = 0;
                 i < eligibleCount &&
                 selectedCount < companies[c].getVacancies();
                 i++)
            {
                // Find original student
                for (int j = 0; j < studentCount; j++)
                {
                    if (students[j].getId() == eligible[i].getId())
                    {
                        students[j].markSelected();
                        break;
                    }
                }

                cout << "\nSELECTED: " << eligible[i].getName();

                file << "\nRank: " << selectedCount + 1;
                file << "\nStudent ID: " << eligible[i].getId();
                file << "\nName: " << eligible[i].getName();
                file << "\nCGPA: " << eligible[i].getCGPA();
                file << "\nBacklogs: " << eligible[i].getBacklogs();
                file << "\nSkill Score: " << eligible[i].getSkillScore();
                file << "\nWeighted Score: " << eligible[i].getScore() << "\n";

                selectedCount++;
            }

            if (selectedCount == 0)
            {
                cout << "\nNo students selected!";
                file << "\nNo students selected!\n";
            }

            cout << "\nTotal Selected: " << selectedCount << endl;
        }

        file << "\nPLACEMENT PROCESS COMPLETED!\n";

        file.close();

        cout << "\n========================================\n";
        cout << "SHORTLISTING COMPLETED SUCCESSFULLY!";
        cout << "\nReport saved in shortlist.txt";
        cout << "\n========================================\n";
    }
};


// ==========================================
// MAIN FUNCTION
// ==========================================

int main()
{
    try
    {
        PlacementEngine engine;

        int studentCount, companyCount;

        // Student Input
        cout << "\n===== STUDENT DETAILS =====\n";

        cout << "Enter number of students (maximum 100): ";
        cin >> studentCount;

        if (studentCount < 1 || studentCount > 100)
            throw invalid_argument("Invalid number of students!");

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < studentCount; i++)
        {
            int id, backlogs;
            string name;
            float cgpa, skillScore;

            cout << "\nEnter details of Student " << i + 1 << endl;

            cout << "Enter Student ID: ";
            cin >> id;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Student Name: ";
            getline(cin, name);

            cout << "Enter CGPA: ";
            cin >> cgpa;

            cout << "Enter Backlogs: ";
            cin >> backlogs;

            cout << "Enter Skill Score (0-100): ";
            cin >> skillScore;

            Student s(id, name, cgpa, backlogs, skillScore);

            engine.addStudent(s);
        }

        // Company Input
        cout << "\n===== COMPANY DETAILS =====\n";

        cout << "Enter number of companies (maximum 10): ";
        cin >> companyCount;

        if (companyCount < 1 || companyCount > 10)
            throw invalid_argument("Invalid number of companies!");

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < companyCount; i++)
        {
            string name;
            float minCGPA, minSkillScore;
            int maxBacklogs, vacancies;

            cout << "\nEnter details of Company " << i + 1 << endl;

            cout << "Enter Company Name: ";
            getline(cin, name);

            cout << "Enter Minimum CGPA: ";
            cin >> minCGPA;

            cout << "Enter Maximum Backlogs: ";
            cin >> maxBacklogs;

            cout << "Enter Minimum Skill Score: ";
            cin >> minSkillScore;

            cout << "Enter Number of Vacancies: ";
            cin >> vacancies;

            Company c(name, minCGPA, maxBacklogs,
                     minSkillScore, vacancies);

            engine.addCompany(c);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // Display Students
        cout << "\n===== ALL STUDENTS =====\n";
        engine.displayStudents();

         //Start Shortlisting
        cout << "\n===== PLACEMENT SHORTLISTING =====\n";
       engine.startShortlisting();

        cout << "\nShortlisting completed successfully!";
        cout << "\nResult saved in shortlist.txt\n";
    }

    catch (const exception &e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}