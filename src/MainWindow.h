#pragma once
#include "PostTableModel.h"
#include "PostViewModel.h"
#include <QMainWindow>

class MainWindow : public QMainWindow {
  public:
    MainWindow();

  private:
    PostViewModel vm;
    PostTableModel m_model;
};
