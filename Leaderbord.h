#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_Leaderbord.h"

class Leaderbord : public QMainWindow
{
    Q_OBJECT

public:
    Leaderbord(QWidget *parent = nullptr);
    ~Leaderbord();

private:
    Ui::LeaderbordClass ui;
};

