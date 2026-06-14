#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <ctime> // For time related things...
#include <algorithm>
#include <cstdlib> // For random words generator...
#include <sstream> // For converting string to int and vice versa...
#include <iomanip> // For the output formatting...
#include <fstream>
#include <iostream>
#include <cmath>
#include <cctype> // For the character methods...
#include <random>
#include "Abdullah.h"

using namespace std;

ProgrammingPractice::ProgrammingPractice(const string &username) {
    //Constructor Calling...
    initializeKeywords();
    loadChunksFromFiles();
    loadLeaderboardFromFile();
    loadHistoryFromFile();
    resetSessionData();
}

ProgrammingPractice::~ProgrammingPractice() {
    //Destructor...
}

void ProgrammingPractice::resetSessionData() {
    //Resetting current session....
    currentSession.results.clear();
    currentSession.totalTimeSpent = 0;
    currentSession.chunksCompleted = 0;
    currentSession.averageAccuracy = 0.0f;
    currentSession.sessionWpm = 0.0f;
    currentSession.totalCorrect = 0;
    currentSession.totalWrong = 0;
    currentSession.totalChars = 0;
}

void ProgrammingPractice::initializeKeywords() {
    //Using map for the keywords according to the language...
    languageKeywords["C++"] = {
        "int", "float", "double", "char", "bool", "void", "if", "else",
        "while", "for", "do", "switch", "case", "break", "continue", "return",
        "class", "struct", "public", "private", "protected", "static", "const",
        "virtual", "override", "template", "namespace", "using", "typedef",
        "new", "delete", "try", "catch", "throw", "auto", "nullptr", "cin",
        "cout", "vector", "string", "map", "set", "pair", "enum", "union"
    };

    languageKeywords["Java"] = {
        "public", "private", "protected", "static", "final", "abstract", "class",
        "interface", "extends", "implements", "package", "import", "new", "this",
        "super", "void", "int", "float", "double", "char", "boolean", "String",
        "if", "else", "switch", "case", "break", "default", "while", "for",
        "do", "return", "try", "catch", "finally", "throw", "throws", "synchronized"
    };

    languageKeywords["Python"] = {
        "def", "class", "if", "elif", "else", "for", "while", "break", "continue",
        "return", "import", "from", "as", "try", "except", "finally", "raise",
        "with", "lambda", "pass", "assert", "yield", "global", "nonlocal", "del",
        "in", "is", "and", "or", "not", "True", "False", "None", "self", "print"
    };
}

void ProgrammingPractice::loadChunksFromFiles() {
    ifstream cppFile("cpp_chunks.txt");
    if(cppFile.is_open()) {
        // Storing all chunks in a file... (through characters)
        string content((istreambuf_iterator<char>(cppFile)), istreambuf_iterator<char>());
        cppFile.close();
        vector<string> chunks = splitChunksFromText(content);
        if (!chunks.empty()) languageChunks["C++"] = chunks;
    }
    if(languageChunks["C++"].empty()) {
        languageChunks["C++"] = {
            "for(int i = 0; i < n; i++)\n{\n    cout << i;\n}",
            "int max = (a > b) ? a : b;",
            "vector<int> arr;\narr.push_back(5);"
        };
    }

    ifstream javaFile("java_chunks.txt");
    if(javaFile.is_open()) {
        string content((istreambuf_iterator<char>(javaFile)), istreambuf_iterator<char>());
        javaFile.close();
        vector<string> chunks = splitChunksFromText(content);
        if (!chunks.empty()) languageChunks["Java"] = chunks;
    }
    if(languageChunks["Java"].empty()) {
        languageChunks["Java"] = {
            "for(int i = 0; i < n; i++)\n{\n    System.out.println(i);\n}",
            "int max = (a > b) ? a : b;"
        };
    }

    ifstream pythonFile("python_chunks.txt");
    if(pythonFile.is_open()) {
        string content((istreambuf_iterator<char>(pythonFile)), istreambuf_iterator<char>());
        pythonFile.close();
        vector<string> chunks = splitChunksFromText(content);
        if (!chunks.empty()) languageChunks["Python"] = chunks;
    }
    if(languageChunks["Python"].empty()) {
        languageChunks["Python"] = {
            "for i in range(n):\n    print(i)",
            "max_val = a if a > b else b"
        };
    }
}

vector<string> ProgrammingPractice::splitChunksFromText(const string &text) {
    vector<string> chunks;
    // Reams from the string like a file...
    istringstream in(text);
    string line;
    string chunk;
    while(getline(in, line)) {
        if(line == "===CHUNK_END===") {
            if(!chunk.empty()) {
                // Checks is chunk is empty or not or chunk have \n or \r word at last...
                while(!chunk.empty() && (chunk.back() == '\n' || chunk.back() == '\r'))
                    chunk.pop_back();
                // Adding chunk to the vector...
                chunks.push_back(chunk);
                // Now deleting the current chunk string... Line 123
                chunk.clear();
            }
        } else {
            if(!chunk.empty())
                chunk += "\n";
            chunk += line;
        }
    }
    if(!chunk.empty()) {
        // Clearing buffer...
        while(!chunk.empty() && (chunk.back() == '\n' || chunk.back() == '\r')) chunk.pop_back();
        chunks.push_back(chunk);
    }
    return chunks;
}

vector<string> ProgrammingPractice::getRandomItems(const vector<string>& items, int count) {
    // Making a copy of the vector to save original order...
    vector<string> pool = items;
    // Base case...
    if((int)pool.size() <= count)
        return pool;
    shuffle(pool.begin(), pool.end(), default_random_engine(time(0)));
    // Resizing so the return vector will be according to the user...
    pool.resize(count);
    return pool;
}

string ProgrammingPractice::normalizeIndentation(const string &s) {
    // Making sure that spaces are aligned in original and typed text...
    string out;
    for(char c : s) {
        if(c == '\t')
            out += "    ";
        else
            out += c;
    }
    return out;
}

tuple<int,int,int> ProgrammingPractice::compareStrings(const string &orig_in, const string &typed_in) {
    string orig = normalizeIndentation(orig_in);
    string typed = normalizeIndentation(typed_in);

    int origLen = orig.length();
    int typedLen = typed.length();
    int correct = 0;
    int wrong = 0;
    int minLen = min(origLen, typedLen);

    for(int i = 0; i < minLen; i++) {
        if(orig[i] == typed[i])
            correct++;
        else
            wrong++;
    }

    // In case of one string is larger than the other... and abs is used for negative value...
    wrong += abs(origLen - typedLen);
    int total = max(origLen, typedLen);
    return make_tuple(correct, wrong, total);
}

float ProgrammingPractice::calculateAccuracy(int correct, int wrong, int total) {
    if(total <= 0)
        return 0.0f;
    return ((float)correct / (float)total) * 100.0f;
}

float ProgrammingPractice::calculateWPM(int correctChars, int timeSeconds) {
    if(timeSeconds <= 0)
        return 0.0f;
    const float AVERAGE_WORD_LENGTH = 5.0f;

    // Formulas for words and minutes...
    float words = (float)correctChars / AVERAGE_WORD_LENGTH;
    float minutes = (float)timeSeconds / 60.0f;
    if(minutes <= 0)
        return 0.0f;
    return words / minutes;
}

string ProgrammingPractice::getCurrentTime() {
    // time_t is a data type of time...
    time_t now = time(0);
    // tm is struct...
    tm* ltm = localtime(&now);
    ostringstream oss;
    // set fill and set w are used for padding in the time...
    oss << ltm->tm_mday << "/" << (ltm->tm_mon + 1) << "/" << (1900 + ltm->tm_year)
        << " " << ltm->tm_hour << ":" << setfill('0') << setw(2) << ltm->tm_min;
    return oss.str();
}

bool ProgrammingPractice::checkIfTimeExpired(time_t startTime, int secondsLimit) {
    // Checking if time is expired or not...
    return (time(0) - startTime) >= secondsLimit;
}

void ProgrammingPractice::saveChunkAttemptToQueue(const ChunkAttempt &attempt) {
    // Pushing attempt in deque...
    attemptHistory.push_back(attempt);
    if(attemptHistory.size() > 5)
        attemptHistory.pop_front();
}

void ProgrammingPractice::loadLeaderboardFromFile() {
    ifstream file(LEADERBOARD_FILE);
    if(!file.is_open())
        return;

    string line;
    while(getline(file, line)) {
        if(line.empty())
            continue;
        // Reading the string...
        istringstream iss(line);
        string name;
        float avgAcc, avgWpm;
        int attempts;
        if(iss >> name >> avgAcc >> avgWpm >> attempts) {
            LeaderboardEntry entry = {name, avgAcc, avgWpm, attempts};
            leaderboard.push_back(entry);
            leaderboardMap[name] = entry;
        }
    }
    file.close();
}

void ProgrammingPractice::saveLeaderboardToFile() {
    ofstream file(LEADERBOARD_FILE);
    if(!file.is_open())
        return;

    // Set float numbers exact to 2 decimal points...
    for(auto& entry : leaderboard) {
        file << entry.playerName << " " << fixed << setprecision(2) << entry.averageAccuracy
             << " " << entry.averageWpm << " " << entry.attempts << endl;
    }
    file.close();
}

void ProgrammingPractice::loadHistoryFromFile() {
    ifstream file(HISTORY_FILE);
    if(!file.is_open()) return;

    string line;
    while(getline(file, line)) {
        if(line.empty()) continue;

        // Using unsigned integers to store indexes... and npos for checking if space is existed or not...
        size_t pos1 = line.find(' ');
        if(pos1 == string::npos)
            continue;

        string playerName = line.substr(0, pos1);
        size_t pos2 = line.find(' ', pos1 + 1);
        if(pos2 == string::npos)
            continue;

        string language = line.substr(pos1 + 1, pos2 - pos1 - 1);
        // Remaining line is stored in this string...
        istringstream iss(line.substr(pos2 + 1));
        float accuracy, wpm;
        int timeSpent;

        if(iss >> accuracy >> wpm >> timeSpent) {
            ChunkAttempt attempt = {playerName, language, accuracy, wpm, timeSpent};
            attemptHistory.push_back(attempt);
            if(attemptHistory.size() > 5)
                attemptHistory.pop_front();
        }
    }
    file.close();
}

void ProgrammingPractice::saveHistoryToFile() {
    ofstream file(HISTORY_FILE);
    if(!file.is_open()) return;

    // Set precision for float numbers...
    for(const auto& attempt : attemptHistory) {
        file << attempt.playerName << " " << attempt.language << " " << fixed << setprecision(2)
             << attempt.accuracy << " " << attempt.wpm << " " << attempt.timeSpent << endl;
    }
    file.close();
}

void ProgrammingPractice::loadSessionsFromFile() {
    playerSessions.clear();
    ifstream file(SESSIONS_FILE);
    if(!file.is_open())
        return;

    string line;
    while(getline(file, line)) {
        if(line.empty())
            continue;
        istringstream iss(line);
        string name;
        float avgAcc, sessionWpm;
        int totalTime, chunksDone, totalChars;

        if(iss >> name >> avgAcc >> sessionWpm >> totalTime >> chunksDone >> totalChars) {
            if(name == playerName) {
                PracticeSessionData session;
                session.averageAccuracy = avgAcc;
                session.sessionWpm = sessionWpm;
                session.totalTimeSpent = totalTime;
                session.chunksCompleted = chunksDone;
                session.totalChars = totalChars;
                playerSessions.push_back(session);
            }
        }
    }
    file.close();
}

void ProgrammingPractice::saveSessionsToFile() {
    ofstream file(SESSIONS_FILE, ios::app);
    if(!file.is_open())
        return;

    if(currentSession.chunksCompleted > 0) {
        file << playerName << " " << fixed << setprecision(2) << currentSession.averageAccuracy
             << " " << currentSession.sessionWpm << " " << currentSession.totalTimeSpent
             << " " << currentSession.chunksCompleted << " " << currentSession.totalChars << endl;
    }
    file.close();
}


void ProgrammingPractice::displayLeaderboard() {
    if (leaderboard.empty()) {
        cout << "\n========== LEADERBOARD (Empty) ==========\n";
        return;
    }

    vector<LeaderboardEntry> sortedLeaderboard = leaderboard;
    // Using lambda function for the calculation of accuracy...
    sort(sortedLeaderboard.begin(), sortedLeaderboard.end(),
         [](const LeaderboardEntry& a, const LeaderboardEntry& b) {
             return a.averageAccuracy > b.averageAccuracy;
         });

    int displayCount = min(5, (int)sortedLeaderboard.size());

    cout << "\n========== LEADERBOARD (TOP 5 - CHUNKS ONLY) ==========\n";

    // Left aligned, and setting width of columns...
    cout << left
         << setw(20) << "Player Name"
         << setw(18) << "Avg Accuracy"
         << setw(15) << "Avg WPM"
         << setw(12) << "Attempts"
         << endl;

    cout << string(65, '-') << endl;

    for (int i = 0; i < displayCount; i++) {
        // Format accuracy and WPM as strings first to control the output
        ostringstream accStream, wpmStream;
        accStream << fixed << setprecision(2) << sortedLeaderboard[i].averageAccuracy << "%";
        wpmStream << fixed << setprecision(2) << sortedLeaderboard[i].averageWpm;

        cout << left
             << setw(20) << sortedLeaderboard[i].playerName
             << setw(18) << accStream.str()
             << setw(15) << wpmStream.str()
             << setw(12) << sortedLeaderboard[i].attempts
             << endl;
    }
}

void ProgrammingPractice::displayAttemptHistory() {
    if (attemptHistory.empty()) {
        cout << "\n========== ATTEMPT HISTORY (Empty) ==========\n";
        return;
    }

    cout << "\n========== LAST 5 CHUNK ATTEMPTS ==========\n";

    cout << left
         << setw(15) << "Player"
         << setw(15) << "Language"
         << setw(18) << "Accuracy"
         << setw(12) << "WPM"
         << endl;

    cout << string(60, '-') << endl;

    for (int i = (int)attemptHistory.size() - 1; i >= 0; i--) {
        const ChunkAttempt& att = attemptHistory[i];

        // Format accuracy and WPM as strings first
        ostringstream accStream, wpmStream;
        accStream << fixed << setprecision(2) << att.accuracy << "%";
        wpmStream << fixed << setprecision(2) << att.wpm;

        cout << left
             << setw(15) << att.playerName
             << setw(15) << att.language
             << setw(18) << accStream.str()
             << setw(12) << wpmStream.str()
             << endl;
    }
}

void ProgrammingPractice::addToLeaderboard(float accuracy, float wpm) {
    // Iterating through the leaderboard...
    auto it = leaderboardMap.find(playerName);

    if(it != leaderboardMap.end()) {
        it->second.averageAccuracy = (it->second.averageAccuracy * it->second.attempts + accuracy) / (it->second.attempts + 1);
        it->second.averageWpm = (it->second.averageWpm * it->second.attempts + wpm) / (it->second.attempts + 1);
        it->second.attempts++;

        for(auto& entry : leaderboard) {
            if(entry.playerName == playerName) {
                entry.averageAccuracy = it->second.averageAccuracy;
                entry.averageWpm = it->second.averageWpm;
                entry.attempts = it->second.attempts;
                break;
            }
        }
    } else {
        LeaderboardEntry newEntry = {playerName, accuracy, wpm, 1};
        leaderboard.push_back(newEntry);
        leaderboardMap[playerName] = newEntry;
    }

    saveLeaderboardToFile();
}

string ProgrammingPractice::getline_trim() {
    string s;
    if(!getline(cin, s))
        return string();
    // Finding first character that is not space, tab or newline...
    size_t a = s.find_first_not_of(" \t\r\n");
    if(a == string::npos)
        return string();
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int ProgrammingPractice::parseIntChoice(const string &line, int defaultValue) {
    try {
        return stoi(line);
    }
    // Catching any error...
    catch(...) {
        return defaultValue;
    }
}

void ProgrammingPractice::practiceKeywords(const string &language) {
    cout << "\n========== KEYWORDS PRACTICE MODE ==========" << endl;
    cout << "Language: " << language << " | Time Limit: 30 seconds | Keywords: 10" << endl;

    // Storing selected keywords...
    vector<string> selectedKeywords = getRandomItems(languageKeywords[language], 10);

    cout << "\nKeywords to type:" << endl;
    for(int i = 0; i < (int)selectedKeywords.size(); i++) {
        cout << (i + 1) << ". " << selectedKeywords[i] << endl;
    }

    cout << "\n30 SECOND TIMER STARTS NOW!\n" << endl;

    time_t startTime = time(0);
    int totalCorrect = 0, totalWrong = 0, totalChars = 0;

    for(int i = 0; i < 10; i++) {
        if(checkIfTimeExpired(startTime, 30)) {
            cout << "\n*** TIME EXPIRED! ***" << endl;
            break;
        }

        int timeRemaining = 30 - (int)(time(0) - startTime);
        cout << "[Time left: " << timeRemaining << "s] - Keyword #" << setfill('0') << setw(2) << (i + 1)
             << " --> (" << selectedKeywords[i] << "): ";

        string input = getline_trim();

        int matches, wrong, total;
        tie(matches, wrong, total) = compareStrings(selectedKeywords[i], input);
        totalCorrect += matches;
        totalWrong += wrong;
        totalChars += total;
    }

    float accuracy = calculateAccuracy(totalCorrect, totalWrong, totalChars);
    float wpm = calculateWPM(totalCorrect, 30);

    cout << "\n========== KEYWORDS PRACTICE RESULT ==========" << endl;
    cout << "Total Characters: " << totalChars << endl;
    cout << "Correct Characters: " << totalCorrect << endl;
    cout << "Wrong Characters: " << totalWrong << endl;
    cout << "Accuracy: " << fixed << setprecision(2) << accuracy << "%" << endl;
    cout << "WPM (Words Per Minute): " << fixed << setprecision(2) << wpm << endl;
}

SessionComparison ProgrammingPractice::buildSessionComparison() {
    SessionComparison comp;
    comp.currentAccuracy = currentSession.averageAccuracy;
    comp.currentWpm = currentSession.sessionWpm;

    // Comparing accuracy with previous session...
    comp.previousAccuracy = playerSessions.size() > 0 ? playerSessions.back().averageAccuracy : 0.0f;
    comp.previousWpm = playerSessions.size() > 0 ? playerSessions.back().sessionWpm : 0.0f;

    // Calculating total average WPM and accuracy...
    float totalAcc = 0.0f, totalWpm = 0.0f;
    for(const auto& session : playerSessions) {
        totalAcc += session.averageAccuracy;
        totalWpm += session.sessionWpm;
    }

    comp.averageAccuracy = playerSessions.size() > 0 ? totalAcc / playerSessions.size() : 0.0f;
    comp.averageWpm = playerSessions.size() > 0 ? totalWpm / playerSessions.size() : 0.0f;
    comp.accuracyImprovement = comp.currentAccuracy - comp.previousAccuracy;
    comp.wpmImprovement = comp.currentWpm - comp.previousWpm;

    return comp;
}

void ProgrammingPractice::displaySessionComparison() {
    SessionComparison comp = buildSessionComparison();

    cout << "\n========== SESSION COMPARISON ==========" << endl;
    cout << "\n--- Current Session ---" << endl;
    cout << "Accuracy: " << fixed << setprecision(2) << comp.currentAccuracy << "%" << endl;
    cout << "WPM: " << fixed << setprecision(2) << comp.currentWpm << endl;

    if(playerSessions.size() > 0) {
        cout << "\n--- Previous Session ---" << endl;
        cout << "Accuracy: " << fixed << setprecision(2) << comp.previousAccuracy << "%" << endl;
        cout << "WPM: " << fixed << setprecision(2) << comp.previousWpm << endl;

        cout << "\n--- Improvement ---" << endl;
        cout << "Accuracy Change: " << fixed << setprecision(2) << comp.accuracyImprovement << "%"
        << (comp.accuracyImprovement >= 0 ? " [UP]" : " [DOWN]") << endl;
        cout << "WPM Change: " << fixed << setprecision(2) << comp.wpmImprovement
        << (comp.wpmImprovement >= 0 ? " [UP]" : " [DOWN]") << endl;
    } else {
        cout << "\n--- Previous Session ---" << endl;
        cout << "No previous session available. This is your first session!" << endl;
    }

    if(playerSessions.size() > 0) {
        cout << "\n--- Average Statistics ---" << endl;
        cout << "Average Accuracy: " << fixed << setprecision(2) << comp.averageAccuracy << "%" << endl;
        cout << "Average WPM: " << fixed << setprecision(2) << comp.averageWpm << endl;
        cout << "Total Sessions (including current): " << (playerSessions.size() + 1) << endl;
    }
}

void ProgrammingPractice::displayChunkSessionResults() {
    if(currentSession.chunksCompleted == 0) {
        cout << "\nNo chunks completed in this session." << endl;
        return;
    }

    float sessionAccuracy = currentSession.totalChars > 0 ?
        ((float)currentSession.totalCorrect / (float)currentSession.totalChars) * 100.0f : 0.0f;

    currentSession.averageAccuracy = sessionAccuracy;
    currentSession.sessionWpm = calculateWPM(currentSession.totalCorrect, currentSession.totalTimeSpent);

    cout << "\n========== SESSION RESULTS ==========" << endl;
    cout << "Chunks Completed: " << currentSession.chunksCompleted << "/3" << endl;
    cout << "Total Characters: " << currentSession.totalChars << endl;
    cout << "Correct Characters: " << currentSession.totalCorrect << endl;
    cout << "Wrong Characters: " << currentSession.totalWrong << endl;
    cout << "Average Accuracy: " << fixed << setprecision(2) << sessionAccuracy << "%" << endl;
    cout << "Session WPM: " << fixed << setprecision(2) << currentSession.sessionWpm << endl;

    addToLeaderboard(sessionAccuracy, currentSession.sessionWpm);

    ChunkAttempt attempt = {playerName, currentLanguage, sessionAccuracy, currentSession.sessionWpm, currentSession.totalTimeSpent};
    saveChunkAttemptToQueue(attempt);
    saveHistoryToFile();

    cout << "\nWould you like to compare with previous attempts? (Y/N): ";
    string choice = getline_trim();
    if(choice == "y" || choice == "Y") {
        displaySessionComparison();
    }

    playerSessions.push_back(currentSession);
    saveSessionsToFile();
}

void ProgrammingPractice::practiceChunks(const string &language) {
    cout << "\n========== CODE CHUNKS PRACTICE ==========" << endl;
    cout << "Instructions: Type 3 code chunks. Total time: 2 minutes. Type END to finish each chunk..." << endl;

    resetSessionData();
    vector<string> selectedChunks = getRandomItems(languageChunks[language], 3);
    time_t overallStartTime = time(0);

    for(int i = 0; i < (int)selectedChunks.size(); i++) {
        if(checkIfTimeExpired(overallStartTime, 120)) {
            cout << "\n!!! OVERALL TIME EXPIRED !!!" << endl;
            break;
        }

        string originalChunk = selectedChunks[i];
        cout << "\n========== CHUNK " << (i + 1) << " ==========" << endl;
        cout << "Type this code chunk exactly:\n" << endl;
        cout << originalChunk << "\n" << endl;
        cout << "Type the chunk now (type END on a new line when done):" << endl;

        string typedChunk;
        string line;
        time_t chunkStartTime = time(0);
        bool isFirstLine = true;

        while(true) {
            if(checkIfTimeExpired(overallStartTime, 120))
                break;
            if(!getline(cin, line))
                break;
            if(line == "END")
                break;

            // Checking that if line is end or not...
            if(!isFirstLine)
                typedChunk += "\n";
            typedChunk += line;
            isFirstLine = false;
        }

        int chunkTimeSpent = max(1, (int)(time(0) - chunkStartTime));

        int matches, wrong, total;

        // Converting tuple to variables...
        tie(matches, wrong, total) = compareStrings(originalChunk, typedChunk);
        float chunkAccuracy = calculateAccuracy(matches, wrong, total);
        float chunkWpm = calculateWPM(matches, chunkTimeSpent);

        cout << "\n--- Chunk " << (i + 1) << " Result ---" << endl;
        cout << "Total Characters: " << total << " | Correct: " << matches << " | Wrong: " << wrong << endl;
        cout << "Accuracy: " << fixed << setprecision(2) << chunkAccuracy << "%" << endl;
        cout << "WPM: " << fixed << setprecision(2) << chunkWpm << endl;

        currentSession.totalCorrect += matches;
        currentSession.totalWrong += wrong;
        currentSession.totalChars += total;
        currentSession.totalTimeSpent += chunkTimeSpent;
        currentSession.chunksCompleted++;
    }

    if(currentSession.chunksCompleted > 0) {
        displayChunkSessionResults();
    }
}

void ProgrammingPractice::selectLanguage(string& selectedLanguage) {
    cout << "\n========== SELECT LANGUAGE ==========" << endl;
    cout << "1. C++" << endl;
    cout << "2. Java" << endl;
    cout << "3. Python" << endl;
    cout << "Enter your choice (1-3): ";

    int choice = parseIntChoice(getline_trim(), 1);
    switch(choice) {
        case 1: selectedLanguage = "C++"; break;
        case 2: selectedLanguage = "Java"; break;
        case 3: selectedLanguage = "Python"; break;
        default: selectedLanguage = "C++";
    }
    currentLanguage = selectedLanguage;
    cout << "Selected Language: " << selectedLanguage << endl;
}

void ProgrammingPractice::selectPracticeMode(string language) {
    cout << "\n========== MAIN MENU ==========" << endl;
    cout << "1. Keywords Practice (30 seconds)" << endl;
    cout << "2. Code Chunks Practice (2 minutes)" << endl;
    cout << "3. View Leaderboard (Local)" << endl;
    cout << "4. View Attempt History" << endl;
    cout << "5. Change Language" << endl;
    cout << "6. Back to User Menu" << endl;
    cout << "Enter your choice (1-6): ";

    int choice = parseIntChoice(getline_trim(), 6);
    switch(choice) {
        case 1:
            practiceKeywords(language);
            selectPracticeMode(language);
            break;
        case 2:
            practiceChunks(language);
            selectPracticeMode(language);
            break;
        case 3:
            displayLeaderboard();
            selectPracticeMode(language);
            break;
        case 4:
            displayAttemptHistory();
            selectPracticeMode(language);
            break;
        case 5:
            selectLanguage(language);
            selectPracticeMode(language);
            break;
        case 6:
            cout << "\nReturning to User Menu..." << endl;
            return;
        default:
            cout << "Invalid choice! Please enter a number between 1 and 6..." << endl;
            selectPracticeMode(language);
    }
}

void ProgrammingPractice::startGame(const string& username) {
    cout << "\n========== TYPING GAME - PROGRAMMING PRACTICE ==========" << endl;
    playerName = username;

    loadSessionsFromFile();

    string selectedLanguage;
    selectLanguage(selectedLanguage);
    selectPracticeMode(selectedLanguage);
}

WordChainMode::WordChainMode() {
    currentScore = 0;
    bonusScore = 0;
    sessionStartTime = time(0);
    nextRequiredChar = '\0';
    loadCountries();
}

WordChainMode::~WordChainMode() {}

void WordChainMode::loadCountries() {
    ifstream countriesFile("countries.txt");
    if(countriesFile.is_open()) {
        string country;
        while(getline(countriesFile, country)) {
            // Cleaning inputo fuser...
            string normalized = normalizeWord(country);
            if(!normalized.empty()) {
                // Adding to the valid countries...
                validCountries.push_back(normalized);
            }
        }
        countriesFile.close();
        cout << "Successfully loaded " << validCountries.size() << " countries from countries.txt" << endl;
    } else {
        cout << "\n========== ERROR ==========" << endl;
        cout << "ERROR: Cannot open 'countries.txt' file!" << endl;
        cout << "=============================" << endl;
        exit(1);
    }
}

string WordChainMode::normalizeWord(const string& word) {
    string normalized;
    for(char c : word) {
        // Checking if the character is alphabet or not...
        if(isalpha(c) || c == ' ') {
            normalized += tolower(c);
        }
    }

    // Ignoring characters other than alphabets...
    size_t start = normalized.find_first_not_of(" ");
    size_t end = normalized.find_last_not_of(" ");
    if(start != string::npos) {
        return normalized.substr(start, end - start + 1);
    }
    return normalized;
}

bool WordChainMode::isValidCountry(const string& country) {
    string normalized = normalizeWord(country);

    // Validation of country...
    if(!isChainValid(normalized)) return false;
    if(!isCountryInList(normalized)) return false;
    if(!isNewCountry(normalized)) return false;

    return true;
}

bool WordChainMode::isChainValid(const string& country) {
    string normalized = normalizeWord(country);
    if(normalized.empty())
        return false;

    if(nextRequiredChar != '\0') {
        if(tolower(normalized[0]) != nextRequiredChar) {
            cout << "Invalid! Country must start with '" << nextRequiredChar << "'." << endl;
            return false;
        }
    }

    return true;
}

bool WordChainMode::isCountryInList(const string& country) {
    string normalized = normalizeWord(country);

    for(int i = 0; i < (int)validCountries.size(); i++) {
        if(validCountries[i] == normalized) {
            return true;
        }
    }

    cout << "Invalid! '" << country << "' is not in the country list." << endl;
    return false;
}

bool WordChainMode::isNewCountry(const string& country) {
    string normalized = normalizeWord(country);

    for(int i = 0; i < (int)usedWords.size(); i++) {
        if(usedWords[i] == normalized) {
            cout << "Invalid! '" << country << "' has already been used in this chain." << endl;
            return false;
        }
    }

    return true;
}

int WordChainMode::calculateBonus(int chainLength) {
    int bonus = 0;
    if(chainLength >= 5) bonus += 10;
    if(chainLength >= 10) bonus += 25;
    if(chainLength >= 15) bonus += 50;
    return bonus;
}

int WordChainMode::calculateScore(int chainLength, float avgResponseTime) {
    int baseScore = chainLength * 10;

    int timeBonus = 0;
    if(avgResponseTime < 2.0f) timeBonus = 15;
    else if(avgResponseTime < 4.0f) timeBonus = 10;
    else if(avgResponseTime < 6.0f) timeBonus = 5;

    int chainBonus = calculateBonus(chainLength);

    return baseScore + timeBonus + chainBonus;
}

void WordChainMode::displayChainRules() {
    cout << "\n========== COUNTRY CHAIN MODE ==========" << endl;
    cout << "RULES:" << endl;
    cout << "2. Type a country that starts with the LAST CHARACTER of the previous country." << endl;
    cout << "3. Each country must exist in the country list (you can view it anytime)." << endl;
    cout << "4. Each country can only be used ONCE in the same chain." << endl;
    cout << "Press ENTER to continue..." << endl;
    getline_trim();
}

void WordChainMode::displayCurrentState() {
    cout << "\n--- Current Chain Status ---" << endl;
    cout << "Chain Length: " << chainSequence.size() << " countries" << endl;
    cout << "Current Country: '" << currentCountry << "'" << endl;
    cout << "Next country must start with: '" << nextRequiredChar << "'" << endl;
    cout << "Current Score: " << currentScore << endl;
    cout << endl;
}

void WordChainMode::displayGameOver(const ChainResult& result) {
    cout << "\n========== CHAIN ENDED ==========" << endl;
    cout << "\n--- Final Statistics ---" << endl;
    cout << "Chain Length: " << result.chainLength << " countries" << endl;
    cout << "Base Score: " << result.baseScore << " points" << endl;
    cout << "Bonus Score: " << result.bonusScore << " points" << endl;
    cout << "Total Score: " << result.totalScore << " points" << endl;
    cout << "Average Response Time: " << fixed << setprecision(2) << result.averageResponseTime << " seconds" << endl;

    cout << "\n--- Country Chain Sequence ---" << endl;
    for(int i = 0; i < (int)result.chainSequence.size(); i++) {
        cout << (i + 1) << ". " << result.chainSequence[i];
        if(i < (int)result.chainSequence.size() - 1) {
            cout << " -> ";
        }
        cout << endl;
    }
    cout << endl;
}

string WordChainMode::getline_trim() {
    string s;
    if(!getline(cin, s)) return string();
    size_t a = s.find_first_not_of(" \t\r\n");
    if(a == string::npos) return string();
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int WordChainMode::parseIntChoice(const string& line, int defaultValue) {
    try {
        return stoi(line);
    } catch(...) {
        return defaultValue;
    }
}

void WordChainMode::initializeCountryChain() {
    if(validCountries.empty()) {
        cout << "Error: Country list is empty..." << endl;
        return;
    }

    srand((unsigned int)time(0));
    int randomIndex = rand() % validCountries.size();
    currentCountry = validCountries[randomIndex];
    nextRequiredChar = tolower(currentCountry[currentCountry.length() - 1]);

    chainSequence.push_back(currentCountry);
    usedWords.push_back(currentCountry);

    if(usedWords.size() > MAX_USED_WORDS) {
        usedWords.pop_front();
    }
}

void WordChainMode::playCountryChainMode() {
    displayChainRules();

    cout << "\nWould you like to view the complete country list before playing? (y/n): ";
    string choice = getline_trim();
    if(choice == "y" || choice == "Y") {
        cout << "\n========== COMPLETE COUNTRY LIST ==========" << endl;
        cout << left << setw(25) << "Country" << endl;
        cout << string(25, '-') << endl;

        for(int i = 0; i < (int)validCountries.size(); i++) {
            cout << left << setw(25) << validCountries[i] << endl;
        }

        cout << "\nTotal countries available: " << validCountries.size() << endl;
        cout << "\nPress ENTER to start the game..." << endl;
        getline_trim();
    }

    initializeCountryChain();
    startCountryChain();
}

void WordChainMode::startCountryChain() {
    cout << "\n========== COUNTRY CHAIN IN PROGRESS ==========" << endl;
    cout << "Starting country: '" << currentCountry << "'" << endl;

    currentScore = 0;
    bonusScore = 0;
    responseTimes.clear();
    usedWords.clear();
    chainSequence.clear();

    usedWords.push_back(currentCountry);
    chainSequence.push_back(currentCountry);

    while(true) {
        displayCurrentState();

        cout << "Enter a country name (or 'quit' to end): ";
        time_t countryStartTime = time(0);
        string input = getline_trim();

        if(input == "quit" || input == "QUIT") {
            cout << "\nChain ended by player." << endl;
            break;
        }

        if(input.empty()) {
            cout << "Invalid! Please enter a country name." << endl;
            continue;
        }

        time_t countryEndTime = time(0);
        float responseTime = (float)(countryEndTime - countryStartTime);
        responseTimes.push_back(responseTime);

        if(!isValidCountry(input)) {
            cout << "Chain broken!" << endl;
            break;
        }

        string normalized = normalizeWord(input);
        chainSequence.push_back(normalized);
        usedWords.push_back(normalized);

        if(usedWords.size() > MAX_USED_WORDS) {
            usedWords.pop_front();
        }

        currentCountry = normalized;
        nextRequiredChar = tolower(currentCountry[currentCountry.length() - 1]);
    }

    float avgResponseTime = 0.0f;
    if(!responseTimes.empty()) {
        float totalTime = 0.0f;
        for(int i = 0; i < (int)responseTimes.size(); i++) {
            totalTime += responseTimes[i];
        }
        avgResponseTime = totalTime / responseTimes.size();
    }

    int chainLen = chainSequence.size() - 1;
    int baseScore = chainLen * 10;
    int bonus = calculateBonus(chainLen);
    int totalScore = baseScore + bonus;

    if(chainLen < 5) {
        totalScore = baseScore;
        bonus = 0;
    }

    ChainResult result = {
        chainLen,
        totalScore,
        baseScore,
        bonus,
        avgResponseTime,
        chainSequence
    };

    displayGameOver(result);
}