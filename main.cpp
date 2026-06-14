#include <iostream>
#include <fstream>
#include <string>

#include "Abdullah.h"
#include "AbdurRehman.h"
#include "Shahzaib.h"

using namespace std;

// --------- Function Prototypes ---------
void mainMenu();
void loginMenu();
void userMenu(const string &username, int password);
void gameModesMenu(const string &username, int password);
void adminMenu();
void instructionsMenu();
void leaderboardMenu();
bool validateUser(const string& username, int password);
void createNewAccount(const string &username, int password);

// Global pointers for database and game objects
LocalDBManager* db_ptr = nullptr;
WeakWordPractice* weak_word_practice_ptr = nullptr;
GeneralTest* general_test_ptr = nullptr;
AbdurLocalDB* abdur_db_ptr = nullptr;
ChallengeMode* challenge_mode_ptr = nullptr;
FingerPractice* finger_practice_ptr = nullptr;

// --------- MAIN ---------
int main() {
    // Initialize database systems
    db_ptr = new LocalDBManager("chunk_practice_leaderboard.txt");
    weak_word_practice_ptr = new WeakWordPractice(db_ptr);
    general_test_ptr = new GeneralTest(db_ptr, weak_word_practice_ptr);
    abdur_db_ptr = new AbdurLocalDB(20);
    challenge_mode_ptr = new ChallengeMode(*abdur_db_ptr);
    finger_practice_ptr = new FingerPractice(*abdur_db_ptr);

    mainMenu();

    // Cleanup
    delete finger_practice_ptr;
    delete challenge_mode_ptr;
    delete abdur_db_ptr;
    delete general_test_ptr;
    delete weak_word_practice_ptr;
    delete db_ptr;

    return 0;
}

// --------- MAIN MENU ---------
void mainMenu() {
    int choice;

    do {
        cout << "\n===== MAIN MENU =====" << endl;
        cout << "1. USER" << endl;
        cout << "2. ADMIN" << endl;
        cout << "3. SHOW LEADERBOARD" << endl;
        cout << "4. INSTRUCTIONS" << endl;
        cout << "5. EXIT" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // INPUT VALIDATION
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number (1-5)." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                loginMenu();
                break;
            case 2:
                adminMenu();
                break;
            case 3:
                leaderboardMenu();
                break;
            case 4:
                instructionsMenu();
                break;
            case 5:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 5." << endl;
        }
    } while (choice != 5);
}

// --------- LOGIN MENU ---------
void loginMenu() {
    string username;
    int password;
    int choice;

    do {
        cout << "\n===== USER LOGIN =====" << endl;
        cout << "1. LOGIN" << endl;
        cout << "2. CREATE ACCOUNT" << endl;
        cout << "3. BACK" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // INPUT VALIDATION
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number (1-3)." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter username (no spaces): ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                cin.ignore();

                if (validateUser(username, password)) {
                    cout << "Login successful! Welcome, " << username << "!" << endl;
                    userMenu(username, password);
                    return;
                } else {
                    cout << "Invalid username or password!" << endl;
                }
                break;
            case 2:
                cout << "Enter new username (no spaces): ";
                cin >> username;
                cout << "Enter new password: ";
                cin >> password;
                cin.ignore();
                createNewAccount(username, password);
                cout << "Account created successfully! You can now login." << endl;
                break;
            case 3:
                return;
            default:
                cout << "Invalid choice! Please enter 1, 2, or 3." << endl;
        }
    } while (choice != 3);
}

// --------- USER MENU ---------
void userMenu(const string &username, int password) {
    int choice;

    do {
        cout << "\n===== USER HOME =====" << endl;
        cout << "1. GENERAL TEST (Leaderboard Applied)" << endl;
        cout << "2. GAME MODES" << endl;
        cout << "3. HISTORY OF USER (LAST 10 ATTEMPTS)" << endl;
        cout << "4. LOGOUT" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // INPUT VALIDATION
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number (1-4)." << endl;
            continue;
        }
        cin.ignore();

        switch (choice) {
            case 1:
                general_test_ptr->runTest(username, password);
                break;
            case 2:
                gameModesMenu(username, password);
                break;
            case 3:
                {
                    cout << "\n===== USER HISTORY (LAST 10 ATTEMPTS) =====" << endl;
                    vector<Score_Entry> history = db_ptr->getLastN(10);

                    if (history.empty()) {
                        cout << "No history available yet." << endl;
                    } else {
                        cout << "\nLast " << history.size() << " attempts:" << endl;
                        for (int i = history.size() - 1; i >= 0; i--) {
                            cout << (history.size() - i) << ". "
                                 << history[i].username << " - "
                                 << history[i].wpm << " WPM ("
                                 << history[i].accuracy << "%) - "
                                 << history[i].modeName << endl;
                        }
                    }
                }
                break;
            case 4:
                cout << "Logged out successfully!" << endl;
                return;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 4." << endl;
        }
    } while (choice != 4);
}

// --------- GAME MODES MENU ---------
void gameModesMenu(const string &username, int password) {
    int choice;

    do {
        cout << "\n===== GAME MODES =====" << endl;
        cout << "1. CHALLENGE MODE" << endl;
        cout << "2. FINGER PRACTICE" << endl;
        cout << "3. WEAK WORD PRACTICE" << endl;
        cout << "4. PROGRAMMING PRACTICE" << endl;
        cout << "5. WORDS CHAIN" << endl;
        cout << "6. BACK" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // INPUT VALIDATION
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number (1-6)." << endl;
            continue;
        }
        cin.ignore();

        switch (choice) {
            case 1:
                challenge_mode_ptr->run(username, password);
                break;
            case 2:
                finger_practice_ptr->run(username, password);
                break;
            case 3:
                weak_word_practice_ptr->runPractice(username, password);
                break;
            case 4:
                {
                    ProgrammingPractice prog_practice(username);
                    prog_practice.startGame(username);
                }
                break;
            case 5:
                {
                    WordChainMode word_chain;
                    word_chain.playCountryChainMode();
                }
                break;
            case 6:
                return;
            default:
                cout << "Invalid mode! Please enter a number between 1 and 6." << endl;
        }
    } while (choice != 6);
}

// --------- ADMIN MENU ---------
void adminMenu() {
    int choice;

    do {
        cout << "\n===== ADMIN MENU =====" << endl;
        cout << "1. MANAGE USERS" << endl;
        cout << "2. RESET LEADERBOARD" << endl;
        cout << "3. SHOW ANALYTICS OF A SPECIFIC USER" << endl;
        cout << "4. BACK" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // INPUT VALIDATION
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter a number (1-4)." << endl;
            continue;
        }
        cin.ignore();

        switch (choice) {
            case 1:
                {
                    cout << "\n===== VIEW ALL USERS =====" << endl;
                    ifstream file("users.txt");
                    if (file.is_open()) {
                        cout << "\nRegistered Users:" << endl;
                        string username;
                        int password;
                        int count = 1;
                        while (file >> username >> password) {
                            cout << count++ << ". " << username << endl;
                        }
                        file.close();
                    } else {
                        cout << "No users found." << endl;
                    }
                }
                break;
            case 2:
                {
                    cout << "Are you sure you want to reset the leaderboard? (y/n): ";
                    char confirm;
                    cin >> confirm;
                    cin.ignore();
                    if (confirm == 'y' || confirm == 'Y') {
                        ofstream file("chunk_practice_leaderboard.txt", ios::trunc);
                        file.close();
                        cout << "Leaderboard reset successfully!" << endl;

                        // Reinitialize database
                        delete general_test_ptr;
                        delete weak_word_practice_ptr;
                        delete db_ptr;

                        db_ptr = new LocalDBManager("chunk_practice_leaderboard.txt");
                        weak_word_practice_ptr = new WeakWordPractice(db_ptr);
                        general_test_ptr = new GeneralTest(db_ptr, weak_word_practice_ptr);
                    } else {
                        cout << "Reset cancelled." << endl;
                    }
                }
                break;
            case 3:
                {
                    cout << "Enter username to view analytics: ";
                    string username;
                    getline(cin, username);

                    vector<Score_Entry> userScores = db_ptr->searchByUsername(username);

                    if (userScores.empty()) {
                        cout << "No data found for user: " << username << endl;
                    } else {
                        cout << "\n===== ANALYTICS FOR " << username << " =====" << endl;
                        cout << "Total attempts: " << userScores.size() << endl;

                        int totalWpm = 0;
                        float totalAccuracy = 0.0f;
                        for (const auto& entry : userScores) {
                            totalWpm += entry.wpm;
                            totalAccuracy += entry.accuracy;
                        }

                        cout << "Average WPM: " << (totalWpm / userScores.size()) << endl;
                        cout << "Average Accuracy: " << (totalAccuracy / userScores.size()) << "%" << endl;

                        cout << "\nRecent attempts:" << endl;
                        for (int i = 0; i < min(5, (int)userScores.size()); i++) {
                            cout << (i+1) << ". " << userScores[i].wpm << " WPM ("
                                 << userScores[i].accuracy << "%) - "
                                 << userScores[i].modeName << endl;
                        }
                    }
                }
                break;
            case 4:
                return;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 5." << endl;
        }
    } while (choice != 5);
}

// --------- LEADERBOARD ---------
void leaderboardMenu() {
    cout << "\n===== LEADERBOARD =====" << endl;

    vector<Score_Entry> topScores = db_ptr->getTopK(10);

    if (topScores.empty()) {
        cout << "Leaderboard is empty. Play some games first!" << endl;
    } else {
        cout << "\nTop 10 Players:" << endl;
        cout << "Rank | Username      | WPM  | Accuracy | Mode" << endl;
        cout << "-----+---------------+------+----------+---------------" << endl;

        for (int i = 0; i < topScores.size(); i++) {
            printf("%-4d | %-13s | %-4d | %7.1f%% | %-13s\n",
                   (i + 1),
                   topScores[i].username.c_str(),
                   topScores[i].wpm,
                   topScores[i].accuracy,
                   topScores[i].modeName.c_str());
        }
    }
}

// --------- INSTRUCTIONS ---------
void instructionsMenu() {
    cout << "\n===== INSTRUCTIONS =====" << endl;
    cout << "\n--- GENERAL TEST ---" << endl;
    cout << "- Type a randomly generated paragraph as quickly and accurately as possible" << endl;
    cout << "- Your score is saved to the leaderboard" << endl;
    cout << "- Mistakes are tracked for weak word practice" << endl;

    cout << "\n--- CHALLENGE MODE ---" << endl;
    cout << "- Type lines with increasing difficulty" << endl;
    cout << "- Start with 3 lives" << endl;
    cout << "- High accuracy (95%+) for 3 lines increases difficulty" << endl;
    cout << "- Low accuracy (<70%) for 2 lines decreases difficulty" << endl;
    cout << "- Time limits vary by difficulty" << endl;

    cout << "\n--- FINGER PRACTICE ---" << endl;
    cout << "- Practice specific fingers" << endl;
    cout << "- Type 50 characters assigned to the selected finger" << endl;
    cout << "- Track your weak keys and key-pair confusions" << endl;

    cout << "\n--- WEAK WORD PRACTICE ---" << endl;
    cout << "- Practice words you frequently mistype" << endl;
    cout << "- Get personalized recommendations based on mistakes" << endl;
    cout << "- Complete General Test first to build your weak word list" << endl;

    cout << "\n--- PROGRAMMING PRACTICE ---" << endl;
    cout << "- Practice typing keywords and code chunks" << endl;
    cout << "- Choose from C++, Java, or Python" << endl;
    cout << "- Keywords Practice: 30 seconds, 10 keywords" << endl;
    cout << "- Code Chunks: 2 minutes, 3 code chunks" << endl;

    cout << "\n--- WORDS CHAIN ---" << endl;
    cout << "- Chain country names together" << endl;
    cout << "- Each country must start with the last letter of the previous country" << endl;
    cout << "- Cannot repeat countries" << endl;
    cout << "- Score based on chain length and speed" << endl;

    cout << "\nPress ENTER to continue...";
    cin.ignore();
    cin.get();
}

// --------- VALIDATE USER ---------
bool validateUser(const string &username, int password) {
    ifstream file("users.txt");

    if (!file.is_open()) {
        ofstream newFile("users.txt");
        newFile.close();
        return false;
    }

    string fileUsername;
    int filePassword;

    while (file >> fileUsername >> filePassword) {
        if (fileUsername == username && filePassword == password) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// --------- CREATE NEW ACCOUNT ---------
void createNewAccount(const string &username, int password) {
    ifstream checkFile("users.txt");
    if (checkFile.is_open()) {
        string existingUsername;
        int existingPassword;
        while (checkFile >> existingUsername >> existingPassword) {
            if (existingUsername == username) {
                cout << "Error: Username already exists!" << endl;
                checkFile.close();
                return;
            }
        }
        checkFile.close();
    }

    ofstream file("users.txt", ios::app);

    if (!file.is_open()) {
        cout << "Error: Unable to open users file!" << endl;
        return;
    }

    file << username << " " << password << endl;
    file.close();
}


// Compile command: g++ -std=c++17 main.cpp Shahzaib.cpp AbdurRehman.cpp Abdullah.cpp -o main.exe
// Run command: ./main.exe