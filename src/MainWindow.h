#pragma once
#include <QMainWindow>

#include "PostTableModel.h"

class PostRepository;

class MainWindow : public QMainWindow
{
  public:
    MainWindow();

  private:
    PostRepository *m_repo = nullptr;
    PostTableModel m_model;
};
