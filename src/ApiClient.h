#pragma once

#include "Post.h"

#include <QNetworkAccessManager>
#include <QUrl>
#include <QVector>

class ApiClient : public QObject
{
    Q_OBJECT

  public:
    explicit ApiClient(const QUrl &url, QObject *parent = nullptr);
    void fetchPosts();

  signals:
    void postsFetched(const QVector<Post> &posts);
    void error(const QString &message);

  private:
    QUrl m_url;
    QNetworkAccessManager m_networkManager;
};
