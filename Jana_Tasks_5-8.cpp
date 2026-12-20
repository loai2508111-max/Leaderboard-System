// Member 2 - Jana - Tasks 5-8

// Task 5 insert + remove
    bool insert(int id, int score) {
        int i = hashValue(id);
        for (int step = 0; step < CAPACITY; step++) {
            if (state[i] != USED) {
                ids[i] = id;
                scores[i] = score;
                state[i] = USED;
                return true;
            }
            i = (i + 1) % CAPACITY;
        }
        return false;
    }

    void remove(int id) {
        int i = find(id);
        if (i != -1) state[i] = DELETED;
    }

// Task 6 AVL helpers
int maxOf(int a, int b) { return a > b ? a : b; }

int height(Node* n) { return n ? n->height : 0; }
int subSize(Node* n) { return n ? n->size : 0; }

void update(Node* n) {
    n->height = 1 + maxOf(height(n->left), height(n->right));
    n->size = 1 + subSize(n->left) + subSize(n->right);
}

// Task 7 setCell
void setCell(QTableWidget* table_, int row, int column, const QString& text) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setTextAlignment(Qt::AlignCenter);
    table_->setItem(row, column, item);
}

// Task 7 makeCard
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
    return value;
}

// Task 8 cards (constructor)
    QHBoxLayout* cards = new QHBoxLayout();
    cardCount = makeCard(cards, "Players", "stop:0 #2563eb, stop:1 #06b6d4");
    cardName = makeCard(cards, "Champion", "stop:0 #d97706, stop:1 #facc15");
    cardScore = makeCard(cards, "Best Score", "stop:0 #db2777, stop:1 #8b5cf6");
    page->addLayout(cards);

// Task 8 inputs + buttons (constructor)
    QHBoxLayout* body = new QHBoxLayout();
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

    QGridLayout* grid = new QGridLayout();
    QPushButton* add = new QPushButton("Add");
    QPushButton* del = new QPushButton("Delete");
    QPushButton* upd = new QPushButton("Update");
    QPushButton* rankBtn = new QPushButton("Rank");
    QPushButton* kth = new QPushButton("K-th");
    QPushButton* top = new QPushButton("Top N");
    QPushButton* all = new QPushButton("Show All");
    add->setStyleSheet("background: #16a34a;");
    del->setStyleSheet("background: #dc2626;");
    QPushButton* buttons[] = { add, del, upd, rankBtn, kth, top };
    for (int i = 0; i < 6; i++) grid->addWidget(buttons[i], i / 2, i % 2);
    grid->addWidget(all, 3, 0, 1, 2);
    left->addLayout(grid);
    left->addStretch();
    body->addLayout(left, 1);
