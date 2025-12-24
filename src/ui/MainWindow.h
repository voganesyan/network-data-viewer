#pragma once
#include <QMainWindow>
#include "presentation/PostViewModel.h"
#include "presentation/PostTableModel.h"

class MainWindow : public QMainWindow {
public:
    MainWindow();

private:
    PostViewModel vm;
    PostTableModel model;
};

