// Member 3: Loai
#include "LeaderboardShared.h"
#include <QtWidgets>

// ================= CORE =================
// true law la3eeb A tarteebo a3la mn B
// (el score el akbar el awel, w law mosawyeen el ID el as8ar)
bool isBetter(int scoreA, int idA, int scoreB, int idB) {
    if (scoreA != scoreB) return scoreA > scoreB;   // law el score mokhtalef, el akbar a7san
    return idA < idB;                               // law nafs el score, el ID el as8ar a7san
}

Node* rotateRight(Node* y) {   // laffa yemeen: lama el shemal yeb2a te2eel
    Node* x = y->left;         // x hwa el ebn el shemal
    y->left = x->right;        // ebn x el yemeen yetna2al shemal y
    x->right = y;              // y tenzel yemeen x
    update(y);                 // 7adeth y el awel 3ashan ba2et ta7t
    update(x);                 // ba3den 7adeth x
    return x;                  // x ba2a el root el gedid
}

Node* rotateLeft(Node* x) {    // laffa shemal: lama el yemeen yeb2a te2eel
    Node* y = x->right;        // y hwa el ebn el yemeen
    x->right = y->left;        // ebn y el shemal yetna2al yemeen x
    y->left = x;               // x tenzel shemal y
    update(x);                 // 7adeth x el awel
    update(y);                 // ba3den y
    return y;                  // y ba2a el root el gedid
}

Node* balance(Node* n) {       // bet-wazen el node law el AVL etkharab
    update(n);                 // 7adeth el height wel size
    int diff = height(n->left) - height(n->right);   // balance factor

    if (diff > 1) {                                  // el shemal atwal be aktar mn 1
        if (height(n->left->left) < height(n->left->right))   // 7alet Left-Right?
            n->left = rotateLeft(n->left);           // laffa shemal lel ebn el awel
        return rotateRight(n);                       // ba3den laffa yemeen
    }
    if (diff < -1) {                                 // el yemeen atwal be aktar mn 1
        if (height(n->right->right) < height(n->right->left))   // 7alet Right-Left?
            n->right = rotateRight(n->right);        // laffa yemeen lel ebn el awel
        return rotateLeft(n);                        // ba3den laffa shemal
    }
    return n;                                        // metwazen, mafeesh taghyeer
}

// ================= GUI =================
// in-order: yedeef el la3eeba fel table mn el a7san lel a2al
void fillList(QTableWidget* list, Node* n, int& rank, int limit) {
    if (!n || rank >= limit) return;            // khalas
    fillList(list, n->left, rank, limit);       // el a7san el awel
    if (rank >= limit) return;                  // ta2aked tany
    int row = rank++;                           // rakam el saf
    list->insertRow(row);
    setCell(list, row, 0, QString::number(rank));
    list->item(row, 0)->setIcon(medal(rank));   // el medalya
    setCell(list, row, 1, QString::fromStdString(n->name));
    setCell(list, row, 2, QString::number(n->id));
    setCell(list, row, 3, QString::number(n->score));
    fillList(list, n->right, rank, limit);      // ba3den el a2al
}

QTableWidget* createLeaderboardTable(QHBoxLayout* body, QVBoxLayout* page) {
    QTableWidget* list = new QTableWidget(0, 4);  // el leaderboard
    list->setHorizontalHeaderLabels({ "Rank", "Name", "ID", "Score" });
    list->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    list->verticalHeader()->hide();
    list->setAlternatingRowColors(true);
    list->setShowGrid(false);
    list->setIconSize(QSize(28, 28));
    list->setEditTriggers(QAbstractItemView::NoEditTriggers);   // mamno3 el ta3deel be eidak
    list->setSelectionBehavior(QAbstractItemView::SelectRows);
    body->addWidget(list, 2);
    page->addLayout(body);
    return list;
}
