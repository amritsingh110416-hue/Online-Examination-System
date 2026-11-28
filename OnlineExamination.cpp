/*
    ONLINE EXAMINATION SYSTEM
    Language: C++ (C++11 or later)
    Project type: Menu-driven console application

    OOP concepts demonstrated:
    1. Encapsulation  - private data members in Question and Result
    2. Abstraction    - abstract User class
    3. Inheritance    - Admin and Student inherit from User
    4. Polymorphism   - overridden role() and displayMenu()
    5. File Handling  - questions.txt and results.txt store data

    Compile:
        g++ -std=c++11 OnlineExamination.cpp -o OnlineExamination

    Run:
        ./OnlineExamination       (Linux/macOS)
        OnlineExamination.exe     (Windows)

    Demo admin credentials:
        Username: admin
        Password: admin123

    Data files are created automatically in the same folder.
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <algorithm>

using namespace std;

const string QUESTION_FILE = "questions.txt";
const string RESULT_FILE = "results.txt";

// ------------------------- INPUT HELPERS -------------------------

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) {
            clearInput();
            return value;
        }
        cout << "Invalid input. Enter a number from "
             << minimum << " to " << maximum << ".\n";
        clearInput();
    }
}

bool containsPipe(const string& value) {
    return value.find('|') != string::npos;
}

string readRequiredText(const string& prompt) {
    while (true) {
        string value = readLine(prompt);
        if (value.empty()) {
            cout << "This field cannot be empty.\n";
        } else if (containsPipe(value)) {
            cout << "Please do not use the | character.\n";
        } else {
            return value;
        }
    }
}

void line() {
    cout << "------------------------------------------------------------\n";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

// ------------------------- QUESTION CLASS -------------------------

class Question {
private:
    int id;
    string questionText;
    string options[4];
    int correctOption;

public:
    Question() : id(0), correctOption(1) {}

    Question(int questionId, const string& text,
             const string optionArray[4], int answer)
        : id(questionId), questionText(text), correctOption(answer) {
        for (int i = 0; i < 4; ++i) {
            options[i] = optionArray[i];
        }
    }

    int getId() const {
        return id;
    }

    string getQuestionText() const {
        return questionText;
    }

    string getOption(int index) const {
        if (index < 0 || index > 3) return "";
        return options[index];
    }

    int getCorrectOption() const {
        return correctOption;
    }

    void display(int number) const {
        cout << "\nQ" << number << ". " << questionText << "\n";
        for (int i = 0; i < 4; ++i) {
            cout << "   " << (i + 1) << ". " << options[i] << "\n";
        }
    }

    // Store one question as a pipe-separated text record.
    string toFileRecord() const {
        ostringstream out;
        out << id << "|" << questionText;
        for (int i = 0; i < 4; ++i) {
            out << "|" << options[i];
        }
        out << "|" << correctOption;
        return out.str();
    }

    static bool fromFileRecord(const string& record, Question& question) {
        string fields[7];
        stringstream input(record);

        for (int i = 0; i < 7; ++i) {
            if (!getline(input, fields[i], '|')) return false;
        }

        try {
            int questionId = stoi(fields[0]);
            int answer = stoi(fields[6]);
            if (answer < 1 || answer > 4) return false;

            string optionArray[4] = {
                fields[2], fields[3], fields[4], fields[5]
            };

            question = Question(questionId, fields[1], optionArray, answer);
            return true;
        } catch (...) {
            return false;
        }
    }
};

// ------------------------- RESULT CLASS -------------------------

class Result {
private:
    string studentName;
    string rollNumber;
    int totalQuestions;
    int correctAnswers;
    int wrongAnswers;

public:
    Result() : totalQuestions(0), correctAnswers(0), wrongAnswers(0) {}

    Result(const string& name, const string& roll, int total, int correct)
        : studentName(name), rollNumber(roll),
          totalQuestions(total), correctAnswers(correct) {
        wrongAnswers = totalQuestions - correctAnswers;
    }

    double getPercentage() const {
        if (totalQuestions == 0) return 0.0;
        return (static_cast<double>(correctAnswers) / totalQuestions) * 100.0;
    }

    string getStudentName() const { return studentName; }
    string getRollNumber() const { return rollNumber; }
    int getTotalQuestions() const { return totalQuestions; }
    int getCorrectAnswers() const { return correctAnswers; }
    int getWrongAnswers() const { return wrongAnswers; }

    void displayScorecard() const {
        line();
        cout << "                    STUDENT SCORECARD\n";
        line();
        cout << left << setw(22) << "Student Name" << ": " << studentName << "\n";
        cout << left << setw(22) << "Roll Number" << ": " << rollNumber << "\n";
        cout << left << setw(22) << "Total Questions" << ": " << totalQuestions << "\n";
        cout << left << setw(22) << "Correct Answers" << ": " << correctAnswers << "\n";
        cout << left << setw(22) << "Wrong Answers" << ": " << wrongAnswers << "\n";
        cout << left << setw(22) << "Percentage" << ": "
             << fixed << setprecision(2) << getPercentage() << "%\n";

        string status;
        if (getPercentage() >= 40.0) status = "PASS";
        else status = "NEEDS IMPROVEMENT";

        cout << left << setw(22) << "Result" << ": " << status << "\n";
        line();
    }

    string toFileRecord() const {
        ostringstream out;
        out << studentName << "|" << rollNumber << "|"
            << totalQuestions << "|" << correctAnswers << "|"
            << wrongAnswers << "|" << fixed << setprecision(2)
            << getPercentage();
        return out.str();
    }
};

// ------------------------- FILE MANAGER CLASS -------------------------

class FileManager {
public:
    static vector<Question> loadQuestions() {
        vector<Question> questions;
        ifstream file(QUESTION_FILE.c_str());
        string record;

        while (getline(file, record)) {
            Question question;
            if (Question::fromFileRecord(record, question)) {
                questions.push_back(question);
            }
        }
        return questions;
    }

    static bool saveQuestions(const vector<Question>& questions) {
        ofstream file(QUESTION_FILE.c_str());
        if (!file) return false;

        for (size_t i = 0; i < questions.size(); ++i) {
            file << questions[i].toFileRecord() << "\n";
        }
        return true;
    }

    static bool appendResult(const Result& result) {
        ofstream file(RESULT_FILE.c_str(), ios::app);
        if (!file) return false;

        file << result.toFileRecord() << "\n";
        return true;
    }

    static void displayAllResults() {
        ifstream file(RESULT_FILE.c_str());
        if (!file) {
            cout << "\nNo examination results are available yet.\n";
            return;
        }

        string record;
        int count = 0;

        cout << "\n                    ALL EXAMINATION RESULTS\n";
        line();
        cout << left << setw(22) << "Student"
             << setw(16) << "Roll Number"
             << setw(12) << "Score"
             << setw(12) << "Percentage" << "\n";
        line();

        while (getline(file, record)) {
            string fields[6];
            stringstream input(record);
            bool valid = true;

            for (int i = 0; i < 6; ++i) {
                if (!getline(input, fields[i], '|')) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                cout << left << setw(22) << fields[0].substr(0, 20)
                     << setw(16) << fields[1].substr(0, 14)
                     << setw(12) << (fields[3] + "/" + fields[2])
                     << setw(12) << (fields[5] + "%") << "\n";
                ++count;
            }
        }

        if (count == 0) cout << "No valid result records found.\n";
        line();
    }
};

// ------------------------- BASE USER CLASS -------------------------

class User {
protected:
    string name;

public:
    explicit User(const string& userName) : name(userName) {}

    virtual string role() const = 0;       // Pure virtual function
    virtual void displayMenu() const = 0;  // Pure virtual function
    virtual ~User() {}

    string getName() const {
        return name;
    }
};

// ------------------------- ADMIN CLASS -------------------------

class Admin : public User {
public:
    explicit Admin(const string& adminName) : User(adminName) {}

    string role() const {
        return "Administrator";
    }

    void displayMenu() const {
        line();
        cout << "                  ADMINISTRATOR MENU\n";
        line();
        cout << "1. Add Question\n";
        cout << "2. View All Questions\n";
        cout << "3. Update Question\n";
        cout << "4. Delete Question\n";
        cout << "5. View Student Results\n";
        cout << "6. Logout\n";
        line();
    }

    bool login() const {
        cout << "\nADMIN LOGIN\n";
        line();
        string username = readLine("Username: ");
        string password = readLine("Password: ");

        // Demo credentials for the academic project.
        if (username == "admin" && password == "admin123") {
            cout << "\nLogin successful. Welcome, " << name << "!\n";
            return true;
        }

        cout << "\nIncorrect username or password.\n";
        return false;
    }

    void addQuestion() const {
        vector<Question> questions = FileManager::loadQuestions();

        cout << "\nADD NEW QUESTION\n";
        line();
        string text = readRequiredText("Enter question: ");
        string options[4];

        for (int i = 0; i < 4; ++i) {
            string prompt = "Enter option " + to_string(i + 1) + ": ";
            options[i] = readRequiredText(prompt);
        }

        int answer = readInt("Enter correct option (1-4): ", 1, 4);

        int newId = 1;
        for (size_t i = 0; i < questions.size(); ++i) {
            newId = max(newId, questions[i].getId() + 1);
        }

        questions.push_back(Question(newId, text, options, answer));

        if (FileManager::saveQuestions(questions)) {
            cout << "\nQuestion added successfully.\n";
        } else {
            cout << "\nError: Could not save the question file.\n";
        }
    }

    void viewQuestions() const {
        vector<Question> questions = FileManager::loadQuestions();

        cout << "\nQUESTION BANK\n";
        line();

        if (questions.empty()) {
            cout << "No questions have been added yet.\n";
            return;
        }

        for (size_t i = 0; i < questions.size(); ++i) {
            cout << "Question ID: " << questions[i].getId();
            questions[i].display(static_cast<int>(i + 1));
        }
        line();
    }

    void updateQuestion() const {
        vector<Question> questions = FileManager::loadQuestions();

        if (questions.empty()) {
            cout << "\nThere are no questions to update.\n";
            return;
        }

        viewQuestions();
        int id = readInt("\nEnter the Question ID to update: ", 1, 1000000);

        for (size_t i = 0; i < questions.size(); ++i) {
            if (questions[i].getId() == id) {
                cout << "\nEnter the updated details:\n";
                string text = readRequiredText("New question: ");
                string options[4];

                for (int j = 0; j < 4; ++j) {
                    string prompt = "New option " + to_string(j + 1) + ": ";
                    options[j] = readRequiredText(prompt);
                }

                int answer = readInt("New correct option (1-4): ", 1, 4);
                questions[i] = Question(id, text, options, answer);

                if (FileManager::saveQuestions(questions))
                    cout << "\nQuestion updated successfully.\n";
                else
                    cout << "\nError while updating question.\n";
                return;
            }
        }

        cout << "\nQuestion ID not found.\n";
    }

    void deleteQuestion() const {
        vector<Question> questions = FileManager::loadQuestions();

        if (questions.empty()) {
            cout << "\nThere are no questions to delete.\n";
            return;
        }

        viewQuestions();
        int id = readInt("\nEnter the Question ID to delete: ", 1, 1000000);

        for (vector<Question>::iterator it = questions.begin();
             it != questions.end(); ++it) {
            if (it->getId() == id) {
                questions.erase(it);
                if (FileManager::saveQuestions(questions))
                    cout << "\nQuestion deleted successfully.\n";
                else
                    cout << "\nError while deleting question.\n";
                return;
            }
        }

        cout << "\nQuestion ID not found.\n";
    }

    void adminPanel() const {
        if (!login()) return;

        int choice;
        do {
            displayMenu();
            choice = readInt("Enter your choice: ", 1, 6);

            switch (choice) {
                case 1: addQuestion(); break;
                case 2: viewQuestions(); break;
                case 3: updateQuestion(); break;
                case 4: deleteQuestion(); break;
                case 5: FileManager::displayAllResults(); break;
                case 6: cout << "\nAdmin logged out successfully.\n"; break;
            }

            if (choice != 6) pauseScreen();
        } while (choice != 6);
    }
};

// ------------------------- STUDENT CLASS -------------------------

class Student : public User {
private:
    string rollNumber;

public:
    Student(const string& studentName, const string& roll)
        : User(studentName), rollNumber(roll) {}

    string role() const {
        return "Student";
    }

    void displayMenu() const {
        line();
        cout << "                    STUDENT MENU\n";
        line();
        cout << "Student Name : " << name << "\n";
        cout << "Roll Number  : " << rollNumber << "\n";
        cout << "1. Start Examination\n";
        cout << "2. Logout\n";
        line();
    }

    void startExam() const {
        vector<Question> questions = FileManager::loadQuestions();

        if (questions.empty()) {
            cout << "\nNo questions are available. Please contact the administrator.\n";
            return;
        }

        cout << "\n                    ONLINE EXAMINATION\n";
        line();
        cout << "Student: " << name << " | Roll Number: " << rollNumber << "\n";
        cout << "Total questions: " << questions.size() << "\n";
        cout << "Each correct answer carries 1 mark. No negative marking.\n";
        cout << "Enter your answer as 1, 2, 3 or 4.\n";
        line();

        int score = 0;

        for (size_t i = 0; i < questions.size(); ++i) {
            questions[i].display(static_cast<int>(i + 1));
            int answer = readInt("Your answer (1-4): ", 1, 4);

            if (answer == questions[i].getCorrectOption()) {
                ++score;
            }
        }

        Result result(name, rollNumber, static_cast<int>(questions.size()), score);

        cout << "\nExamination submitted successfully!\n";
        result.displayScorecard();

        if (FileManager::appendResult(result)) {
            cout << "Your result has been saved successfully.\n";
        } else {
            cout << "Warning: Result could not be saved to the file.\n";
        }
    }

    void studentPanel() const {
        int choice;
        do {
            displayMenu();
            choice = readInt("Enter your choice: ", 1, 2);

            if (choice == 1) {
                startExam();
                pauseScreen();
            } else {
                cout << "\nStudent logged out successfully.\n";
            }
        } while (choice != 2);
    }
};

// ------------------------- MAIN APPLICATION -------------------------

int main() {
    cout << "\n";
    line();
    cout << "              WELCOME TO ONLINE EXAMINATION SYSTEM\n";
    line();

    int choice;

    do {
        cout << "\nMAIN MENU\n";
        line();
        cout << "1. Admin Login\n";
        cout << "2. Student Examination\n";
        cout << "3. Exit\n";
        line();

        choice = readInt("Enter your choice: ", 1, 3);

        if (choice == 1) {
            Admin admin("System Admin");
            User* user = &admin; // Base-class pointer demonstrates polymorphism.
            cout << "\nLogged-in role: " << user->role() << "\n";
            admin.adminPanel();
        } else if (choice == 2) {
            cout << "\nSTUDENT DETAILS\n";
            line();
            string studentName = readRequiredText("Enter student name: ");
            string roll = readRequiredText("Enter roll number: ");

            Student student(studentName, roll);
            User* user = &student; // Base-class pointer demonstrates polymorphism.
            cout << "\nWelcome, " << user->getName()
                 << " (" << user->role() << ")\n";
            student.studentPanel();
        } else {
            cout << "\nThank you for using the Online Examination System!\n";
        }

    } while (choice != 3);

    return 0;
}
