// Member 5: George
#include "LeaderboardShared.h"
#include <QtWidgets>

#include "Leaderbord.h"
#include <fstream>
#include <iomanip>
#include <filesystem>

// ================= CORE AND FILE SAVING =================
// rank el la3eeb (1 = el a7san). lazem yekoon mawgoud. O(log n)
int getRank(Node* root, int score, int id) {
    int rank = 0;                                   // 3adad el la3eeba elly 3addeynahom w a7san menno
    while (root) {                                  // tool ma fe node
        if (id == root->id)                         // wesselnalo
            return rank + subSize(root->left) + 1;     // elly fat + elly shemalo + howa
        if (isBetter(score, id, root->score, root->id))   // howa a7san mn el node di?
            root = root->left;                      // roo7 shemal, el rank mayetghayarsh
        else {
            rank += subSize(root->left) + 1;           // 3ed el shemal wel node di
            root = root->right;                     // w roo7 yemeen
        }
    }
    return -1;                                      // mesh mawgoud
}

// el la3eeb rakam k fel tarteeb. O(log n)
Node* kthPlayer(Node* root, int k) {
    while (root) {                             // tool ma fe node
        int leftSize = subSize(root->left);       // kam wa7ed a7san fel shemal
        if (k == leftSize + 1) return root;    // el node di hya rakam k
        if (k <= leftSize)                     // rakam k gowa el shemal
            root = root->left;                 // roo7 shemal
        else {
            k -= leftSize + 1;                 // shil elly 3addeynahom mn k
            root = root->right;                // roo7 yemeen
        }
    }
    return NULL;                               // k mesh sa7
}

void freeTree(Node* root) {    // mas7 el tree kollaha mn el memory
    if (!root) return;         // mafeesh 7aga
    freeTree(root->left);      // fadi el shemal
    freeTree(root->right);     // fadi el yemeen
    delete root;               // ba3den el node nafsaha
}

// ================= FILE HANDLING =================
const char* DATA_FILE = "players.txt";

// In-order traversal writes every player (ID, score, name).
// quoted() preserves names containing spaces or quotation marks.
void writePlayers(std::ostream& out, Node* n) {
    if (!n) return;
    writePlayers(out, n->left);
    out << n->id << ' ' << n->score << ' ' << std::quoted(n->name) << '\n';
    writePlayers(out, n->right);
}

// Write a temporary file first, then replace the previous saved file.
bool saveToFile(Node* root) {
    const std::filesystem::path temp = "players.txt.tmp";
    std::ofstream out(temp, std::ios::trunc);
    if (!out) return false;
    writePlayers(out, root);
    out.close();
    std::error_code error;
    if (!out) {
        std::filesystem::remove(temp, error);
        return false;
    }
    std::filesystem::rename(temp, DATA_FILE, error);
    if (error) {
        std::filesystem::remove(temp, error);
        return false;
    }
    return true;
}

// ================= GUI =================
QLabel* createStatus(QVBoxLayout* page) {
    QLabel* status = new QLabel("Ready.");        // el rasayel
    status->setStyleSheet("background: #1e293b; border-left: 5px solid #22c55e; padding: 10px;");
    page->addWidget(status);
    return status;
}

void connectRankingActions(QObject* owner, const LeaderboardControls& controls,
                           QTableWidget* list, QLabel* status) {
    auto boxId = controls.boxId;
    auto boxName = controls.boxName;
    auto boxScore = controls.boxScore;
    auto boxNum = controls.boxNum;
    auto upd = controls.upd;
    auto rankBtn = controls.rankBtn;
    auto kth = controls.kth;
    auto top = controls.top;
    auto all = controls.all;
    // lama tedoos 3ala saf, el bayanat tetkteb fel boxes
    QObject::connect(list, &QTableWidget::cellClicked, owner, [=](int row, int) {
        boxName->setText(list->item(row, 1)->text());
        boxId->setText(list->item(row, 2)->text());
        boxScore->setText(list->item(row, 3)->text());
        });

    QObject::connect(upd, &QPushButton::clicked, owner, [=]() {        // Update: nemsa7 w nedeef tany
        int id, score;
        if (!getNumber(status, boxId, id) || !getNumber(status, boxScore, score)) return;
        int index = table.find(id);
        if (index == -1) { status->setText("Player not found."); return; }
        int oldScore = table.scores[index];
        string name = kthPlayer(root, getRank(root, oldScore, id))->name;   // e7faz el esm
        root = deleteNode(root, oldScore, id);
        root = insertNode(root, id, name, score);
        table.scores[index] = score;
        refresh(list, subSize(root));
        status->setText(saveToFile(root) ? "Score updated. Data saved."
            : "Change applied in memory, but saving failed.");
        });

    QObject::connect(rankBtn, &QPushButton::clicked, owner, [=]() {    // Rank
        int id;
        if (!getNumber(status, boxId, id)) return;
        int index = table.find(id);
        if (index == -1) { status->setText("Player not found."); return; }
        status->setText(QString("Rank: %1 of %2")
            .arg(getRank(root, table.scores[index], id)).arg(subSize(root)));
        });

    QObject::connect(kth, &QPushButton::clicked, owner, [=]() {        // K-th
        int k;
        if (!getNumber(status, boxNum, k)) return;
        Node* p = kthPlayer(root, k);
        status->setText(p ? line(k, p) : QString("Invalid k."));
        });

    QObject::connect(top, &QPushButton::clicked, owner, [=]() {        // Top N
        int n;
        if (!getNumber(status, boxNum, n)) return;
        if (n <= 0) { status->setText("Please enter a positive N."); return; }
        refresh(list, n);
        status->setText("Top players.");
        });

    QObject::connect(all, &QPushButton::clicked, owner, [=]() {        // Show All
        refresh(list, subSize(root));
        status->setText("All players.");
        });
}

Leaderbord::~Leaderbord() {   // lama el window tet2efel
    freeTree(root);           // fadi el memory
    root = NULL;
}
