Member 4: Joudy
#include "LeaderboardShared.h"
#include <QtWidgets>

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>

using namespace std;

// ================= CORE AND FILE LOADING =================
// el la3eeba el a7san beyro7o shemal
Node* insertNode(Node* root, int id, string name, int score) {
    if (!root) return new Node(id, name, score);   // wesselna le makan fady, e3mel node

    if (isBetter(score, id, root->score, root->id))                 // el gedid a7san mn el node di?
        root->left = insertNode(root->left, id, name, score);       // ah: 7oto shemal
    else
        root->right = insertNode(root->right, id, name, score);     // la2: 7oto yemeen

    return balance(root);   // wazen wenta rage3 mn el recursion
}

Node* minNode(Node* n) {           // betgeeb a2sa node 3al shemal fel subtree
    while (n->left) n = n->left;   // emshy shemal le7ad ma ye5las
    return n;                      // raga3ha
}

Node* deleteNode(Node* root, int score, int id) {   // mas7 la3eeb mn el tree
    if (!root) return NULL;                         // mesh mawgoud

    if (id == root->id) {                           // la2enah
        if (!root->left || !root->right) {          // 3ando ebn wa7ed aw mafeesh
            Node* child = root->left ? root->left : root->right;   // el ebn el mawgoud (aw NULL)
            delete root;                            // fadi el memory
            return child;                           // el ebn yakhod makano
        }
        // 3ando etnein: nensakh el successor hena w nemsa7 el successor
        Node* s = minNode(root->right);             // successor = as8ar node fel yemeen
        root->id = s->id;                           // ensakh el ID
        root->name = s->name;                       // ensakh el esm
        root->score = s->score;                     // ensakh el score
        root->right = deleteNode(root->right, s->score, s->id);   // emsa7 el nos5a el adeema
    }
    else if (isBetter(score, id, root->score, root->id))   // el matloub a7san mn el node di?
        root->left = deleteNode(root->left, score, id);    // dawar shemal
    else
        root->right = deleteNode(root->right, score, id);  // dawar yemeen

    return balance(root);   // wazen ba3d el mas7
}

// Rebuild both data structures from the saved records.
// A missing file means a new leaderboard; invalid data is not overwritten.
bool loadFromFile(Node*& root, HashTable& table) {
    error_code error;
    bool exists = filesystem::exists(DATA_FILE, error);
    if (error) return false;
    if (!exists) return true;
    ifstream in(DATA_FILE);
    if (!in) return false;

    Node* loadedRoot = NULL;
    HashTable loadedTable;
    string record;
    while (getline(in, record)) {
        istringstream row(record);
        int id, score;
        string name;
        if (!(row >> id >> score >> quoted(name)) ||
            name.empty() || loadedTable.find(id) != -1 ||
            !(row >> ws).eof() || !loadedTable.insert(id, score)) {
            freeTree(loadedRoot);
            return false;
        }
        loadedRoot = insertNode(loadedRoot, id, name, score);
    }
    if (in.bad() || !in.eof()) {
        freeTree(loadedRoot);
        return false;
    }
    freeTree(root);
    root = loadedRoot;
    table = loadedTable;
    return true;
}

// ================= GUI =================
void refresh(QTableWidget* list, int limit) {   // yersem el table wel cards
    list->setRowCount(0);                       // fadi el table
    int rank = 0;
    fillList(list, root, rank, limit);
    cardCount->setText(QString::number(subSize(root)));   // 3adad el la3eeba
    Node* best = kthPlayer(root, 1);                      // el awel
    cardName->setText(best ? QString::fromStdString(best->name) : QString("-"));
    cardScore->setText(best ? QString::number(best->score) : QString("-"));
}

bool getNumber(QLabel* status, QLineEdit* box, int& value) {
    bool ok;
    value = box->text().toInt(&ok);
    if (!ok) status->setText("Please enter a valid number.");
    return ok;
}

void loadLeaderboard(const LeaderboardControls& controls, QTableWidget* list, QLabel* status) {
    auto add = controls.add;
    auto del = controls.del;
    auto upd = controls.upd;
    // Load saved players before the first display.
    if (loadFromFile(root, table)) {
        status->setText("Loaded " + QString::number(subSize(root)) + " players.");
    } else {
        status->setText("Could not load players.txt. Original file protected.");
        add->setEnabled(false);
        del->setEnabled(false);
        upd->setEnabled(false);
    }
    refresh(list, subSize(root));
}

void connectPlayerActions(QObject* owner, const LeaderboardControls& controls,
                          QTableWidget* list, QLabel* status) {
    auto add = controls.add;
    auto del = controls.del;
    auto boxId = controls.boxId;
    auto boxName = controls.boxName;
    auto boxScore = controls.boxScore;
    QObject::connect(add, &QPushButton::clicked, owner, [=]() {        // Add
        int id, score;
        if (!getNumber(status, boxId, id) || !getNumber(status, boxScore, score)) return;
        string name = boxName->text().trimmed().toStdString();
        if (name.empty()) { status->setText("Please enter a name."); return; }
        if (table.find(id) != -1) { status->setText("This ID already exists."); return; }
        if (!table.insert(id, score)) { status->setText("Leaderboard is full."); return; }
        root = insertNode(root, id, name, score);
        refresh(list, subSize(root));
        status->setText(saveToFile(root) ? "Player added. Data saved."
            : "Change applied in memory, but saving failed.");
        });

    QObject::connect(del, &QPushButton::clicked, owner, [=]() {        // Delete
        int id;
        if (!getNumber(status, boxId, id)) return;
        int index = table.find(id);
        if (index == -1) { status->setText("Player not found."); return; }
        root = deleteNode(root, table.scores[index], id);
        table.remove(id);
        refresh(list, subSize(root));
        status->setText(saveToFile(root) ? "Player deleted. Data saved."
            : "Change applied in memory, but saving failed.");
        });
}

   
   


