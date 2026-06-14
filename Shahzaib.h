#ifndef SHAHZAIB_MODULE_H
#define SHAHZAIB_MODULE_H

#include <vector>
#include <string>
#include <stack>
#include <queue>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct Score_Entry {
    int userId;
    string username;
    int wpm;
    float accuracy;
    string modeName;
    long long timestamp;

    Score_Entry() = default;
    Score_Entry(int u, const string& name, int w, float acc, const string& mode, long long ts)
      : userId(u), username(name), wpm(w), accuracy(acc), modeName(mode), timestamp(ts) {}
};

class LocalDBManager {
public:
    LocalDBManager(const string& filepath);
    ~LocalDBManager();

    bool addScore(const Score_Entry& s);
    vector<Score_Entry> getTopK(int K);
    vector<Score_Entry> getLastN(int N);
    vector<Score_Entry> searchByUsername(const string& username);
    void sortByWPM();
    void sortByAccuracy();

private:
    string filepath;
    
    struct BSTNode {
        Score_Entry data;
        BSTNode* left;
        BSTNode* right;
        
        BSTNode(const Score_Entry& s) : data(s), left(nullptr), right(nullptr) {}
    };
    BSTNode* leaderboardRoot;
    
    struct DLLNode {
        Score_Entry data;
        DLLNode* prev;
        DLLNode* next;
        
        DLLNode(const Score_Entry& s) : data(s), prev(nullptr), next(nullptr) {}
    };
    DLLNode* historyHead;
    DLLNode* historyTail;
    int historySize;
    static constexpr int MAX_HISTORY = 5;
    
    void insertBST(BSTNode*& node, const Score_Entry& s);
    void inorderTraversal(BSTNode* node, vector<Score_Entry>& result);
    void deleteBST(BSTNode* node);
    void addToHistory(const Score_Entry& s);
    void removeOldestHistory();
    void loadFromFile();
    void saveToFile();
};

//â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
// WEAK WORD PRACTICE CLASS
//â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
class WeakWordPractice {
public:
    WeakWordPractice(LocalDBManager* db);

    void runPractice(const string& username, int userId);
    void reportMistake(int userId, const string& word);

private:
    LocalDBManager* db;
    
    unordered_map<int, unordered_map<string, int>> userMistakeMap;
    
    struct GraphNode {
        string word;
        vector<string> recommendations;
        int difficulty;
        
        GraphNode() : difficulty(1) {}
    };
    unordered_map<string, GraphNode> recommendationGraph;
    
    void loadUserMistakes(int userId);
    void saveUserMistakes(int userId);
    vector<pair<string, int>> sortWeakWords(int userId);
    string findMostMistakenWord(int userId);
    void buildRecommendationGraph();
    vector<string> getRecommendations(const string& weakWord);
    vector<string> generatePracticeList(int userId);
};

class GeneralTest {
public:
    GeneralTest(LocalDBManager* db, WeakWordPractice* weakWordPractice = nullptr);

    GeneralTest();

    void runTest(const string& username, int userId);

private:
    LocalDBManager* db;
    WeakWordPractice* weakWordPractice;
    
    vector<string> allWords;
    stack<char> undoStack;
    queue<string> wordBuffer;
    
    void loadWords();
    void fillWordBuffer();
    int calculateWPM(int wordsTyped, int timeSeconds);
    float calculateAccuracy(const vector<string>& typed, const vector<string>& correct);
    vector<string> detectMistakes(const string& typed, const string& correct);
    void pushToUndo(char c);
    char popUndo();
};

#endif