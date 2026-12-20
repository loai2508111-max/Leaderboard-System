#include "Leaderbord.h"
#include <QtWidgets>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>
using std::string;

Node* insertNode(Node* root, int id, string name, int score) {
    if (!root) return new Node(id, name, score);

    if (isBetter(score, id, root->score, root->id))
        root->left = insertNode(root->left, id, name, score);
    else
        root->right = insertNode(root->right, id, name, score);

    return balance(root);
}

Node* minNode(Node* n) {
    while (n->left) n = n->left;
    return n;
}

Node* deleteNode(Node* root, int score, int id) {
    if (!root) return NULL;

    if (id == root->id) {
        if (!root->left || !root->right) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }

        Node* s = minNode(root->right);
        root->id = s->id;
        root->name = s->name;
        root->score = s->score;
        root->right = deleteNode(root->right, s->score, s->id);
    }
    else if (isBetter(score, id, root->score, root->id))
        root->left = deleteNode(root->left, score, id);
    else
        root->right = deleteNode(root->right, score, id);

    return balance(root);
}

bool loadFromFile(Node*& root, HashTable& table) {
    std::error_code error;
    bool exists = std::filesystem::exists(DATA_FILE, error);
    if (error) return false;
    if (!exists) return true;
    std::ifstream in(DATA_FILE);
    if (!in) return false;

    Node* loadedRoot = NULL;
    HashTable loadedTable;
    string record;
    while (std::getline(in, record)) {
        std::istringstream row(record);
        int id, score;
        string name;
        if (!(row >> id >> score >> std::quoted(name)) ||
            name.empty() || loadedTable.find(id) != -1 ||
            !(row >> std::ws).eof() || !loadedTable.insert(id, score)) {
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

if (loadFromFile(root, table)) {
    status->setText("Loaded " + QString::number(subSize(root)) + " players.");
}
else {
    status->setText("Could not load players.txt. Original file protected.");
    add->setEnabled(false);
    del->setEnabled(false);
    upd->setEnabled(false);
}
refresh(list, subSize(root));

auto getNumber = [status](QLineEdit* box, int& value) {
    bool ok;
    value = box->text().toInt(&ok);
    if (!ok) status->setText("Please enter a valid number.");
    return ok;
    };

connect(add, &QPushButton::clicked, this, [=]() {
    int id, score;
    if (!getNumber(boxId, id) || !getNumber(boxScore, score)) return;
    string name = boxName->text().trimmed().toStdString();
    if (name.empty()) { status->setText("Please enter a name."); return; }
    if (table.find(id) != -1) { status->setText("This ID already exists."); return; }
    if (!table.insert(id, score)) { status->setText("Leaderboard is full."); return; }
    root = insertNode(root, id, name, score);
    refresh(list, subSize(root));
    status->setText(saveToFile(root) ? "Player added. Data saved."
        : "Change applied in memory, but saving failed.");
    });

connect(del, &QPushButton::clicked, this, [=]() {
    int id;
    if (!getNumber(boxId, id)) return;
    int index = table.find(id);
    if (index == -1) { status->setText("Player not found."); return; }
    root = deleteNode(root, table.scores[index], id);
    table.remove(id);
    refresh(list, subSize(root));
    status->setText(saveToFile(root) ? "Player deleted. Data saved."
        : "Change applied in memory, but saving failed.");
    });
