#pragma once

#include "Post.h"

#include <QObject>
#include <QVector>

class ApiClient;
class Cache;

class PostRepository : public QObject
{
    Q_OBJECT

  public:
    PostRepository(ApiClient &apiClient, const Cache &cache, QObject *parent = nullptr);

    void load();
    void refresh();

  signals:
    void postsFetched(const QVector<Post> &posts);
    void loadingChanged(bool loading);
    void error(const QString &message);

  private:
    ApiClient &m_apiClient;
    const Cache &m_cache;
    bool m_loading = false;
};
