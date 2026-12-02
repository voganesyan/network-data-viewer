#pragma once

#include <QMainWindow>

class QAbstractItemModel;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

  public:
    explicit MainWindow(QAbstractItemModel &model);

    void setLoading(bool loading);
    void showError(const QString &message);

  signals:
    void refreshRequested();

  private:
    QPushButton *m_refreshButton;
};
