#include <iostream>
#include <string>
#include <algorithm> // for std::max
#include <ctime>
#include<fstream>
#include<cstdlib>
#include<conio.h>
#include <limits>
#define NOMINMAX        // Prevent windows.h from defining min/max macros
#include <windows.h>    // for console colors


using namespace std;

// ================= COLORS =================
void green() { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10); }
void red() { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12); }
void yellow() { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14); }
void blue() { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 11); }
void white() { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 15); }

// ================= CLEAR SCREEN =================
void clearScreen() { system("cls"); }

// ================= QUESTION ARRAYS =================
const int MAX_QUESTIONS = 200;
string questions[MAX_QUESTIONS];
string optA[MAX_QUESTIONS], optB[MAX_QUESTIONS], optC[MAX_QUESTIONS], optD[MAX_QUESTIONS];
int correctAns[MAX_QUESTIONS];
int difficulty[MAX_QUESTIONS];
int wrongIndices[MAX_QUESTIONS];
int totalQuestions = 0;

// ================= LIFELINES =================
bool used5050 = false, usedSkip = false, usedReplace = false, usedExtraTime = false;

// ================= WRONG ANSWERS (Phase-3) =================
string wrongQuestions[50];
string wrongUserAnswers[50];
string wrongCorrectAnswers[50];
int wrongCount = 0;

// ================= TIMER =================
bool startTimer(int seconds, char& userAnswer)
{
    time_t start = time(NULL);
    while (true)
    {
        if (_kbhit())
        {
            userAnswer = _getch();
            return true;
        }
        if (difftime(time(NULL), start) >= seconds) return false;
    }
}

// ================= DATE FUNCTION =================
string getDateTime() {
    time_t now = time(0);
    char buffer[26]; // ctime_s requires a 26-char buffer
    ctime_s(buffer, sizeof(buffer), &now);
    return string(buffer);
}

// ================= LOAD QUESTIONS =================
int loadQuestions(string filename)
{
    ifstream file(filename);  // Open the file
    if (!file) {
        red();
        cout << "Cannot open file: " << filename << endl;
        white();
        return 0;  // Return 0 if file not found
    }

    totalQuestions = 0;  // Reset question count

    while (totalQuestions < MAX_QUESTIONS) {
        // Read question
        getline(file, questions[totalQuestions]);
        if (questions[totalQuestions] == "") break;  // Stop if empty line

        // Read options
        getline(file, optA[totalQuestions]);
        getline(file, optB[totalQuestions]);
        getline(file, optC[totalQuestions]);
        getline(file, optD[totalQuestions]);

        // Read correct answer and difficulty
        char ans;
        int diff;
        file >> ans >> diff;
        file.ignore(numeric_limits<streamsize>::max(), '\n');  // Clear newline

        // Convert answer to number 1-4
        if (ans == 'A' || ans == 'a') correctAns[totalQuestions] = 1;
        else if (ans == 'B' || ans == 'b') correctAns[totalQuestions] = 2;
        else if (ans == 'C' || ans == 'c') correctAns[totalQuestions] = 3;
        else if (ans == 'D' || ans == 'd') correctAns[totalQuestions] = 4;
        else correctAns[totalQuestions] = 0;  // Invalid answer

        difficulty[totalQuestions] = diff;  // Save difficulty
        totalQuestions++;  // Move to next question
    }

    file.close();  // Close file
    return totalQuestions;  // Return number of questions loaded
}


// ================= SHUFFLE QUESTIONS =================
void shuffleQuestions(int indices[], int n)
{
    for (int i = 0; i < n; i++)
    {
        int j = rand() % n;
        swap(indices[i], indices[j]);
    }
}

// ================= APPLY NEGATIVE MARKS =================
int applyNegativeMarks(int level)
{
    if (level == 1) return -2;
    if (level == 2) return -3;
    return -5;
}

// ================= LIFELINES =================
void lifeline_5050(int index)
{
    if (used5050) { cout << "50/50 already used!\n"; return; }
    used5050 = true;
    int correctIndex = correctAns[index] - 1;
    if (correctIndex != 0) optA[index] = "--";
    if (correctIndex != 1) optB[index] = "--";
    if (correctIndex != 2) optC[index] = "--";
    if (correctIndex != 3) optD[index] = "--";
    cout << "50/50 applied!" << endl;
}

bool lifeline_skip()
{
    if (usedSkip) { cout << "Skip already used!\n"; return false; }
    usedSkip = true;
    cout << "Question skipped!" << endl;
    return true;
}

int lifeline_replace(int currentIndex, int total)
{
    if (usedReplace) { cout << "Replace already used!\n"; return currentIndex; }
    usedReplace = true;
    cout << "Question replaced!" << endl;
    return (currentIndex + 1) % total;
}

int lifeline_extraTime()
{
    if (usedExtraTime) { cout << "Extra Time already used!\n"; return 0; }
    usedExtraTime = true;
    cout << "Extra 10 seconds granted!" << endl;
    return 10;
}

// ================= ASK QUESTION =================
int askQuestion(int index, int& streak, int& totalNegative, int& totalBonus)
{
    if (index < 0 || index >= totalQuestions) return 0;

    yellow();
    cout << endl << questions[index] << endl;
    white();

    cout << "A. " << optA[index] << endl;
    cout << "B. " << optB[index] << endl;
    cout << "C. " << optC[index] << endl;
    cout << "D. " << optD[index] << endl;
    cout << "Enter your answer (A-D) or lifeline (L): ";

    char userChar;
    int timeLimit = 10;
    bool answered = startTimer(timeLimit, userChar);

    if (!answered)
    {
        int neg = -applyNegativeMarks(difficulty[index]);
        red();
        cout << "\nTime's up! \nNegative Points: " << -neg << endl;
        white();
        streak = 0;
        totalNegative += -neg;
        return neg;
    }

    userChar = toupper(userChar);

    if (userChar == 'L')
    {
        cout << "\nSelect Lifeline: 1=50/50, 2=Skip, 3=Replace, 4=ExtraTime: " << endl;
        char lchoice = _getch();
        switch (lchoice)
        {
        case '1': lifeline_5050(index); return askQuestion(index, streak, totalNegative, totalBonus);
        case '2': if (lifeline_skip()) return 0; else return askQuestion(index, streak, totalNegative, totalBonus);
        case '3': return -1;
        case '4': timeLimit += lifeline_extraTime(); return askQuestion(index, streak, totalNegative, totalBonus);
        default: cout << "Invalid lifeline!\n"; return askQuestion(index, streak, totalNegative, totalBonus);
        }
    }

    int answer = 0;
    if (userChar >= 'A' && userChar <= 'D') answer = userChar - 'A' + 1;
    else { cout << "Invalid input! Please enter A, B, C, or D.\n"; return askQuestion(index, streak, totalNegative, totalBonus); }

    if (answer == correctAns[index])
    {
        green(); cout << "\nCorrect!" << endl; white();
        streak++;
        int score = 10, bonus = 0;
        if (streak == 3) { score += 5; bonus += 5; cout << "Streak Bonus +5!\n"; }
        if (streak == 5) { score += 15; bonus += 15; cout << "Ultra Streak +15!\n"; }
        totalBonus += bonus;
        return score;
    }
    else
    {
        int neg = -applyNegativeMarks(difficulty[index]);
        red();
        cout << "\nWrong! Correct Answer: " << char('A' + correctAns[index] - 1)
            << "\nNegative Points: " << -neg << endl;
        white();
        streak = 0;
        totalNegative += -neg;

        wrongUserAnswers[index] = "Wrong / Timeout";
        wrongIndices[wrongCount++] = index;

        return neg;
    }
}

// ================= HIGH SCORE =================
int getHighScore()
{
    ifstream fin("highscores.txt");  // Open the high score file
    if (!fin) {
        cout << "File not found,";
        return 0;
    }

    int highScore = 0;
    fin >> highScore;  // Read the high score from file
    fin.close();        // Close the file

    return highScore;   // Return the score
}


void updateHighScore(int score)
{
    ofstream fout("highscores.txt");
    fout << score;
    fout.close();
}
void saveQuizLog(string name, int score, int correct, int wrong) {
    ofstream file("quiz_logs.txt", ios::app);
    file << "Player: " << name << endl;
    file << "Date: " << getDateTime();
    file << "Correct: " << correct << endl;
    file << "Wrong: " << wrong << endl;
    file << "Final Score: " << score << endl;
    file << "-----------------------------\n\n";
    file.close();
}
void reviewWrongAnswers() {
    char review;
    cout << "\nDo you want to review wrong answers? (Y/N): ";
    cin >> review;
    review = toupper(review);


    char review;

    // Ask until user enters valid input
    while (true)
    {
        cout << "Do you want to review wrong answers? (Y/N): ";
        cin >> review;

        // Convert to uppercase
        review = toupper(review);

        if (review == 'Y' || review == 'N')
            break;     // valid input ? exit the loop

        // If invalid input
        cout << "Invalid choice! Please enter Y or N only.\n";

        // Clear any remaining buffer
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Now handle valid input:
    if (review == 'Y')
    {
        cout << "\n--- REVIEW WRONG ANSWERS ---\n";

        if (wrongCount == 0)
        {
            cout << "Perfect! No wrong answers.\n";
        }
        else
        {
            for (int i = 0; i < wrongCount; i++)
            {
                int idx = wrongIndices[i];
                cout << questions[idx] << endl;
                cout << "Correct Answer: "<< char('A' + correctAns[idx] - 1) << endl << endl;
            }
        }
    }

// ================= PHASE-3 FUNCTIONS =================
void saveHighScore(string name, int score) {
    ofstream file("high_scores.txt", ios::app);
    file << name << " | Score: " << score << " | Date: " << getDateTime();
    file.close();
}
void showHighScores() {
    clearScreen();
    ifstream fin("high_scores.txt");
    if (!fin) {
        red();
        cout << "No high scores available.\n";
        white();
        cout << "Press Enter to return...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear input buffer
        cin.get();
        return;
    }

    cout << "\n--- HIGH SCORES ---\n";
    string line;
    int count = 0;
    while (getline(fin, line) && count < 5) { // show top 5
        cout << line << endl;
        count++;
    }

    fin.close();
    cout << "\nPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover input
    cin.get(); // wait for Enter
}





// ================= SAVE/LOAD PROGRESS =================
void saveProgress(string playerName, int score, int correct, int wrong, int lifelinesLeft) {
    ofstream file("save_progress.txt");
    file << playerName << endl;
    file << score << endl;
    file << correct << endl;
    file << wrong << endl;
    file << lifelinesLeft << endl;
    file.close();
}

bool loadProgress(string& playerName, int& score, int& correct, int& wrong, int& lifelinesLeft) {
    ifstream file("save_progress.txt");
    if (!file) return false;
    getline(file, playerName);
    file >> score >> correct >> wrong >> lifelinesLeft;
    file.close();
    return true;
}
//===========Start Quize===================
void startQuiz() {
    clearScreen();

    // ==== Ask for player name ====
    string playerName;
    cout << "Enter your name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer
    getline(cin, playerName);
    if (playerName.empty()) playerName = "Player";

    // ==== Select Category ====
    int catChoice = 0;
    string filename;
    blue();
    cout << "\nSelect Question Category:\n"; white();
    cout << "1. Science\n2. Sports\n3. History\n4. Computer\n5. IQ / Logic\n";

    while (true) {
        cout << "Enter choice: ";
        if (cin >> catChoice && catChoice >= 1 && catChoice <= 5) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        red(); cout << "Invalid category! Enter 1-5.\n"; white();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove leftover newline

    switch (catChoice) {
    case 1: filename = "science.txt"; break;
    case 2: filename = "sports.txt"; break;
    case 3: filename = "history.txt"; break;
    case 4: filename = "computer.txt"; break;
    case 5: filename = "iq.txt"; break;
    }

    // ==== Select Difficulty ====
    clearScreen();
    int levelChoice = 0;
    blue();
    cout << "Select Difficulty Level:\n1. Easy\n2. Medium\n3. Hard\n";

    while (true) {
        cout << "Enter choice: ";
        if (cin >> levelChoice && levelChoice >= 1 && levelChoice <= 3) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        red(); cout << "Invalid difficulty! Enter 1-3.\n"; white();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    clearScreen();
    // ==== Load questions ====
    int loaded = loadQuestions(filename);
    if (loaded <= 0) {
        red(); cout << "No questions loaded. Returning to menu.\n"; white();
        cout << "Press Enter to continue..."; cin.get();
        return;
    }

    // ==== Filter questions by difficulty ====
    int filteredIndices[MAX_QUESTIONS], filteredCount = 0;
    for (int i = 0; i < totalQuestions; i++)
        if (difficulty[i] == levelChoice) filteredIndices[filteredCount++] = i;

    if (filteredCount == 0) {
        red(); cout << "No questions for this difficulty!\n"; white();
        cout << "Press Enter to continue..."; cin.get();
        return;
    }

    // ==== Shuffle questions ====
    srand((unsigned)time(nullptr));
    shuffleQuestions(filteredIndices, filteredCount);

    // ==== Initialize quiz variables ====
    int score = 0;                  // <-- declare score here
    int streak = 0, totalNegative = 0, totalBonus = 0;
    int lifelinesLeft = 4;
    wrongCount = 0;
    int totalAsked = min(filteredCount, 10); // max 10 questions

    // ==== Ask questions loop ====
    for (int i = 0; i < totalAsked; i++) {
        int idx = filteredIndices[i];
        int res = askQuestion(idx, streak, totalNegative, totalBonus);

        // Replace lifeline handling
        if (res == -1) {
            int new_i = lifeline_replace(i, totalAsked);
            i = std::max(-1, new_i - 1);
            continue;
        }

        // Record wrong answers
        if (res < 0 && wrongCount < 50) {
            wrongQuestions[wrongCount] = questions[idx];
            wrongUserAnswers[wrongCount] = "Wrong / Timeout";
            wrongCorrectAnswers[wrongCount] = string(1, char('A' + correctAns[idx] - 1));
            wrongCount++;
        }

        score += res;  // <-- now works

        // Auto-save progress
        saveProgress(playerName, score, i + 1 - wrongCount, wrongCount, lifelinesLeft);
    }

    // ==== Quiz summary ====
    yellow();
    cout << "\nQuiz Over!\n";
    cout << "Player: " << playerName << endl;
    cout << "Total Score: " << score << "/" << totalAsked * 10 << endl;
    cout << "Total Negative Points: " << totalNegative << endl;
    cout << "Total Bonus Points: " << totalBonus << endl;
    white();

    saveHighScore(playerName, score);
    saveQuizLog(playerName, score, totalAsked - wrongCount, wrongCount);

    reviewWrongAnswers();

    // ==== Play again ====
    char again;
    cout << "\nDo you want to play again? (Y/N): ";
    cin >> again; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (toupper(again) == 'Y') {
        startQuiz();
        return;
    }

    cout << "\nPress Enter to return...";
    cin.get();
}





// ================= SUGGEST QUESTION =================
void suggestQuestion() {
    clearScreen();  // Clear console

    string question, optA, optB, optC, optD, correctAns;
    int categoryChoice = 0;
    string category;

    cout << "=== Suggest a New Question ===\n";

    // ==== Select Category ====
    cout << "\nSelect Category:\n";
    cout << "1. Science\n2. Sports\n3. History\n4. Computer\n5. IQ / Logic\n";

    while (true) {
        cout << "Enter choice (1-5): ";
        if (cin >> categoryChoice && categoryChoice >= 1 && categoryChoice <= 5) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        red(); cout << "Invalid category! Enter a number 1-5.\n"; white();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover newline

    switch (categoryChoice) {
    case 1: category = "Science"; break;
    case 2: category = "Sports"; break;
    case 3: category = "History"; break;
    case 4: category = "Computer"; break;
    case 5: category = "IQ/Logic"; break;
    }

    // ==== Get the question with validation ====
    while (true) {
        cout << "Enter the question: ";
        getline(cin, question);
        if (!question.empty()) break;
        red(); cout << "Question cannot be empty! Please enter a valid question.\n"; white();
    }

    // ==== Get options with validation ====
    while (true) { cout << "Option A: "; getline(cin, optA); if (!optA.empty()) break; red(); cout << "Option A cannot be empty!\n"; white(); }
    while (true) { cout << "Option B: "; getline(cin, optB); if (!optB.empty()) break; red(); cout << "Option B cannot be empty!\n"; white(); }
    while (true) { cout << "Option C: "; getline(cin, optC); if (!optC.empty()) break; red(); cout << "Option C cannot be empty!\n"; white(); }
    while (true) { cout << "Option D: "; getline(cin, optD); if (!optD.empty()) break; red(); cout << "Option D cannot be empty!\n"; white(); }

    // ==== Get the correct answer with validation ====
    while (true) {
        cout << "Correct Answer (A-D): ";
        getline(cin, correctAns);
        if (correctAns.length() == 1) {
            char c = toupper(correctAns[0]);
            if (c >= 'A' && c <= 'D') {
                correctAns = c; // store as uppercase
                break;
            }
        }
        red(); cout << "Invalid input! Please enter A, B, C, or D.\n"; white();
    }

    // ==== Append the suggested question to the file ====
    ofstream fout("suggested_questions.txt", ios::app);
    if (!fout) {
        red(); cout << "Error: Cannot open file to save question.\n"; white();
        return;
    }

    fout << category << endl;
    fout << question << endl;
    fout << optA << endl;
    fout << optB << endl;
    fout << optC << endl;
    fout << optD << endl;
    fout << correctAns << endl;
    fout.close();

    green();
    cout << "\nThank you! Your question has been submitted under category '" << category << "' for review.\n";
    white();

    cout << "Press Enter to return to menu...";
    cin.get(); // Wait for user to press Enter
}

// ================= START MULTIPLAYER =================
void startMultiplayerQuiz() {
    clearScreen();

    // Ask category for multiplayer
    int catChoice = 0;
    string filename;
    blue();
    cout << "Select Question Category for Multiplayer:\n"; white();
    cout << "1. Science\n2. Sports\n3. History\n4. Computer\n5. IQ / Logic\n";

    while (true) {
        cout << "Enter choice (1-5): ";
        if (cin >> catChoice && catChoice >= 1 && catChoice <= 5) break;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        red(); cout << "Invalid category! Enter 1-5.\n"; white();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush newline

    switch (catChoice) {
    case 1: filename = "science.txt"; break;
    case 2: filename = "sports.txt"; break;
    case 3: filename = "history.txt"; break;
    case 4: filename = "computer.txt"; break;
    case 5: filename = "iq.txt"; break;
    }

    // Load questions
    int loaded = loadQuestions(filename);
    if (loaded <= 0) {
        red(); cout << "No questions loaded! Returning to menu.\n"; white();
        cout << "Press Enter to continue..."; cin.get();
        return;
    }

    clearScreen();

    // Get player names
    string player1, player2;
    cout << "Enter Player 1 Name: "; getline(cin, player1);
    cout << "Enter Player 2 Name: "; getline(cin, player2);

    clearScreen();

    int score1 = 0, score2 = 0;
    int streak1 = 0, streak2 = 0;
    int totalQuestionsPerPlayer = 5;

    // Prepare question indices and shuffle
    int indices[MAX_QUESTIONS];
    for (int i = 0; i < totalQuestions; i++) indices[i] = i;
    srand((unsigned)time(nullptr));
    shuffleQuestions(indices, totalQuestions);

    // Ask questions alternatively
    for (int i = 0; i < totalQuestionsPerPlayer; i++) {
        int idx1 = indices[i % totalQuestions];
        cout << "\n--- " << player1 << "'s Turn ---\n";
        while (_kbhit()) _getch(); // flush any leftover keys
        int res1 = askQuestion(idx1, streak1, score1, score1);
        if (res1 != -1) score1 += res1;

        int idx2 = indices[(i + totalQuestionsPerPlayer) % totalQuestions];
        cout << "\n--- " << player2 << "'s Turn ---\n";
        while (_kbhit()) _getch(); // flush leftover keys
        int res2 = askQuestion(idx2, streak2, score2, score2);
        if (res2 != -1) score2 += res2;
    }

    // Show results
    yellow();
    cout << "\n--- Game Over ---\n";
    cout << player1 << " Score: " << score1 << endl;
    cout << player2 << " Score: " << score2 << endl;

    if (score1 > score2) cout << player1 << " wins!\n";
    else if (score2 > score1) cout << player2 << " wins!\n";
    else cout << "It's a tie!\n";
    white();

    cout << "Press Enter to return to menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


// ================= MAIN MENU =================
int main() {
    int choice;
    while (true)
    {
        clearScreen();
        blue();
        cout << "===========================\n";
        cout << "         QUIZ GAME         \n";
        cout << "===========================\n\n"; white();

        cout << "1. Start Quiz\n2. View High Scores\n3. Suggest a New Question\n4. Multiplayer Mode\n5. Exit\n";
        cout << "Please select an option (1-5): ";

        if (!(cin >> choice)) {   // if input is not an integer
            cin.clear();  // clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            red();
            cout << "Invalid input! Please enter a number between 1-5.\n";
            white();
            cout << "Press Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // wait for user
            cin.get();
            continue; // go back to menu without blinking
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove leftover newline

        switch (choice)
        {
        case 1: startQuiz(); break;
        case 2: showHighScores(); break;
        case 3: suggestQuestion(); break;
        case 4: startMultiplayerQuiz(); break;
        case 5: clearScreen(); green(); cout << "Exiting... Goodbye!\n"; white(); return 0;
        default:
            red(); cout << "Invalid choice! Enter 1-5.\n"; white();
            cout << "Press Enter to continue...";
            cin.get();
            break;
        }
    }

    return 0;
}
