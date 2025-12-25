#pragma once
#include <QMainWindow>

#include "PostRepository.h"
#include "PostTableModel.h"

class MainWindow : public QMainWindow
{
  public:
    MainWindow();

  private:
    PostRepository m_repo;
    PostTableModel m_model;
};
