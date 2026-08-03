// examgrader.cpp
// Reads an answer key and a student's answers from files, grades the exam,
// and writes a report showing missed questions, total missed, percentage
// correct, and pass/fail status.

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
using namespace std;

const int NUM_QUESTIONS = 20;
const double PASSING_PERCENT = 70.0;

// Function Prototypes
void getAnswers(string fileName, char answers[], int size);
int gradeExam(const char correct[], const char student[], int size,
              int missedQ[], char missedInfo[][2]);
void writeReport(int missedQ[], int numMissed, char missedInfo[][2], int size);

int main()
{
    char correctAnswers[NUM_QUESTIONS];
    char studentAnswers[NUM_QUESTIONS];
    int missedQuestions[NUM_QUESTIONS];
    char missedInfo[NUM_QUESTIONS][2]; // [0]=correct answer [1]=student's answer

    getAnswers("CorrectAnswers.txt", correctAnswers, NUM_QUESTIONS);
    getAnswers("StudentAnswers.txt", studentAnswers, NUM_QUESTIONS);

    int numMissed = gradeExam(correctAnswers, studentAnswers, NUM_QUESTIONS,
                               missedQuestions, missedInfo);

    writeReport(missedQuestions, numMissed, missedInfo, NUM_QUESTIONS);

    return 0;
}

//******************************************************************
// getAnswers opens the file named fileName, verifies it opened     *
// correctly, and reads NUM_QUESTIONS single-character answers into *
// the answers array. Terminates the program if the file will not   *
// open.                                                             *
//******************************************************************
void getAnswers(string fileName, char answers[], int size)
{
    ifstream inFile;
    inFile.open(fileName);

    if (!inFile)
    {
        cout << "Error opening file: " << fileName << endl;
        exit(1);
    }

    for (int i = 0; i < size; i++)
        inFile >> answers[i];

    inFile.close();
}

//******************************************************************
// gradeExam compares the correct answers array to the student      *
// answers array. For each mismatch it records the question number  *
// in missedQ and stores the correct/student answer pair in         *
// missedInfo. Returns the total number of missed questions.        *
//******************************************************************
int gradeExam(const char correct[], const char student[], int size,
              int missedQ[], char missedInfo[][2])
{
    int numMissed = 0;

    for (int i = 0; i < size; i++)
    {
        if (correct[i] != student[i])
        {
            missedQ[numMissed] = i + 1; // question numbers are 1-based
            missedInfo[numMissed][0] = correct[i];
            missedInfo[numMissed][1] = student[i];
            numMissed++;
        }
    }

    return numMissed;
}

//******************************************************************
// writeReport calculates the percentage of questions answered      *
// correctly, determines pass/fail (>=70%), and displays a report   *
// listing each missed question with the correct and student answer.*
//******************************************************************
void writeReport(int missedQ[], int numMissed, char missedInfo[][2], int size)
{
    double percentCorrect = static_cast<double>(size - numMissed) / size * 100.0;

    cout << fixed << setprecision(1);
    cout << "\n===== Exam Grading Report =====\n";

    if (numMissed == 0)
    {
        cout << "No questions were missed!\n";
    }
    else
    {
        cout << "Question   Correct Answer   Student Answer\n";
        for (int i = 0; i < numMissed; i++)
        {
            cout << setw(6) << missedQ[i]
                 << setw(15) << missedInfo[i][0]
                 << setw(18) << missedInfo[i][1] << endl;
        }
    }

    cout << "\nTotal questions missed: " << numMissed << endl;
    cout << "Percentage correct: " << percentCorrect << "%" << endl;

    if (percentCorrect >= PASSING_PERCENT)
        cout << "Result: PASSED\n";
    else
        cout << "Result: FAILED\n";
}
