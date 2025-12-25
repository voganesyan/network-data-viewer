#include "PostRepository.h"

#include <QJsonObject>

#include "ApiClient.h"
#include "Cache.h"

PostRepository::PostRepository(const QUrl &url, QObject *parent)
    : QObject(parent), m_apiClient(new ApiClient(url, this))
{
    connect(m_apiClient, &ApiClient::error, this, &PostRepository::error);
}

QVector<Post> PostRepository::getPosts(bool forceRefresh)
{
    Cache cache;

    if (!forceRefresh && cache.isValid())
        return cache.load();

    const auto json = m_apiClient->fetchPosts();

    QVector<Post> posts;
    for (const auto &v : json)
    {
        const auto o = v.toObject();

        if (o.contains("id") && o.contains("title") && o.contains("body"))
            posts.push_back({o["id"].toInt(), o["title"].toString(), o["body"].toString()});
        else
            qWarning() << "Invalid data" << o;
    }

    cache.save(posts);
    return posts;
}
