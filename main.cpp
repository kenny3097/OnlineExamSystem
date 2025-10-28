// Online Exam System by Kennedy Kariuki
// Demonstrates inheritance, polymorphism, constructors, destructors, and exception handling

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstdlib>   // for rand()
#include <ctime>     // for seeding random numbers

using namespace std;

// -------------------------------
// Custom Exception Classes
// -------------------------------
class InvalidExamDurationException : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Invalid exam duration! Duration must be greater than 0.";
    }
};

class GradingErrorException : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Grading failed due to invalid score or calculation issue.";
    }
};

// -------------------------------
// Abstract Base Class: Exam
// -------------------------------
class Exam {
protected:
    string examID;
    string subject;
    int duration; 

public:
    Exam(string id, string sub, int dur) : examID(id), subject(sub), duration(dur) {
        if (dur <= 0) {
            throw InvalidExamDurationException();
        }
    }

    virtual ~Exam() {
        cout << "Exam [" << examID << "] resources released.\n";
    }

    virtual void displayInfo() const {
        cout << "Exam ID: " << examID << endl;
        cout << "Subject: " << subject << endl;
        cout << "Duration: " << duration << " minutes" << endl;
    }

    // Pure virtual function that is to be implemented in derived classes)
    virtual double gradeExam() = 0;
};

// -------------------------------
// Derived Class: MultipleChoiceExam
// -------------------------------
class MultipleChoiceExam : public Exam {
private:
    int totalQuestions;
    int correctAnswers;

public:
    MultipleChoiceExam(string id, string sub, int dur, int totalQ, int correctA)
        : Exam(id, sub, dur), totalQuestions(totalQ), correctAnswers(correctA) {
        if (correctA > totalQ || totalQ <= 0) {
            throw GradingErrorException();
        }
    }

    ~MultipleChoiceExam() {
        cout << "MultipleChoiceExam [" << examID << "] destroyed.\n";
    }

    double gradeExam() override {
        double score = (static_cast<double>(correctAnswers) / totalQuestions) * 100;
        if (score < 0 || score > 100) {
            throw GradingErrorException();
        }
        cout << "Grading Multiple Choice Exam... Done.\n";
        return score;
    }

    void displayInfo() const override {
        Exam::displayInfo();
        cout << "Exam Type: Multiple Choice" << endl;
        cout << "Total Questions: " << totalQuestions << endl;
        cout << "Correct Answers: " << correctAnswers << endl;
    }
};

// -------------------------------
// Derived Class: EssayExam
// -------------------------------
class EssayExam : public Exam {
private:
    string topic;
    double score;

public:
    EssayExam(string id, string sub, int dur, string top)
        : Exam(id, sub, dur), topic(top), score(0.0) {}

    ~EssayExam() {
        cout << "EssayExam [" << examID << "] destroyed.\n";
    }

    double gradeExam() override {
        cout << "Enter grader-assigned score for essay on topic '" << topic << "' (0-100): ";
        cin >> score;

        if (score < 0 || score > 100) {
            throw GradingErrorException();
        }

        cout << "Grading Essay Exam... Done.\n";
        return score;
    }

    void displayInfo() const override {
        Exam::displayInfo();
        cout << "Exam Type: Essay" << endl;
        cout << "Topic: " << topic << endl;
    }
};

// -------------------------------
// MAIN PROGRAM
// -------------------------------
int main() {
    srand(time(0)); // seed random number generator
    cout << "===== Online Exam System by Kennedy Kariuki =====\n\n";

    try {
        // Create a Multiple Choice Exam instance
        MultipleChoiceExam mcExam("EX101", "Computer Science", 60, 10, 8);
        mcExam.displayInfo();
        double mcScore = mcExam.gradeExam();
        cout << "Final Score (MC Exam): " << mcScore << "%\n\n";

        // Create an Essay Exam instance
        EssayExam essay("EX202", "Ethics", 90, "Impact of Technology on Education");
        essay.displayInfo();
        double essayScore = essay.gradeExam();
        cout << "Final Score (Essay Exam): " << essayScore << "%\n\n";

    } catch (const InvalidExamDurationException& e) {
        cerr << e.what() << endl;
    } catch (const GradingErrorException& e) {
        cerr << e.what() << endl;
    } catch (const exception& e) {
        cerr << "Unexpected error: " << e.what() << endl;
    }

    cout << "\n===== Program Ended Gracefully =====" << endl;
    return 0;
}

