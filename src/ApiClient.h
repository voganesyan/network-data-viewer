#pragma once
#include <QJsonArray>
#include <QObject>

class ApiClient : public QObject
{
    Q_OBJECT
  public:
    ApiClient(QObject *parent = nullptr);

    QJsonArray fetchPosts();

  signals:
    void error(const QString &);
};
