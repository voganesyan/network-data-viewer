#pragma once
#include <QMainWindow>

#include "PostTableModel.h"

class PostRepository;

class MainWindow : public QMainWindow
{
  public:
    MainWindow();

  private:
    PostTableModel m_model;
};
