//
// Created by ASC on 12/14/2025.
//

// compile all command: g++ -std=c++17 abdur_module.cpp -o abdur_module.exe
// Run: ./abdur_module.exe

#include "AbdurRehman.h"

#include <iostream>
#include <algorithm>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <atomic>

using namespace std;

ChallengeMode::ChallengeMode(AbdurLocalDB &db)
    : dbRef(db),
      currentDifficulty(Difficulty::Medium),
      consecutiveGoodLines(0),
      consecutiveBadLines(0),
      difficultyTransitions(0),
      timeExpired(false)
{
    difficultyGraph.addNode(Difficulty::Easy);
    difficultyGraph.addNode(Difficulty::Medium);
    difficultyGraph.addNode(Difficulty::Hard);
    difficultyGraph.addEdge(Difficulty::Easy, Difficulty::Medium);
    difficultyGraph.addEdge(Difficulty::Medium, Difficulty::Easy);
    difficultyGraph.addEdge(Difficulty::Medium, Difficulty::Hard);
    difficultyGraph.addEdge(Difficulty::Hard, Difficulty::Medium);

    loadLines();
    srand(time(0));
}

void ChallengeMode::loadLines() {
    ifstream ez_fis("easy_lines.txt");
    if (ez_fis.is_open()) {
        string ez_line;
        while (getline(ez_fis, ez_line)) {
            if (!ez_line.empty()) {
                easyLines.push_back(ez_line);
            }
        }
        ez_fis.close();
    } else {
        cout << "Error opening file -> easy_lines.txt" << endl;
    }

    ifstream med_fis("medium_lines.txt");
    if (med_fis.is_open()) {
        string med_line;
        while (getline(med_fis, med_line)) {
            if (!med_line.empty()) {
                mediumLines.push_back(med_line);
            }
        }
        med_fis.close();
    } else {
        cout << "Error opening file -> medium_lines.txt" << endl;
    }

    ifstream hard_fis("hard_lines.txt");
    if (hard_fis.is_open()) {
        string hard_line;
        while (getline(hard_fis, hard_line)) {
            if (!hard_line.empty()) {
                hardLines.push_back(hard_line);
            }
        }
        hard_fis.close();
    } else {
        cout << "Error opening file -> hard_lines.txt" << endl;
    }
}

vector<string> ChallengeMode::getCurrentDifficultyLines() {
    if (currentDifficulty == Difficulty::Easy) {
        return easyLines;
    } else if (currentDifficulty == Difficulty::Medium) {
        return mediumLines;
    } else {
        return hardLines;
    }
}

void ChallengeMode::refillLinesQueue() {
    while (!linesQueue.empty()) {
        linesQueue.dequeue();
    }

    vector<string> pool = getCurrentDifficultyLines();

    if (pool.empty()) {
        cout << "Error: No lines available for current Difficulty!" << endl;
        return;
    }

    for (int i = 0; i < 5; i++) {
        int randoIndex = rand() % pool.size();
        linesQueue.enqueue(pool[randoIndex]);
    }
}

void ChallengeMode::evaluateAndAdjustDifficulty(float lineAccuracy) {
    Difficulty prevDiff = currentDifficulty;

    if (lineAccuracy >= 95.0f) {
        consecutiveGoodLines++;
        consecutiveBadLines = 0;

        if (consecutiveGoodLines >= 3) {
            if (currentDifficulty == Difficulty::Easy) {
                if (difficultyGraph.hasEdge(Difficulty::Easy, Difficulty::Medium)) {
                    currentDifficulty = Difficulty::Medium;
                    cout << "\nLEVEL UP! Difficulty ? MEDIUM\n";
                    difficultyTransitions++;
                    consecutiveGoodLines = 0;
                }
            } else if (currentDifficulty == Difficulty::Medium) {
                if (difficultyGraph.hasEdge(Difficulty::Medium, Difficulty::Hard)) {
                    currentDifficulty = Difficulty::Hard;
                    cout << "\nLEVEL UP! Difficulty ? HARD\n";
                    difficultyTransitions++;
                    consecutiveGoodLines = 0;
                }
            }
        }
    } else if (lineAccuracy < 70.0f) {
        consecutiveBadLines++;
        consecutiveGoodLines = 0;

        if (consecutiveBadLines >= 2) {
            if (currentDifficulty == Difficulty::Hard) {
                currentDifficulty = Difficulty::Medium;
                cout << "\nDifficulty Lowered! Difficulty ? MEDIUM\n";
                difficultyTransitions++;
                consecutiveBadLines = 0;
            } else if (currentDifficulty == Difficulty::Medium) {
                currentDifficulty = Difficulty::Easy;
                cout << "\nDifficulty Lowered! Difficulty ? EASY\n";
                difficultyTransitions++;
                consecutiveBadLines = 0;
            }
        }
    } else {
        consecutiveGoodLines = 0;
        consecutiveBadLines = 0;
    }

    if (currentDifficulty != prevDiff) {
        refillLinesQueue();
    }
}

long long ChallengeMode::getCurrentTimeMs() {
    auto now = chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    return chrono::duration_cast<chrono::milliseconds>(duration).count();
}

string ChallengeMode::difficultyToString(Difficulty diff) {
    if (diff == Difficulty::Easy) {
        return "EASY";
    }
    if (diff == Difficulty::Medium) {
        return "MEDIUM";
    }
    return "HARD";
}

int ChallengeMode::getTimmeLimitForLine(const string &line, Difficulty diff) {

    int baseTime;

    if (diff == Difficulty::Easy) {
        baseTime = 3;
    } else if (diff == Difficulty::Medium) {
        baseTime = 2;
    } else {
        baseTime = 1;
    }

    // calculating time limit for every lins
    int estimatedWords = (line.length() / 5) + 1;
    int timeLimit = estimatedWords * baseTime;

    if (diff == Difficulty::Easy && timeLimit < 15) {
        timeLimit = 15;
    }
    else if (diff == Difficulty::Medium && timeLimit < 10) {
        timeLimit = 10;
    }
    else if (diff == Difficulty::Hard && timeLimit < 7) {
        timeLimit = 7;
    }

    return timeLimit;
}


ScoreEntry ChallengeMode::run(const string &username, int userId) {
    cout << "=======================\n";
    cout << "|   CHALLENGE MODE    |\n";
    cout << "=======================\n";
    cout << "Starting Difficulty: " << difficultyToString(currentDifficulty) << endl;
    cout << "Type the lines as they appear!\n";
    cout << "Press ENTER after each line.\n\n";

    liveStack.push(1);
    liveStack.push(1);
    liveStack.push(1);

    int totalLines = 15;
    int lineCount = 0;
    int totalCorrectChars = 0;
    int totalChars = 0;

    long long startTime = getCurrentTimeMs();
    refillLinesQueue();

    while (lineCount < totalLines && !liveStack.empty()) {
        if (linesQueue.empty()) {
            refillLinesQueue();
        }

        string currentLine = linesQueue.front();
        linesQueue.dequeue();

        cout << "=========================================\n";
        cout << "Line " << (lineCount + 1) << "/" << totalLines << "\n";
        cout << "Difficulty: " << difficultyToString(currentDifficulty) << "\n";
        cout << "Lives: " << liveStack.size() << "\n";
        cout << "=========================================\n";

        int timeLimit = getTimmeLimitForLine(currentLine, currentDifficulty);
        cout << "Type this: " << currentLine << "\n";
        cout << "You have " << timeLimit << " seconds.\n";
        cout << "-> ";

        timeExpired = false;
        string typedLine = "";
        atomic<bool> inputReceived(false);

        thread inputThread([&typedLine, &inputReceived]() {
            getline(cin, typedLine);
            inputReceived.store(true);
        });

        auto startTimer = chrono::steady_clock::now();
        while (chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now() - startTimer).count() < timeLimit) {
            if (inputReceived.load()) {
                break;
            }
            this_thread::sleep_for(chrono::milliseconds(100));
        }

        if (!inputReceived.load()) {
            timeExpired = true;
            cout << "\n\nTIME'S UP!\n";
        }

        if (inputThread.joinable()) {
            inputThread.detach();
        }

        int mistakes = 0;
        int lineLength = currentLine.length();

        for (int i = 0; i < lineLength; i++) {
            if (i >= typedLine.length() || typedLine[i] != currentLine[i]) {
                mistakes++;
            }
        }

        if (typedLine.length() > lineLength) {
            mistakes += (typedLine.length() - lineLength);
        }

        int correctChars = lineLength - mistakes;
        if (correctChars < 0) correctChars = 0;

        float lineAccuracy = (lineLength > 0) ? ((float)correctChars / lineLength) * 100.0f : 0.0f;

        totalCorrectChars += correctChars;
        totalChars += lineLength;

        if (timeExpired) {
            if (!liveStack.empty()) {
                liveStack.pop();
                cout << "Lost a life! Remaining: " << liveStack.size() << "\n";
            }
        } else if (lineAccuracy < 70.0f) {
            if (!liveStack.empty()) {
                liveStack.pop();
                cout << "Too many mistakes! Lost a life! Remaining: " << liveStack.size() << "\n";
            }
        } else {
            cout << "Good! (" << lineAccuracy << "% accuracy)\n";
        }

        if (liveStack.empty()) {
            cout << "\nNo lives left! Challenge ended.\n";
            break;
        }

        if (!timeExpired) {
            evaluateAndAdjustDifficulty(lineAccuracy);
        }

        lineCount++;

        if (timeExpired && cin.rdbuf()->in_avail() > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    long long endTime = getCurrentTimeMs();
    double totalTimeSecs = (endTime - startTime) / 1000.0;
    double totalTimeMins = totalTimeSecs / 60.0;

    int wpm = 0;
    float accuracy = 0.0f;

    if (totalTimeMins > 0) {
        wpm = (int)((totalCorrectChars / 5.0) / totalTimeMins);
    }

    if (totalChars > 0) {
        accuracy = ((float)totalCorrectChars / totalChars) * 100.0f;
    }

    cout << "\n==============================\n";
    cout << "|  CHALLENGE MODE COMPLETE!  |\n";
    cout << "==============================\n";
    cout << "Lines completed: " << lineCount << "/" << totalLines << "\n";
    cout << "Final Difficulty: " << difficultyToString(currentDifficulty) << "\n";
    cout << "Difficulty changes: " << difficultyTransitions << "\n";
    cout << "Lives remaining: " << liveStack.size() << "\n";
    cout << "WPM: " << wpm << "\n";
    cout << "Accuracy: " << accuracy << "%\n";

    ScoreEntry entry;
    entry.userId = userId;
    entry.username = username;
    entry.mode = ModeType::ChallengeMode;
    entry.wpm = wpm;
    entry.accuracy = accuracy;
    entry.difficulty = currentDifficulty;
    entry.timeStampMs = getCurrentTimeMs();

    dbRef.saveAttempt(entry);

    currentDifficulty = Difficulty::Medium;
    consecutiveGoodLines = 0;
    consecutiveBadLines = 0;
    difficultyTransitions = 0;

    return entry;
}



//
// Created by ASC on 12/9/2025.
//

FingerPractice::FingerPractice(AbdurLocalDB &db) : dbRef(db) {
    initFingerMappings();
    srand(time(0));
}

void FingerPractice::initFingerMappings() {
    fingerToKeys.clear();

    fingerToKeys["LeftPinky"] = {'q', 'a', 'z', '1', '`'};
    fingerToKeys["LeftRing"] = {'w', 's', 'x', '2'};
    fingerToKeys["LeftMiddle"] = {'e', 'd', 'c', '3'};
    fingerToKeys["LeftIndex"] = {'r', 't', 'f', 'g', 'v', 'b', '4', '5'};

    fingerToKeys["RightIndex"] = {'y', 'u', 'h', 'j', 'n', 'm', '6', '7'};
    fingerToKeys["RightMiddle"] = {'i', 'k', ',', '8'};
    fingerToKeys["RightRing"] = {'o', 'l', '.', '9'};
    fingerToKeys["RightPinky"] = {'p', ';', '/', '0', '-', '=', '[', ']', '\''};
}

void FingerPractice::trackKeyPairMistakes(char expected, char typed) {
    string pairKey;
    pairKey += expected;
    pairKey += typed;
    keyPairMistakes[pairKey]++;
}

void FingerPractice::showWeaknessReport() {
    cout << "======================\n";
    cout << "   WEAKNESS REPORT\n";
    cout << "======================\n";

    if (!keyMistakes.empty()) {
        vector<pair<char, int>> v_keyMistakes;
        for (const auto &entry : keyMistakes) {
            v_keyMistakes.push_back(entry);
        }

        sort(v_keyMistakes.begin(), v_keyMistakes.end(),
             [](const pair<char, int> &a, const pair<char, int> &b) {
                 return a.second > b.second;
             });

        cout << "Keys you struggle with the most:\n";
        int count = 0;
        for (const auto &entry : v_keyMistakes) {
            if (count >= 3) break;
            cout << (count + 1) << ". '" << entry.first << "' (missed " << entry.second << " times)\n";
            count++;
        }
    }

    if (!keyPairMistakes.empty()) {
        vector<pair<string, int>> v_keypairMistakes;

        for (const auto &entry : keyPairMistakes) {
            v_keypairMistakes.push_back(entry);
        }

        sort(v_keypairMistakes.begin(), v_keypairMistakes.end(),
             [](const pair<string, int> &a, const pair<string, int> &b) {
                 return a.second > b.second;
             });

        cout << "Key-pairs you confuse the most:\n";
        int count = 0;
        for (const auto &entry : v_keypairMistakes) {
            if (count >= 3) break;
            char expected = entry.first[0];
            char typed = entry.first[1];
            cout << (count + 1) << ". '" << expected << "' confused with '" << typed
                 << "' (" << entry.second << " times)\n";
            count++;
        }

        cout << "\nTIP: Practice these specific key transitions!\n";
    } else {
        cout << "\nPerfect practice! No mistakes recorded yet.\n";
    }
}

long long FingerPractice::getCurrentTimeMs() {
    auto now = chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    return chrono::duration_cast<chrono::milliseconds>(duration).count();
}

ScoreEntry FingerPractice::run(const string &username, int userId) {
    cout << "=======================\n";
    cout << "|   FINGER PRACTICE   |\n";
    cout << "=======================\n";

    keyPairMistakes.clear();

    cout << "\nChoose a finger to practice:\n";
    cout << "1. Left Pinky\n";
    cout << "2. Left Ring\n";
    cout << "3. Left Middle\n";
    cout << "4. Left Index\n";
    cout << "5. Right Index\n";
    cout << "6. Right Middle\n";
    cout << "7. Right Ring\n";
    cout << "8. Right Pinky\n";
    cout << "\nEnter choice (1-8): ";

    int fingerChoice;
    cin >> fingerChoice;
    cin.ignore();

    string selectedFinger;
    if (fingerChoice == 1) selectedFinger = "LeftPinky";
    else if (fingerChoice == 2) selectedFinger = "LeftRing";
    else if (fingerChoice == 3) selectedFinger = "LeftMiddle";
    else if (fingerChoice == 4) selectedFinger = "LeftIndex";
    else if (fingerChoice == 5) selectedFinger = "RightIndex";
    else if (fingerChoice == 6) selectedFinger = "RightMiddle";
    else if (fingerChoice == 7) selectedFinger = "RightRing";
    else if (fingerChoice == 8) selectedFinger = "RightPinky";
    else {
        cout << "Invalid choice!\n";
        return ScoreEntry();
    }

    vector<char> availableKeys = fingerToKeys[selectedFinger];

    if (availableKeys.empty()) {
        cout << "Error: No keys found for this finger" << endl;
        return ScoreEntry();
    }

    int totalCharsToType = 50;
    string practiceSequence = "";

    for (int i = 0; i < totalCharsToType; i++) {
        int randomIndex = rand() % availableKeys.size();
        practiceSequence += availableKeys[randomIndex];
    }

    cout << "\n===================================\n";
    cout << "Practicing: " << selectedFinger << "\n";
    cout << "Keys: ";
    for (char key : availableKeys) {
        cout << "'" << key << "' ";
    }
    cout << "\n";
    cout << "You'll type " << totalCharsToType << " characters\n";
    cout << "Type each character and press ENTER\n";
    cout << "===================================\n";
    cout << "\nReady? Press ENTER to start...";
    cin.get();

    int correctChars = 0;
    int totalChars = 0;
    long long startTime = getCurrentTimeMs();

    for (size_t charIndex = 0; charIndex < practiceSequence.length(); charIndex++) {
        char expectedChar = practiceSequence[charIndex];

        cout << "\n[" << (charIndex + 1) << "/" << totalCharsToType << "] ";
        cout << "Type: '" << expectedChar << "'\n";
        cout << "> ";

        string input;
        getline(cin, input);
        char typedChar = (input.empty() ? ' ' : input[0]);

        totalChars++;

        if (typedChar == expectedChar) {
            correctChars++;
            cout << "Correct!\n";
        } else {
            cout << "Wrong! (Expected '" << expectedChar << "', got '" << typedChar << "')\n";
            keyMistakes[expectedChar]++;
            trackKeyPairMistakes(expectedChar, typedChar);
        }
    }

    long long endTime = getCurrentTimeMs();

    double totalTimeSecs = (endTime - startTime) / 1000.0;
    double totalTimeMins = totalTimeSecs / 60.0;

    int wpm = 0;
    float accuracy = 0.0f;

    if (totalTimeMins > 0) {
        wpm = (int)((correctChars / 5.0) / totalTimeMins);
    }
    if (totalChars > 0) {
        accuracy = ((float)correctChars / totalChars) * 100.0f;
    }

    cout << "============================\n";
    cout << "|   FINGER TEST COMPLETE!  |\n";
    cout << "============================\n";
    cout << "Finger: " << selectedFinger << "\n";
    cout << "Characters typed: " << totalChars << "\n";
    cout << "Correct: " << correctChars << "\n";
    cout << "WPM: " << wpm << "\n";
    cout << "Accuracy: " << accuracy << "%\n";

    showWeaknessReport();

    ScoreEntry entry;
    entry.userId = userId;
    entry.username = username;
    entry.mode = ModeType::FingerPractice;
    entry.wpm = wpm;
    entry.accuracy = accuracy;
    entry.difficulty = Difficulty::Medium;
    entry.timeStampMs = getCurrentTimeMs();

    dbRef.saveAttempt(entry);

    return entry;
}

vector<char> FingerPractice::getWeakKeysForFinger(const string &fingerName, int topK) const {
    vector<char> result;

    auto it = fingerToKeys.find(fingerName);
    if (it == fingerToKeys.end()) {
        return result;
    }

    vector<char> keys = it->second;

    vector<pair<char, int>> fingerMistakes;
    for (char key : keys) {
        auto mistakeIt = keyMistakes.find(key);
        if (mistakeIt != keyMistakes.end()) {
            fingerMistakes.push_back(*mistakeIt);
        }
    }

    sort(fingerMistakes.begin(), fingerMistakes.end(),
         [](const auto& a, const auto& b) {
             return a.second > b.second;
         });

    for (int i = 0; i < min(topK, (int)fingerMistakes.size()); i++) {
        result.push_back(fingerMistakes[i].first);
    }

    return result;
}


//
// Created by ASC on 12/9/2025.
//

AbdurLeaderboards::AbdurLeaderboards() {
    // BST and cache auto initialize
}

void AbdurLeaderboards::addScore(const ScoreEntry& entry) {
    bstScores.insert(entry);
    cache.push_back(entry);
}

vector<ScoreEntry> AbdurLeaderboards::getTopN(int n) {
    vector<ScoreEntry> result;

    if (cache.empty()) {
        return result;
    }

    sort(cache.begin(), cache.end(),
         [](const ScoreEntry& a, const ScoreEntry& b) {
             if (a.wpm == b.wpm) {
                 return a.accuracy > b.accuracy;
             }
             return a.wpm > b.wpm;
         });

    int count = min(n, (int)cache.size());
    for (int i = 0; i < count; i++) {
        result.push_back(cache[i]);
    }

    return result;
}

void AbdurLeaderboards::rebuildFromDB(const AbdurLocalDB& db) {
    cache.clear();

    vector<ScoreEntry> allAttempts = db.getAllAttempts();

    for (const ScoreEntry& entry : allAttempts) {
        bstScores.insert(entry);
        cache.push_back(entry);
    }

    cout << "Leaderboard rebuilt with " << cache.size() << " entries.\n";
}

void AbdurLeaderboards::display() {
    vector<ScoreEntry> topScores = getTopN(cache.size());

    if (topScores.empty()) {
        cout << "\nLeaderboard is empty. Play some games first!\n";
        return;
    }

    cout << "=============================================" << endl;
    cout << "|             LOCAL LEADERBOARD             |" << endl;
    cout << "=============================================" << endl;
    cout << "\n";
    cout << "Rank   |   Username    |   Mode    |   WPM     |   Accuracy    |   Difficulty  " << endl;
    cout << "-------+---------------+-----------+-----------+---------------+---------------" << endl;

    for (size_t i = 0; i < topScores.size(); i++) {
        const auto &entry = topScores[i];

        string rank = to_string(i + 1);
        if (i == 0) rank = "1";
        else if (i == 1) rank = "2";
        else if (i == 2) rank = "3";

        string username = entry.username;
        if (username.length() > 13) {
            username = username.substr(0, 10) + "...";
        }

        string modeName;
        if (entry.mode == ModeType::ChallengeMode) {
            modeName = "Challenge";
        } else if (entry.mode == ModeType::FingerPractice) {
            modeName = "Finger";
        } else {
            modeName = "Unknown";
        }

        string difficultyStr;
        if (entry.difficulty == Difficulty::Easy) {
            difficultyStr = "Easy";
        } else if (entry.difficulty == Difficulty::Medium) {
            difficultyStr = "Medium";
        } else {
            difficultyStr = "Hard";
        }

        printf("%-7s | %-13s | %-9s | %-9d | %13.1f%% | %-13s\n",
               rank.c_str(),
               username.c_str(),
               modeName.c_str(),
               entry.wpm,
               entry.accuracy,
               difficultyStr.c_str());
    }

    cout << endl;
}


//
// Created by ASC on 12/9/2025.
//

AbdurLocalDB::AbdurLocalDB(int maxSize) : maxSize(maxSize), ChallengeHistory(maxSize) {}

void AbdurLocalDB::saveAttempt(const ScoreEntry& entry) {
    ChallengeHistory.insert(entry);
}

vector<ScoreEntry> AbdurLocalDB::getAllAttempts() const {
    return ChallengeHistory.toVector();
}

vector<ScoreEntry> AbdurLocalDB::getSortedByWPM(bool descending) const {
    vector<ScoreEntry> result = getAllAttempts();

    sort(result.begin(), result.end(),
         [descending](const ScoreEntry& a, const ScoreEntry& b) {
             if (descending) {
                 return a.wpm > b.wpm;
             }
             return a.wpm < b.wpm;
         });

    return result;
}

vector<ScoreEntry> AbdurLocalDB::getUserAttempts(int userId) const {
    vector<ScoreEntry> allAttempts = getAllAttempts();
    vector<ScoreEntry> userAttempts;

    for (const ScoreEntry& entry : allAttempts) {
        if (entry.userId == userId) {
            userAttempts.push_back(entry);
        }
    }

    return userAttempts;
}



//
// Created by ASC on 12/9/2025.
//

void runAbdurModule(int userId, const string &username) {
    AbdurLocalDB db(20);
    ChallengeMode challenge(db);
    FingerPractice finger(db);
    AbdurLeaderboards leaderboard;

    while (true) {
        cout << "\n<=== Abdur's Module ==>\n";
        cout << "1. Challenge Mode \n";
        cout << "2. Finger Practice \n";
        cout << "3. Show Leaderboards (local) \n";
        cout << "4. Exit \n";
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        cin.ignore();

        if (choice < 1 || choice > 4) {
            cout << "Invalid choice, try again \n";
            continue;
        }

        if (choice == 1) {
            ScoreEntry result = challenge.run(username, userId);
            leaderboard.addScore(result);
        }
        else if (choice == 2) {
            ScoreEntry result = finger.run(username, userId);
            leaderboard.addScore(result);
        }
        else if (choice == 3) {
            leaderboard.display();
        }
        else {
            cout << "Exiting module...\n";
            break;
        }
    }
}