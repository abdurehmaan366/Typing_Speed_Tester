#ifndef TYPING_GAME_H
#define TYPING_GAME_H

#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <ctime>

using namespace std;

struct ChunkAttempt {
    string playerName;
    string language;
    float accuracy;
    float wpm;
    int timeSpent;
};

struct LeaderboardEntry {
    string playerName;
    float averageAccuracy;
    float averageWpm;
    int attempts;
};

struct ChunkResult {
    int totalChars;
    int correctChars;
    int wrongChars;
    float accuracy;
    float wpm;
};

struct PracticeSessionData {
    vector<ChunkResult> results;
    int totalTimeSpent;
    int chunksCompleted;
    float averageAccuracy;
    float sessionWpm;
    int totalCorrect;
    int totalWrong;
    int totalChars;
};

struct SessionComparison {
    float currentAccuracy;
    float currentWpm;
    float previousAccuracy;
    float previousWpm;
    float averageAccuracy;
    float averageWpm;
    float accuracyImprovement;
    float wpmImprovement;
};

class ProgrammingPractice {
public:
    ProgrammingPractice(const string &username);  //Constructor...
    ~ProgrammingPractice();  //Destructor...
    void startGame(const string &username);

private:
    map<string, vector<string>> languageKeywords;
    map<string, vector<string>> languageChunks;
    deque<ChunkAttempt> attemptHistory;
    unordered_map<string, LeaderboardEntry> leaderboardMap;
    vector<LeaderboardEntry> leaderboard;
    string playerName;
    string currentLanguage;
    PracticeSessionData currentSession;
    deque<PracticeSessionData> playerSessions;

    const string LEADERBOARD_FILE = "chunks_leaderboard.txt";
    const string HISTORY_FILE = "attempt_history.txt";
    const string SESSIONS_FILE = "sessions_history.txt";

    void initializeKeywords();
    void loadChunksFromFiles();
    vector<string> getRandomItems(const vector<string>& items, int count);
    tuple<int,int,int> compareStrings(const string &original, const string &typed);
    float calculateAccuracy(int correct, int wrong, int total);
    float calculateWPM(int correctChars, int timeSeconds);
    string getCurrentTime();
    bool checkIfTimeExpired(time_t startTime, int secondsLimit);
    void saveChunkAttemptToQueue(const ChunkAttempt &attempt);
    void displayLeaderboard();
    void addToLeaderboard(float accuracy, float wpm);
    void displayAttemptHistory();
    void selectLanguage(string& selectedLanguage);
    void selectPracticeMode(string language);
    string normalizeIndentation(const string &s);
    vector<string> splitChunksFromText(const string &text);
    string getline_trim();
    int parseIntChoice(const string &line, int defaultValue);
    void loadLeaderboardFromFile();
    void saveLeaderboardToFile();
    void loadHistoryFromFile();
    void saveHistoryToFile();
    void loadSessionsFromFile();
    void saveSessionsToFile();
    void practiceKeywords(const string &language);
    void practiceChunks(const string &language);
    void displayChunkSessionResults();
    void displaySessionComparison();
    void resetSessionData();
    SessionComparison buildSessionComparison();
};

struct ChainResult {
    int chainLength;
    int totalScore;
    int baseScore;
    int bonusScore;
    float averageResponseTime;
    vector<string> chainSequence;
};

class WordChainMode {
private:
    vector<string> validCountries;
    deque<string> usedWords;
    vector<string> chainSequence;
    vector<float> responseTimes;
    int currentScore;
    int bonusScore;
    time_t sessionStartTime;
    string currentCountry;
    char nextRequiredChar;
    static const int MAX_USED_WORDS = 100;

public:
    WordChainMode();
    ~WordChainMode();

    void loadCountries();
    void initializeCountryChain();
    void playCountryChainMode();
    void startCountryChain();

private:
    string normalizeWord(const string& word);
    bool isValidCountry(const string& country);
    bool isChainValid(const string& country);
    bool isCountryInList(const string& country);
    bool isNewCountry(const string& country);
    int calculateScore(int chainLength, float avgResponseTime);
    int calculateBonus(int chainLength);
    void displayChainRules();
    void displayCurrentState();
    void displayGameOver(const ChainResult& result);
    string getline_trim();
    int parseIntChoice(const string& line, int defaultValue);
};

#endif // TYPING_GAME_H