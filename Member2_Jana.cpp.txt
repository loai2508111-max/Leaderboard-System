// Member 2: Jana
#include "LeaderboardShared.h"
#include <QtWidgets>

// ================= CORE =================
// lazem el ID maykonsh mawgoud; betraga3 false law el table malyan
bool HashTable::insert(int id, int score) {
    int i = hashValue(id);                              // el makan el asly
    for (int step = 0; step < CAPACITY; step++) {       // negarab el khanat wa7da wa7da
        if (state[i] != USED) {                         // khana fadya aw mamsou7a tenfa3
            ids[i] = id;                                // khazen el ID
            scores[i] = score;                          // khazen el score
            state[i] = USED;                            // 3alem en el khana mashghoula
            return true;                                // nagah
        }
        i = (i + 1) % CAPACITY;                         // mashghoula, roo7 lelly ba3daha
    }
    return false;                                       // mafeesh makan
}

void HashTable::remove(int id) {                  // mas7 ID mn el table
    int i = find(id);                  // hat makano
    if (i != -1) state[i] = DELETED;   // DELETED mesh EMPTY 3ashan el probing may2fsh badry
}

int maxOf(int a, int b) { return a > b ? a : b; }   // betraga3 el akbar mn raqamein

int height(Node* n) { return n ? n->height : 0; }   // height el node, wel NULL height-o 0
int subSize(Node* n) { return n ? n->size : 0; }     // size el node, wel NULL size-o 0

// ne7seb el height wel size tany mn el welad
void update(Node* n) {
    n->height = 1 + maxOf(height(n->left), height(n->right));   // 1 + atwal ebn
    n->size = 1 + subSize(n->left) + subSize(n->right);             // ana + elly shemal + elly yemeen
}

// ================= GUI =================
QLabel* cardCount, * cardName, * cardScore;   // el arqam elly fel cards fo2

// yezawed khana fel table
void setCell(QTableWidget* table_, int row, int column, const QString& text) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignCenter);
    table_->setItem(row, column, item);
}

// ye3mel card molawana feha 3enwan w raqam kebeer
QLabel* makeCard(QHBoxLayout* row, const QString& title, const QString& colors) {
    QFrame* card = new QFrame();
    card->setStyleSheet("QFrame { border-radius: 14px; background: qlineargradient(x1:0,y1:0,x2:1,y2:1," + colors + "); }"
        "QLabel { background: transparent; color: white; }");
    QVBoxLayout* inside = new QVBoxLayout(card);
    QLabel* name = new QLabel(title);
    QLabel* value = new QLabel("-");
    value->setStyleSheet("font-size: 26px; font-weight: bold;");
    inside->addWidget(name);
    inside->addWidget(value);
    row->addWidget(card);
    return value;                               // 3ashan n8ayar el raqam ba3den
}

LeaderboardControls createCardsAndControls(QVBoxLayout* page, QHBoxLayout* body) {
    QHBoxLayout* cards = new QHBoxLayout();     // 3 cards gamb ba3d
    cardCount = makeCard(cards, "Players", "stop:0 #2563eb, stop:1 #06b6d4");
    cardName = makeCard(cards, "Champion", "stop:0 #d97706, stop:1 #facc15");
    cardScore = makeCard(cards, "Best Score", "stop:0 #db2777, stop:1 #8b5cf6");
    page->addLayout(cards);

    QVBoxLayout* left = new QVBoxLayout();
    QLineEdit* boxId = new QLineEdit();
    QLineEdit* boxName = new QLineEdit();
    QLineEdit* boxScore = new QLineEdit();
    QLineEdit* boxNum = new QLineEdit();
    boxId->setPlaceholderText("Player ID");
    boxName->setPlaceholderText("Player name");
    boxScore->setPlaceholderText("Score");
    boxNum->setPlaceholderText("N / k");
    for (QLineEdit* box : { boxId, boxName, boxScore, boxNum }) left->addWidget(box);

    QGridLayout* grid = new QGridLayout();      // shabaket el zarayer
    QPushButton* add = new QPushButton("Add");
    QPushButton* del = new QPushButton("Delete");
    QPushButton* upd = new QPushButton("Update");
    QPushButton* rankBtn = new QPushButton("Rank");
    QPushButton* kth = new QPushButton("K-th");
    QPushButton* top = new QPushButton("Top N");
    QPushButton* all = new QPushButton("Show All");
    add->setStyleSheet("background: #16a34a;");   // akhdar
    del->setStyleSheet("background: #dc2626;");   // a7mar
    QPushButton* buttons[] = { add, del, upd, rankBtn, kth, top };
    for (int i = 0; i < 6; i++) grid->addWidget(buttons[i], i / 2, i % 2);   // 2 fe kol saf
    grid->addWidget(all, 3, 0, 1, 2);             // Show All be 3ard el saf kollo
    left->addLayout(grid);
    left->addStretch();
    body->addLayout(left, 1);

    return { boxId, boxName, boxScore, boxNum, add, del, upd, rankBtn, kth, top, all };
}
