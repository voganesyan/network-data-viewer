#pragma once
#include <QObject>
#include <QVector>

#include "Post.h"

class ApiClient;

class PostRepository : public QObject
{
    Q_OBJECT
  public:
    PostRepository(const QUrl &url, QObject *parent = nullptr);

    void getPosts(bool forceRefresh);

  signals:
    void postsFetched(const QVector<Post> &);
    void error(const QString &);

  private:
    void processPosts(const QJsonArray &postsJson);

    ApiClient *m_apiClient = nullptr;
};
