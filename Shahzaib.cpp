#include "Shahzaib.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <algorithm>
using namespace std;

// Add this after the WeakWordPractice constructor
GeneralTest::GeneralTest() {
    this->db = nullptr;
    this->weakWordPractice = nullptr;
    srand(time(0));
    loadWords();
    fillWordBuffer();
}

LocalDBManager::LocalDBManager(const string& filepath) {
    this->filepath = filepath;
    leaderboardRoot = nullptr;
    historyHead = nullptr;
    historyTail = nullptr;
    historySize = 0;
    loadFromFile();
}

LocalDBManager::~LocalDBManager() {
    saveToFile();
    deleteBST(leaderboardRoot);
    
    while (historyHead != nullptr) {
        DLLNode* temp = historyHead;
        historyHead = historyHead->next;
        delete temp;
    }
}

void LocalDBManager::saveToFile() {
    ofstream file(filepath);
    
    if (!file.is_open()) {
        cout << "ERROR: Cannot open file for saving!\n";
        return;
    }
    
    vector<Score_Entry> allScores;
    inorderTraversal(leaderboardRoot, allScores);
    
    for (const auto& s : allScores) {
        file << s.userId << " " << s.username << " " << s.wpm << " "
             << s.accuracy << " " << s.modeName << " " << s.timestamp << "\n";
    }
    
    file.close();
    cout << "Data saved successfully!\n";
}

void LocalDBManager::loadFromFile() {
    ifstream file(filepath);
    
    if (!file.is_open()) {
        cout << "No existing data file. Starting fresh.\n";
        return;
    }
    
    Score_Entry s;
    while (file >> s.userId >> s.username >> s.wpm >> s.accuracy >> s.modeName >> s.timestamp) {
        insertBST(leaderboardRoot, s);
        addToHistory(s);
    }
    
    file.close();
    cout << "Data loaded successfully!\n";
}

void LocalDBManager::insertBST(BSTNode*& node, const Score_Entry& s) {
    if (node == nullptr) {
        node = new BSTNode(s);
        return;
    }
    
    if (s.wpm < node->data.wpm) {
        insertBST(node->left, s);
    } else {
        insertBST(node->right, s);
    }
}

void LocalDBManager::inorderTraversal(BSTNode* node, vector<Score_Entry>& result) {
    if (node == nullptr) return;
    
    inorderTraversal(node->left, result);
    result.push_back(node->data);
    inorderTraversal(node->right, result);
}

void LocalDBManager::deleteBST(BSTNode* node) {
    if (node == nullptr) return;
    
    deleteBST(node->left);
    deleteBST(node->right);
    delete node;
}

void LocalDBManager::addToHistory(const Score_Entry& s) {
    DLLNode* newNode = new DLLNode(s);
    
    if (historyHead == nullptr) {
        historyHead = historyTail = newNode;
        historySize = 1;
        return;
    }
    
    historyTail->next = newNode;
    newNode->prev = historyTail;
    historyTail = newNode;
    historySize++;
    
    if (historySize > MAX_HISTORY) {
        removeOldestHistory();
    }
}

void LocalDBManager::removeOldestHistory() {
    if (historyHead == nullptr) return;
    
    DLLNode* temp = historyHead;
    historyHead = historyHead->next;
    
    if (historyHead != nullptr) {
        historyHead->prev = nullptr;
    } else {
        historyTail = nullptr;
    }
    
    delete temp;
    historySize--;
}

bool LocalDBManager::addScore(const Score_Entry& s) {
    insertBST(leaderboardRoot, s);
    addToHistory(s);
    saveToFile();
    return true;
}

vector<Score_Entry> LocalDBManager::getTopK(int K) {
    vector<Score_Entry> all;
    inorderTraversal(leaderboardRoot, all);
    
    reverse(all.begin(), all.end());
    
    if (all.size() > K) {
        all.resize(K);
    }
    
    return all;
}

vector<Score_Entry> LocalDBManager::getLastN(int N) {
    vector<Score_Entry> result;
    DLLNode* current = historyTail;
    
    int count = 0;
    while (current != nullptr && count < N) {
        result.push_back(current->data);
        current = current->prev;
        count++;
    }
    
    return result;
}

vector<Score_Entry> LocalDBManager::searchByUsername(const string& username) {
    vector<Score_Entry> results;
    vector<Score_Entry> all;
    inorderTraversal(leaderboardRoot, all);
    
    for (const auto& entry : all) {
        if (entry.username == username) {
            results.push_back(entry);
        }
    }
    
    return results;
}

void LocalDBManager::sortByWPM() {
    cout << "Data is already sorted by WPM in BST structure.\n";
}

void LocalDBManager::sortByAccuracy() {
    vector<Score_Entry> all;
    inorderTraversal(leaderboardRoot, all);
    
    for (int i = 0; i < all.size() - 1; i++) {
        for (int j = 0; j < all.size() - i - 1; j++) {
            if (all[j].accuracy > all[j + 1].accuracy) {
                swap(all[j], all[j + 1]);
            }
        }
    }
    
    cout << "Sorted by accuracy.\n";
}

//â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
// WEAK WORD PRACTICE IMPLEMENTATION
//â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•

WeakWordPractice::WeakWordPractice(LocalDBManager* db) {
    this->db = db;
    buildRecommendationGraph();
}

void WeakWordPractice::buildRecommendationGraph() {
    GraphNode node1;
    node1.word = "the";
    node1.difficulty = 1;
    node1.recommendations = {"they", "there", "their"};
    recommendationGraph["the"] = node1;
    
    GraphNode node2;
    node2.word = "and";
    node2.difficulty = 1;
    node2.recommendations = {"hand", "land", "sand"};
    recommendationGraph["and"] = node2;
    
    GraphNode node3;
    node3.word = "their";
    node3.difficulty = 1;
    node3.recommendations = {"there", "they're", "theyre"};
    recommendationGraph["their"] = node3;
    
    GraphNode node4;
    node4.word = "there";
    node4.difficulty = 1;
    node4.recommendations = {"their", "they're", "where"};
    recommendationGraph["there"] = node4;
    
    GraphNode node5;
    node5.word = "because";
    node5.difficulty = 2;
    node5.recommendations = {"became", "become", "before"};
    recommendationGraph["because"] = node5;
    
    GraphNode node6;
    node6.word = "through";
    node6.difficulty = 2;
    node6.recommendations = {"thought", "thorough", "throughout"};
    recommendationGraph["through"] = node6;
    
    GraphNode node7;
    node7.word = "would";
    node7.difficulty = 2;
    node7.recommendations = {"should", "could", "wood"};
    recommendationGraph["would"] = node7;
    
    GraphNode node8;
    node8.word = "necessary";
    node8.difficulty = 3;
    node8.recommendations = {"unnecessary", "necessarily", "necessity"};
    recommendationGraph["necessary"] = node8;
    
    GraphNode node9;
    node9.word = "different";
    node9.difficulty = 3;
    node9.recommendations = {"difference", "differently", "differential"};
    recommendationGraph["different"] = node9;
    
    cout << "Built recommendation graph with " << recommendationGraph.size() << " nodes.\n";
}

vector<string> WeakWordPractice::getRecommendations(const string& weakWord) {
    if (recommendationGraph.find(weakWord) != recommendationGraph.end()) {
        return recommendationGraph[weakWord].recommendations;
    }
    
    return {"practice", "focus", "improve"};
}

void WeakWordPractice::reportMistake(int userId, const string& word) {
    userMistakeMap[userId][word]++;
    saveUserMistakes(userId);
}

void WeakWordPractice::loadUserMistakes(int userId) {
    string filename = "weak_words_user" + to_string(userId) + ".txt";
    ifstream file(filename);
    
    if (!file.is_open()) {
        return;
    }
    
    string word;
    int count;
    while (file >> word >> count) {
        userMistakeMap[userId][word] = count;
    }
    
    file.close();
}

void WeakWordPractice::saveUserMistakes(int userId) {
    string filename = "weak_words_user" + to_string(userId) + ".txt";
    ofstream file(filename);
    
    if (!file.is_open()) {
        cerr << "ERROR: Cannot save weak words!\n";
        return;
    }
    
    for (const auto& entry : userMistakeMap[userId]) {
        file << entry.first << " " << entry.second << "\n";
    }
    
    file.close();
}

vector<pair<string, int>> WeakWordPractice::sortWeakWords(int userId) {
    vector<pair<string, int>> wordList;
    
    for (const auto& entry : userMistakeMap[userId]) {
        wordList.push_back({entry.first, entry.second});
    }
    
    for (int i = 0; i < wordList.size() - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < wordList.size(); j++) {
            if (wordList[j].second > wordList[maxIdx].second) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            swap(wordList[i], wordList[maxIdx]);
        }
    }
    
    return wordList;
}

string WeakWordPractice::findMostMistakenWord(int userId) {
    if (userMistakeMap[userId].empty()) return "";
    
    string mostMistaken;
    int maxMistakes = 0;
    
    for (const auto& entry : userMistakeMap[userId]) {
        if (entry.second > maxMistakes) {
            maxMistakes = entry.second;
            mostMistaken = entry.first;
        }
    }
    
    return mostMistaken;
}

vector<string> WeakWordPractice::generatePracticeList(int userId) {
    vector<string> practiceList;
    
    auto sortedWeakWords = sortWeakWords(userId);
    
    if (sortedWeakWords.empty()) {
        return {"the", "and", "because", "through", "their", 
                "there", "would", "necessary", "different", "important"};
    }
    
    int count = min(3, (int)sortedWeakWords.size());
    
    for (int i = 0; i < count; i++) {
        string weakWord = sortedWeakWords[i].first;
        practiceList.push_back(weakWord);
        
        vector<string> recommended = getRecommendations(weakWord);
        for (const auto& word : recommended) {
            practiceList.push_back(word);
        }
    }
    
    return practiceList;
}

void WeakWordPractice::runPractice(const string& username, int userId) {
    cout << "\n========================================\n";
    cout << "     WEAK WORD PRACTICE MODE\n";
    cout << "========================================\n";
    cout << "Player: " << username << "\n\n";
    
    loadUserMistakes(userId);
    
    if (!userMistakeMap[userId].empty()) {
        cout << "Your weak words (most mistakes first):\n";
        auto sorted = sortWeakWords(userId);
        for (int i = 0; i < min(5, (int)sorted.size()); i++) {
            cout << (i+1) << ". " << sorted[i].first 
                 << " (" << sorted[i].second << " mistakes)\n";
        }
        cout << "\n";
        
        cout << "Most mistaken word: " << findMostMistakenWord(userId) << "\n\n";
    } else {
        cout << "No weak words recorded yet.\n";
        cout << "Complete a General Test first!\n\n";
    }
    
    vector<string> practiceWords = generatePracticeList(userId);
    
    cout << "Personalized practice session (" << practiceWords.size() << " words):\n";
    cout << "These words are based on your weak words and their recommendations.\n\n";
    
    for (int i = 0; i < practiceWords.size(); i++) {
        cout << (i+1) << ". " << practiceWords[i] << "  ";
        if ((i+1) % 5 == 0) cout << "\n";
    }
    cout << "\n\n";
    
    vector<string> userTyped;
    cout << "Start typing (press ENTER after each word):\n";
    
    for (int i = 0; i < practiceWords.size(); i++) {
        cout << "Word " << (i+1) << "/" << practiceWords.size() << ": ";
        string input;
        getline(cin, input);
        userTyped.push_back(input);
    }
    
    int correct = 0;
    vector<string> newMistakes;
    
    for (int i = 0; i < practiceWords.size(); i++) {
        if (i < userTyped.size() && userTyped[i] == practiceWords[i]) {
            correct++;
        } else if (i < userTyped.size()) {
            newMistakes.push_back(practiceWords[i]);
            reportMistake(userId, practiceWords[i]);
        }
    }
    
    float accuracy = (correct * 100.0) / practiceWords.size();
    
    cout << "\n========================================\n";
    cout << "         PRACTICE RESULTS\n";
    cout << "========================================\n";
    cout << "Words practiced: " << practiceWords.size() << "\n";
    cout << "Correct: " << correct << "\n";
    cout << "Accuracy: " << accuracy << "%\n";
    
    if (!newMistakes.empty()) {
        cout << "\nNew mistakes detected:\n";
        for (const auto& word : newMistakes) {
            cout << "- " << word << "\n";
        }
        cout << "\nThese have been added to your weak word list.\n";
    } else {
        cout << "\nPerfect! No mistakes!\n";
    }
    
    if (!newMistakes.empty()) {
        cout << "\nRecommended next practice words:\n";
        auto recommended = getRecommendations(newMistakes[0]);
        for (const auto& word : recommended) {
            cout << "- " << word << "\n";
        }
    }
    
    cout << "========================================\n\n";
}

GeneralTest::GeneralTest(LocalDBManager* db, WeakWordPractice* weakWordPractice) {
    this->db = db;
    this->weakWordPractice = weakWordPractice;
    srand(time(0));
    loadWords();
    fillWordBuffer();
}

void GeneralTest::loadWords() {
    allWords = {
        "the", "be", "to", "of", "and", "a", "in", "that", "have", "it",
        "for", "not", "on", "with", "he", "as", "you", "do", "at", "this",
        "but", "his", "by", "from", "they", "we", "say", "her", "she", "or",
        "an", "will", "my", "one", "all", "would", "there", "their", "what",
        "so", "up", "out", "if", "about", "who", "get", "which", "go", "me",
        "when", "make", "can", "like", "time", "no", "just", "him", "know",
        "take", "people", "into", "year", "your", "good", "some", "could",
        "them", "see", "other", "than", "then", "now", "look", "only", "come",
        "its", "over", "think", "also", "back", "after", "use", "two", "how",
        "our", "work", "first", "well", "way", "even", "new", "want", "because",
        "any", "these", "give", "day", "most", "us", "is", "was", "are", "been"
    };
    
    cout << "Loaded " << allWords.size() << " practice words.\n";
}

void GeneralTest::fillWordBuffer() {
    while (!wordBuffer.empty()) {
        wordBuffer.pop();
    }
    
    for (int i = 0; i < 5; i++) {
        int randomIndex = rand() % allWords.size();
        wordBuffer.push(allWords[randomIndex]);
    }
}

void GeneralTest::pushToUndo(char c) {
    if (undoStack.size() >= 50) {
        return;
    }
    undoStack.push(c);
}

char GeneralTest::popUndo() {
    if (undoStack.empty()) {
        return '\0';
    }
    
    char c = undoStack.top();
    undoStack.pop();
    return c;
}

int GeneralTest::calculateWPM(int wordsTyped, int timeSeconds) {
    if (timeSeconds == 0) return 0;
    
    float timeMinutes = timeSeconds / 60.0;
    int wpm = (int)(wordsTyped / timeMinutes);
    
    return wpm;
}

float GeneralTest::calculateAccuracy(const vector<string>& typed, const vector<string>& correct) {
    string typedText = "";
    for (const auto& word : typed) {
        typedText += word;
    }
    
    string correctText = "";
    for (const auto& word : correct) {
        correctText += word;
    }
    
    if (correctText.empty()) return 0.0;
    
    int totalChars = correctText.length();
    int correctChars = 0;
    
    for (int i = 0; i < totalChars; i++) {
        if (i < typedText.length() && typedText[i] == correctText[i]) {
            correctChars++;
        }
    }
    
    float accuracy = (correctChars * 100.0) / totalChars;
    
    return accuracy;
}

vector<string> GeneralTest::detectMistakes(const string& typed, const string& correct) {
    vector<string> correctWords;
    stringstream ss(correct);
    string word;
    
    while (ss >> word) {
        string cleanWord = "";
        for (char c : word) {
            if (isalpha(c)) {
                cleanWord += c;
            }
        }
        if (!cleanWord.empty()) {
            correctWords.push_back(cleanWord);
        }
    }
    
    vector<string> typedWords;
    stringstream ss2(typed);
    while (ss2 >> word) {
        string cleanWord = "";
        for (char c : word) {
            if (isalpha(c)) {
                cleanWord += c;
            }
        }
        if (!cleanWord.empty()) {
            typedWords.push_back(cleanWord);
        }
    }
    
    vector<string> mistakes;
    for (int i = 0; i < correctWords.size(); i++) {
        if (i >= typedWords.size() || typedWords[i] != correctWords[i]) {
            mistakes.push_back(correctWords[i]);
        }
    }
    
    return mistakes;
}

void GeneralTest::runTest(const string& username, int userId) {
    cout << "\n========================================\n";
    cout << "       GENERAL TYPING TEST\n";
    cout << "========================================\n";
    cout << "Player: " << username << "\n";
    cout << "Instructions:\n";
    cout << "- Type the paragraph shown below\n";
    cout << "- Type everything in one go\n";
    cout << "- Press ENTER when done\n";
    cout << "========================================\n\n";
    
    string paragraph = "";
    string punctuation[] = {".", ",", "!", "?"};
    
    fillWordBuffer();
    
    int wordCount = 20 + (rand() % 11);
    
    for (int i = 0; i < wordCount; i++) {
        if (!wordBuffer.empty()) {
            string word = wordBuffer.front();
            wordBuffer.pop();
            
            paragraph += word;
            
            if ((i + 1) % (5 + rand() % 4) == 0 && i < wordCount - 1) {
                paragraph += punctuation[rand() % 4];
                paragraph += " ";
            } else if (i < wordCount - 1) {
                paragraph += " ";
            }
            
            int randomIndex = rand() % allWords.size();
            wordBuffer.push(allWords[randomIndex]);
        }
    }
    
    if (!paragraph.empty() && paragraph.back() != '.' && paragraph.back() != '!' && paragraph.back() != '?') {
        paragraph += ".";
    }
    
    cout << "Type this paragraph:\n";
    cout << string(43, '-') << "\n";
    cout << paragraph << "\n";
    cout << string(43, '-') << "\n\n";
    
    auto startTime = chrono::high_resolution_clock::now();
    
    vector<string> userTyped;
    cout << "Start typing: ";
    
    string input;
    getline(cin, input);
    
    userTyped.push_back(input);
    
    for (char c : input) {
        pushToUndo(c);
    }
    
    auto endTime = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::seconds>(endTime - startTime);
    int timeSeconds = duration.count();
    
    vector<string> mistakes = detectMistakes(input, paragraph);
    
    if (weakWordPractice != nullptr && !mistakes.empty()) {
        cout << "\nDetected " << mistakes.size() << " mistakes. Reporting to practice system...\n";
        for (const auto& mistake : mistakes) {
            weakWordPractice->reportMistake(userId, mistake);
        }
    }
    
    int wordsTyped = 1;
    for (char c : input) {
        if (c == ' ') wordsTyped++;
    }
    
    vector<string> paragraphWords;
    paragraphWords.push_back(paragraph);
    
    int wpm = calculateWPM(wordsTyped, timeSeconds);
    float accuracy = calculateAccuracy(userTyped, paragraphWords);
    
    cout << "\n========================================\n";
    cout << "           TEST RESULTS\n";
    cout << "========================================\n";
    cout << "Time taken: " << timeSeconds << " seconds\n";
    cout << "Words typed: " << wordsTyped << "\n";
    cout << "WPM: " << wpm << "\n";
    cout << "Accuracy: " << accuracy << "%\n";
    cout << "========================================\n\n";
    
    long long timestamp = chrono::system_clock::now().time_since_epoch().count();
    Score_Entry score(userId, username, wpm, accuracy, "GeneralTest", timestamp);
    
    if (db->addScore(score)) {
        cout << "Score saved to leaderboard!\n";
    } else {
        cout << "Failed to save score.\n";
    }
    
    cout << "\n--- TOP 5 LEADERBOARD ---\n";
    auto topScores = db->getTopK(5);
    for (int i = 0; i < topScores.size(); i++) {
        cout << (i + 1) << ". " << topScores[i].username 
             << " - " << topScores[i].wpm << " WPM "
             << "(" << topScores[i].accuracy << "%)\n";
    }
    cout << "\n";
}