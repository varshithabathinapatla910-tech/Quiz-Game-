#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits> 
using namespace std;
class Question {
private:
    string text;
    vector<string> options;
    int correctIndex;
public:
    Question(string q, string op1, string op2, string op3, string op4, int correct) {
        text = q;
        options.push_back(op1);
        options.push_back(op2);
        options.push_back(op3);
        options.push_back(op4);
        correctIndex = correct;
    }
    void display() {
        cout << "\n" << text << endl;
        for (int i = 0; i < 4; i++) {
            cout << i + 1 << ". " << options[i] << endl;
        }
    }

    bool checkAnswer(int ans) {
        return ans == correctIndex;
    }
};
class Score {
private:
    string filename;
public:
    Score(string file) {
        filename = file;
    }
    void saveScore(const string &name, int score) {
        ofstream fout(filename.c_str(), ios::app); 
        if (!fout) {
            cout << "Error: Could not open file!" << endl;
            return;
        }
        fout << name << " - " << score << endl;
        fout.flush();
        fout.close();
    }
    void displayScores() {
        ifstream fin(filename.c_str());
        if (!fin) {
            cout << "No scores found yet." << endl;
            return;
        }

        cout << "\n----- All Scores -----\n";
        string line;
        while (getline(fin, line)) {
            cout << line << endl;
        }
        fin.close();
    }
};

// -------------------------------------
// CLASS: Quiz
// -------------------------------------
class Quiz {
private:
    vector<Question> questions;
    int score;

public:
    Quiz() { score = 0; }

    void addQuestion(Question q) {
        questions.push_back(q);
}
    int start() {
        score = 0;
        int ans;
        cout << "\n===== QUIZ STARTED =====\n";
        for (int i = 0; i < questions.size(); i++) {
            questions[i].display();
            cout << "Your answer (1-4): ";
            cin >> ans;
            while (ans < 1 || ans > 4) {
                cout << "Invalid choice! Enter 1-4: ";
                cin >> ans;
            }

            if (questions[i].checkAnswer(ans)) {
                cout << "Correct!\n";
                score++;
            } else {
                cout << "Wrong!\n";
            }
        }

        return score;
    }
};
int main() {
    Score scoreManager("scores.txt"); 
    Quiz quiz;
    quiz.addQuestion(Question(
        "What is the capital of India?",
        "Mumbai", "Delhi", "Kolkata", "Chennai", 2
    ));
    quiz.addQuestion(Question(
        "Which language is used to write system software?",
        "Python", "Java", "C", "HTML", 3
    ));
    quiz.addQuestion(Question(
        "Who is the father of C++?",
        "James Gosling", "Guido van Rossum", "Bjarne Stroustrup", "Dennis Ritchie", 3
    ));
    quiz.addQuestion(Question(
        "Which data structure uses FIFO?",
        "Stack", "Queue", "Tree", "Graph", 2
    ));

    string name;
    char replay;
    cout << "Enter your name: ";
    getline(cin, name);
    do {
        int finalScore = quiz.start();
        cout << "\n===== QUIZ FINISHED =====\n";
        cout << "Your Score: " << finalScore << "/" << 4 << endl;
        scoreManager.saveScore(name, finalScore);
        scoreManager.displayScores();
        cout << "\nDo you want to play again? (y/n): ";
        cin >> replay;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    } while (replay == 'y' || replay == 'Y');

    cout << "\nThank you for playing!" << endl;
    return 0;
}
