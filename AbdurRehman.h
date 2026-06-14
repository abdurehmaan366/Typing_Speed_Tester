//
// Created by ASC on 12/9/2025.
//

#ifndef COMPLETE_H
#define COMPLETE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <cstdio>
#include <thread>
#include <atomic>
#include <stdexcept>
#include <iostream>

using namespace std;

// CircularLinkedList implementation
template<typename T>
class CircularLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int currentSize;
    int capacity;

public:
    CircularLinkedList(int maxSize = 20) : head(nullptr), tail(nullptr),
                                            currentSize(0), capacity(maxSize) {}

    void insert(const T& value) {
        Node* newNode = new Node(value);

        if (!head) {
            head = tail = newNode;
            head->next = head;  // circular
        } else {
            if (currentSize >= capacity) {
                // remove oldest (head)
                Node* temp = head;
                if (head == tail) {
                    head = tail = nullptr;
                } else {
                    head = head->next;
                    tail->next = head;
                }
                delete temp;
                currentSize--;
            }

            tail->next = newNode;
            tail = newNode;
            tail->next = head;  // maintain circular
        }
        currentSize++;
    }

    vector<T> toVector() const {
        vector<T> result;
        if (!head) return result;

        Node* current = head;
        do {
            result.push_back(current->data);
            current = current->next;
        } while (current != head);

        return result;
    }

    bool empty() const { return currentSize == 0; }
    int size() const { return currentSize; }
};

// StackDS implementation
template<typename T>
class StackDS {
private:
    vector<T> data;

public:
    StackDS() {}

    void push(const T& value) {
        data.push_back(value);
    }

    void pop() {
        if (!empty()) {
            data.pop_back();
        }
    }

    T& top() {
        if (empty()) throw runtime_error("Stack is empty");
        return data.back();
    }

    bool empty() const {
        return data.empty();
    }

    int size() const {
        return data.size();
    }
};

// QueueDS implementation
template<typename T>
class QueueDS {
private:
    vector<T> data;
    int frontIdx;

public:
    QueueDS() : frontIdx(0) {}

    void enqueue(const T& value) {
        data.push_back(value);
    }

    void dequeue() {
        if (!empty()) {
            frontIdx++;
        }
    }

    T& front() {
        if (empty()) throw runtime_error("Queue is empty");
        return data[frontIdx];
    }

    bool empty() const {
        return frontIdx >= data.size();
    }

    int size() const {
        return data.size() - frontIdx;
    }
};

// BSTree implementation
template<typename T>
class BSTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node* root;

    void insertHelper(Node*& node, const T& value) {
        if (!node) {
            node = new Node(value);
            return;
        }
        // compare by wpm for ScoreEntry
        if (value.wpm < node->data.wpm) {
            insertHelper(node->left, value);
        } else {
            insertHelper(node->right, value);
        }
    }

public:
    BSTree() : root(nullptr) {}

    void insert(const T& value) {
        insertHelper(root, value);
    }

    bool empty() const {
        return root == nullptr;
    }
};

// GraphDS implementation
template<typename T>
class GraphDS {
private:
    struct Node {
        T value;
        vector<T> neighbors;
    };

    vector<Node> nodes;

    int findNodeIndex(const T& value) const {
        for (int i = 0; i < nodes.size(); i++) {
            if (nodes[i].value == value) {
                return i;
            }
        }
        return -1;
    }

public:
    GraphDS() {}

    void addNode(const T& value) {
        if (findNodeIndex(value) == -1) {
            Node newNode;
            newNode.value = value;
            nodes.push_back(newNode);
        }
    }

    void addEdge(const T& from, const T& to) {
        int fromIdx = findNodeIndex(from);
        if (fromIdx != -1) {
            nodes[fromIdx].neighbors.push_back(to);
        }
    }

    bool hasEdge(const T& from, const T& to) const {
        int fromIdx = findNodeIndex(from);
        if (fromIdx == -1) return false;

        for (const T& neighbor : nodes[fromIdx].neighbors) {
            if (neighbor == to) return true;
        }
        return false;
    }
};


//
// Created by ASC on 12/10/2025.
//

enum class ModeType {
    ChallengeMode,
    FingerPractice,
};

enum class Difficulty {
    Easy,
    Medium,
    Hard
};

struct ScoreEntry {
    int userId;
    string username;
    ModeType mode;
    int wpm;
    float accuracy;
    Difficulty difficulty;
    long long timeStampMs;

    // default constructor
    ScoreEntry() : userId(0), username(""), mode(ModeType::ChallengeMode),
                   wpm(0), accuracy(0.0f), difficulty(Difficulty::Medium),
                   timeStampMs(0) {}
};




//
// Created by ASC on 12/9/2025.
//

class AbdurLocalDB {
private:
    CircularLinkedList<ScoreEntry> ChallengeHistory;
    int maxSize;

public:
    AbdurLocalDB(int maxSize = 20);

    vector<ScoreEntry> getAllAttempts() const;
    vector<ScoreEntry> getSortedByWPM(bool descending = true) const;
    vector<ScoreEntry> getUserAttempts(int userId) const;
    void saveAttempt(const ScoreEntry& entry);
};




//
// Created by ASC on 12/9/2025.
//

class ChallengeMode {
private:
    vector<string> easyLines;
    vector<string> mediumLines;
    vector<string> hardLines;

    AbdurLocalDB& dbRef;  // reference

    Difficulty currentDifficulty;
    int consecutiveGoodLines;
    int consecutiveBadLines;
    int difficultyTransitions;

    StackDS<int> liveStack;
    QueueDS<string> linesQueue;
    GraphDS<Difficulty> difficultyGraph;

    atomic<bool> timeExpired;

public:
    ChallengeMode(AbdurLocalDB& db);

    void loadLines();
    void refillLinesQueue();
    vector<string> getCurrentDifficultyLines();
    void evaluateAndAdjustDifficulty(float lineAccuracy);
    long long getCurrentTimeMs();
    string difficultyToString(Difficulty diff);
    int getTimmeLimitForLine(const string& line, Difficulty diff);

    ScoreEntry run(const string &username, int password);
};


//
// Created by ASC on 12/9/2025.
//

class FingerPractice {
private:
    unordered_map<string, vector<char>> fingerToKeys;
    unordered_map<char, int> keyMistakes;
    unordered_map<string, int> keyPairMistakes;

    AbdurLocalDB& dbRef;  // reference

    void initFingerMappings();

public:
    FingerPractice(AbdurLocalDB &db);

    vector<char> getWeakKeysForFinger(const string &fingerName, int topK) const;
    void trackKeyPairMistakes(char expected, char typed);
    void showWeaknessReport();
    long long getCurrentTimeMs();

    ScoreEntry run(const string &username, int userId);
};


//
// Created by ASC on 12/9/2025.
//

class AbdurLeaderboards {
private:
    BSTree<ScoreEntry> bstScores;
    vector<ScoreEntry> cache;

public:
    AbdurLeaderboards();

    void addScore(const ScoreEntry& entry);
    void display();
    vector<ScoreEntry> getTopN(int n);
    void rebuildFromDB(const AbdurLocalDB& db);
};



//
// Created by ASC on 12/9/2025.
//

void runAbdurModule(int userId, const string &username);



#endif