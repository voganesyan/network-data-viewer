#pragma once
#include "presentation/PostTableModel.h"
#include "presentation/PostViewModel.h"
#include <QMainWindow>

class MainWindow : public QMainWindow {
  public:
    MainWindow();

  private:
    PostViewModel vm;
    PostTableModel model;
};
