# Online Exam System (C++ Project)
**Developed by Kennedy Kariuki**

---

## Project Overview
This project simulates an **online university exam system** built in **C++**.  
It demonstrates key concepts of **Object-Oriented Programming (OOP)** such as:
- Abstract classes
- Inheritance
- Polymorphism
- Constructors and destructors
- Exception handling

The program supports different types of exams:
- **Multiple Choice Exam**
- **Essay Exam**

Each type has its own attributes, grading logic, and error handling.

---

## Features
 Abstract Base Class: `Exam`  
 Derived Classes: `MultipleChoiceExam`, `EssayExam`  
 Custom Exceptions:
- `InvalidExamDurationException`
- `GradingErrorException`

Randomized grading for multiple-choice exams  
Manual grading for essay exams  
 Handles invalid data safely with clear error messages  

---

##  How to Compile and Run
**Using the Command Prompt or VS Code Terminal:**

```bash
g++ main.cpp -o OnlineExam
OnlineExam.exe

Example Output (When Program Runs Successfully)

---- Online Exam System ----

Creating Multiple Choice Exam...
Exam ID: EX001
Subject: Computer Science
Duration: 60 minutes
Number of Questions: 5

Grading Multiple Choice Exam...
Randomly Generated Score: 82%

Creating Essay Exam...
Exam ID: EX002
Subject: Literature
Duration: 90 minutes
Essay Topic: "The Role of Technology in Modern Education"

Enter grader score (0–100): 75
Essay Exam Score: 75%

Exams graded successfully!




Example of Exception Handling (Invalid Duration)

---- Online Exam System ----

Creating Essay Exam...
Enter exam duration (minutes): -10

Error: Invalid exam duration provided. Duration must be positive.
Program continues safely...



Example of Grading Exception

---- Online Exam System ----

Creating Multiple Choice Exam...
Enter number of correct answers: -5

Error: Grading failed due to invalid score input.
Please check and retry.


