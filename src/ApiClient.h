#pragma once
#include <QJsonArray>
#include <QObject>
#include <QUrl>

class QNetworkAccessManager;

class ApiClient : public QObject
{
    Q_OBJECT
  public:
    ApiClient(const QUrl &url, QObject *parent = nullptr);

    void fetchPosts();

  signals:
    void postsFetched(const QJsonArray &posts);
    void error(const QString &);

  private slots:
    void handleNetworkReply();

  private:
    QUrl m_url;
    QNetworkAccessManager *m_networkManager = nullptr;
};
