# 🎓 Campus Placement Shortlisting Engine in C++

## 📌 Project Overview

The **Campus Placement Shortlisting Engine** is a console-based application developed using C++. It automates the student shortlisting process for campus placements based on company requirements.

The system evaluates students using their CGPA, backlogs, and skill scores. It checks eligibility according to company criteria, calculates weighted scores, ranks eligible students, and selects the top candidates according to available vacancies.

The project demonstrates important Object-Oriented Programming (OOP) concepts in C++.

## 🎯 Objectives

- Automate the campus placement shortlisting process.
- Rank students based on their academic performance and technical skills.
- Check student eligibility according to company requirements.
- Prevent a student from being selected by multiple companies in the same placement round.
- Generate a placement shortlist report automatically.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Concepts:** Object-Oriented Programming
- **File Handling:** C++ File Handling
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio Code

## ✨ Key Features

1. **Student Registration:** Accepts student ID, name, CGPA, backlogs, and skill score.

2. **Company Registration:** Accepts company name, minimum CGPA, maximum backlogs, minimum skill score, and available vacancies.

3. **Eligibility Checking:** Checks whether students satisfy the company's eligibility criteria.

4. **Weighted Score Calculation:** Calculates the student's performance score using a formula.

   Weighted Score = (CGPA × 4) + (Skill Score × 0.6)

5. **Student Ranking:** Ranks eligible students according to their weighted scores.

6. **Operator Overloading:** Uses overloaded operators:
   - `>` for comparing student scores.
   - `==` for checking score equality.
   - `<<` for displaying student information.

7. **Duplicate Selection Prevention:** Ensures that a student selected by one company cannot be selected again by another company during the same placement round.

8. **Exception Handling:** Handles invalid CGPA, skill scores, backlogs, and capacity limits.

9. **File Handling:** Automatically generates a `shortlist.txt` file containing the placement results.

## 🏗️ Project Structure

The project consists of three main classes:

### 1. Student Class
Stores student information:
- Student ID
- Name
- CGPA
- Backlogs
- Skill Score
- Selection Status

It also calculates weighted scores and overloads comparison operators.

### 2. Company Class
Stores company requirements:
- Company Name
- Minimum CGPA
- Maximum Backlogs
- Minimum Skill Score
- Number of Vacancies

It checks whether a student satisfies the company's eligibility criteria.

### 3. PlacementEngine Class
Controls the complete placement process.

Responsibilities:
- Stores student and company records.
- Displays student information.
- Filters eligible students.
- Sorts students according to weighted scores.
- Selects candidates according to vacancies.
- Prevents multiple selections.
- Generates the final placement report.

## ⚙️ How the Project Works

The project follows these steps:

1. Enter the number of students.
2. Enter individual student details.
3. Enter the number of companies.
4. Enter company eligibility criteria.
5. Display all registered students.
6. Check student eligibility for each company.
7. Calculate weighted scores.
8. Rank eligible students in descending order.
9. Select the top students according to available vacancies.
10. Generate the final shortlist report.



## 🚀 Future Enhancements

- Develop a graphical user interface (GUI).
- Integrate a database for permanent student records.
- Add an admin login system.
- Generate placement statistics and analytics.
- Allow students to view their individual placement status.
- Add company-wise placement reports.

## 👩‍💻 Author

**Payal Saini**

B.Tech Student | Cyber Security

## 📄 License

This project is developed for academic and educational purposes.
