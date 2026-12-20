// Member 1: Yasmin
#include "LeaderboardShared.h"
#include <QtWidgets>

#include "Leaderbord.h"

// ================= CORE =================
Node::Node(int i, string n, int s)   // constructor beyt-nada lama ne3mel node gedida
    : id(i), name(n), score(s), height(1), size(1), left(NULL), right(NULL) {
}   // node gedida: height 1, size 1, mn gheer welad

HashTable::HashTable() {                                              // constructor
    for (int i = 0; i < CAPACITY; i++) state[i] = EMPTY;   // fel awel kol el khanat fadya
}

int HashTable::hashValue(int id) {                  // el hash function: bet7aded makan el ID
    int h = id % CAPACITY;               // baqy el qesma 3ala 7agm el table
    return h < 0 ? h + CAPACITY : h;     // law el ID salb, ne5ali el index mowgab
}

// betraga3 index el ID fel table, aw -1 law mesh mawgoud
int HashTable::find(int id) {
    int i = hashValue(id);                                  // nebda2 mn el makan el asly
    for (int step = 0; step < CAPACITY && state[i] != EMPTY; step++) {   // nedawar le7ad khana fadya aw nlef el table kollo
        if (state[i] == USED && ids[i] == id) return i;     // la2enah, raga3 makano
        i = (i + 1) % CAPACITY;                             // linear probing: el khana elly ba3daha (w nlef lel awel)
    }
    return -1;                                              // mesh mawgoud
}

Node* root = NULL;   // el tree
HashTable table;     // ID -> score

// ================= GUI =================
// bet7awel la3eeb le satr: tarteeb, esm, ID, score
QString line(int rank, Node* p) {
    return QString("%1. %2 (ID %3) - %4")
        .arg(QString::number(rank), QString::fromStdString(p->name),
            QString::number(p->id), QString::number(p->score));
}

// yersem medalya: shereet + dayra feha el tarteeb
QIcon medal(int rank) {
    QColor color("#64748b");                    // el ba2y: romady
    if (rank == 1) color = QColor("#f5b301");   // dahab
    if (rank == 2) color = QColor("#b8c2cc");   // fadda
    if (rank == 3) color = QColor("#cd7f32");   // bronze
    QPixmap picture(32, 32);                    // soora so3'ayara
    picture.fill(Qt::transparent);
    QPainter painter(&picture);                 // el "rassam"
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    if (rank <= 3) {                            // shereet lel 3 el awael bas
        painter.setBrush(QColor("#e11d48"));
        painter.drawRect(9, 0, 5, 12);
        painter.setBrush(QColor("#2563eb"));
        painter.drawRect(18, 0, 5, 12);
    }
    painter.setBrush(color);
    painter.drawEllipse(5, 8, 22, 22);          // el dayra
    painter.setPen(QColor("#0f172a"));
    painter.drawText(QRect(5, 8, 22, 22), Qt::AlignCenter, QString::number(rank));
    painter.end();
    return QIcon(picture);
}

Leaderbord::Leaderbord(QWidget* parent) : QMainWindow(parent) {
    ui.setupUi(this);                           // el window elly fel .ui
    ui.menuBar->hide();                         // khaby el 7agat el fadya
    ui.mainToolBar->hide();
    ui.statusBar->hide();
    setWindowTitle("Leaderboard (AVL Tree)");
    resize(950, 650);

    // el alwan wel ashkal (zay CSS)
    setStyleSheet(R"(
        QMainWindow, QWidget { background: #0f172a; color: #e2e8f0; font-size: 14px; }
        QLineEdit { background: #1e293b; border: 2px solid #334155; border-radius: 8px; padding: 7px; }
        QLineEdit:focus { border-color: #8b5cf6; }
        QPushButton { background: #4f46e5; color: white; border-radius: 9px; padding: 10px; font-weight: bold; }
        QPushButton:hover { background: #7c3aed; }
        QPushButton:pressed { background: #3730a3; }
        QTableWidget { background: #1e293b; alternate-background-color: #263449; border: none; border-radius: 12px; }
        QTableWidget::item:selected { background: #6d28d9; }
        QHeaderView::section { background: #334155; color: #facc15; padding: 8px; border: none; font-weight: bold; }
    )");

    QVBoxLayout* page = new QVBoxLayout(ui.centralWidget);

    QLabel* title = new QLabel("LEADERBOARD");  // el 3enwan el kebeer
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: #facc15; padding: 8px;"
        "border-bottom: 3px solid #8b5cf6;");
    page->addWidget(title);

    // Call the GUI parts provided by the other members.
    QHBoxLayout* body = new QHBoxLayout();
    LeaderboardControls controls = createCardsAndControls(page, body);
    QTableWidget* list = createLeaderboardTable(body, page);
    QLabel* status = createStatus(page);

    loadLeaderboard(controls, list, status);
    connectPlayerActions(this, controls, list, status);
    connectRankingActions(this, controls, list, status);
}
