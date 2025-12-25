#include "PostRepository.h"

#include <QJsonObject>

#include "ApiClient.h"
#include "Cache.h"

PostRepository::PostRepository(const QUrl &url, QObject *parent)
    : QObject(parent), m_apiClient(new ApiClient(url, this))
{
    connect(m_apiClient, &ApiClient::postsFetched, this, &PostRepository::processPosts);
    connect(m_apiClient, &ApiClient::error, this, &PostRepository::error);
}

void PostRepository::getPosts(bool forceRefresh)
{
    Cache cache;

    if (!forceRefresh && cache.isValid())
        emit postsFetched(cache.load());
    else
        m_apiClient->fetchPosts();
}

void PostRepository::processPosts(const QJsonArray &postsJson)
{
    QVector<Post> posts;
    for (const auto &v : postsJson)
    {
        const auto o = v.toObject();

        if (o.contains("id") && o.contains("title") && o.contains("body"))
            posts.push_back({o["id"].toInt(), o["title"].toString(), o["body"].toString()});
        else
            qWarning() << "Invalid data" << o;
    }

    emit postsFetched(posts);

    Cache cache;
    cache.save(posts);
}
