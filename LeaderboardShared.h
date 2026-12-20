#pragma once
// Shared declarations for the five member implementation files.
#include <string>
#include <iosfwd>
#include <cstddef>

using std::string;

class QObject;
class QString;
class QIcon;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;
class QHBoxLayout;
class QVBoxLayout;

struct Node {
    int id;
    string name;
    int score;
    int height;
    int size;
    Node* left, * right;
    Node(int i, string n, int s);
};

inline constexpr int CAPACITY = 1009;
enum State { EMPTY, USED, DELETED };

struct HashTable {
    int ids[CAPACITY] = {}, scores[CAPACITY] = {};
    State state[CAPACITY];
    HashTable();
    int hashValue(int id);
    int find(int id);
    bool insert(int id, int score);
    void remove(int id);
};

extern Node* root;
extern HashTable table;
extern QLabel* cardCount, * cardName, * cardScore;
extern const char* DATA_FILE;

struct LeaderboardControls {
    QLineEdit* boxId;
    QLineEdit* boxName;
    QLineEdit* boxScore;
    QLineEdit* boxNum;
    QPushButton* add;
    QPushButton* del;
    QPushButton* upd;
    QPushButton* rankBtn;
    QPushButton* kth;
    QPushButton* top;
    QPushButton* all;
};

// Member 1: Yasmin
QString line(int rank, Node* p);
QIcon medal(int rank);

// Member 2: Jana
int maxOf(int a, int b);
int height(Node* n);
int subSize(Node* n);
void update(Node* n);
void setCell(QTableWidget* table_, int row, int column, const QString& text);
QLabel* makeCard(QHBoxLayout* row, const QString& title, const QString& colors);
LeaderboardControls createCardsAndControls(QVBoxLayout* page, QHBoxLayout* body);

// Member 3: Loai
bool isBetter(int scoreA, int idA, int scoreB, int idB);
Node* rotateRight(Node* y);
Node* rotateLeft(Node* x);
Node* balance(Node* n);
void fillList(QTableWidget* list, Node* n, int& rank, int limit);
QTableWidget* createLeaderboardTable(QHBoxLayout* body, QVBoxLayout* page);

// Member 4: Joudy
Node* insertNode(Node* root, int id, string name, int score);
Node* minNode(Node* n);
Node* deleteNode(Node* root, int score, int id);
bool loadFromFile(Node*& root, HashTable& table);
void refresh(QTableWidget* list, int limit);
bool getNumber(QLabel* status, QLineEdit* box, int& value);
void loadLeaderboard(const LeaderboardControls& controls, QTableWidget* list, QLabel* status);
void connectPlayerActions(QObject* owner, const LeaderboardControls& controls,
                          QTableWidget* list, QLabel* status);

// Member 5: George
int getRank(Node* root, int score, int id);
Node* kthPlayer(Node* root, int k);
void freeTree(Node* root);
void writePlayers(std::ostream& out, Node* n);
bool saveToFile(Node* root);
QLabel* createStatus(QVBoxLayout* page);
void connectRankingActions(QObject* owner, const LeaderboardControls& controls,
                           QTableWidget* list, QLabel* status);
