#pragma once
#include <QJsonArray>
#include <QObject>
#include <QUrl>

class ApiClient : public QObject
{
    Q_OBJECT
  public:
    ApiClient(const QUrl &url, QObject *parent = nullptr);

    QJsonArray fetchPosts();

  signals:
    void error(const QString &);

  private:
    QUrl m_url;
};
