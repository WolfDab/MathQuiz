#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

struct MathProblem {
    string questionText;
    int correctAnswer;
};

void loadQuestions(vector<MathProblem>* questions, string filename) {
    ifstream inFile(filename);

    if (!inFile) {
        cout << "Error: Could not open " << filename << ". Please ensure the file exists." << endl;
        return;
    }

    string text;
    int answer;

    while (getline(inFile, text)) {
        inFile >> answer;
        inFile.ignore();

        MathProblem problem;
        problem.questionText = text;
        problem.correctAnswer = answer;

        questions->push_back(problem);
    }
    inFile.close();
}

void runQuiz(vector<MathProblem>* questions) {
    if (questions->empty()) {
        return;
    }

    ofstream outFile("QuizResults.txt");
    if (!outFile) {
        cout << "Error: Could not create output file." << endl;
        return;
    }

    int score = 0;
    int numQuestionsToAsk = 3;

    cout << "Welcome to the Math Quiz!\n\n";

    for (int i = 1; i <= numQuestionsToAsk; i++) {
        int randomIndex = rand() % questions->size();
        MathProblem currentProblem = questions->at(randomIndex);

        cout << "Question " << i << ": " << currentProblem.questionText << endl;
        cout << "Enter your answer: ";

        int userAnswer;
        cin >> userAnswer;
        cout << endl;

        if (userAnswer == currentProblem.correctAnswer) {
            score++;
        }

        outFile << "Question " << i << ": " << currentProblem.questionText << endl;
        outFile << "User's Answer: " << userAnswer << endl << endl;
    }

    outFile << "Final Score: " << score << " out of " << numQuestionsToAsk << endl;
    outFile.close();

    cout << "Results saved to QuizResults.txt" << endl;
}

int main() {
    srand(time(NULL));

    vector<MathProblem>* quizQuestions = new vector<MathProblem>();

    loadQuestions(quizQuestions, "Questions.txt");
    runQuiz(quizQuestions);

    delete quizQuestions;
    quizQuestions = nullptr;

    return 0;
}