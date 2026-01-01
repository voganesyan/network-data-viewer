#pragma once

#include "Post.h"

#include <QObject>
#include <QVector>

#include <memory>

class ApiClient;
class Cache;

class PostRepository : public QObject
{
    Q_OBJECT
  public:
    PostRepository(const QUrl &url, const QString &cacheFilePath, QObject *parent = nullptr);
    ~PostRepository();

    void fetchPosts(bool forceRefresh);

  signals:
    void postsFetched(const QVector<Post> &);
    void error(const QString &);

  private:
    void processPosts(const QJsonArray &postsJson);

    ApiClient *m_apiClient = nullptr;
    std::unique_ptr<Cache> m_cache;
};
