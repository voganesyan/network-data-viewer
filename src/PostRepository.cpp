#include "PostRepository.h"

#include "ApiClient.h"
#include "Cache.h"

#include <QJsonObject>

PostRepository::PostRepository(const QUrl &url, const QString &cacheFilePath, QObject *parent)
    : QObject(parent), m_apiClient(new ApiClient(url, this)), m_cache(std::make_unique<Cache>(cacheFilePath))
{
    connect(m_apiClient, &ApiClient::postsFetched, this, &PostRepository::processPosts);
    connect(m_apiClient, &ApiClient::error, this, &PostRepository::error);
}

PostRepository::~PostRepository() = default;

void PostRepository::fetchPosts(bool forceRefresh)
{
    if (!forceRefresh && m_cache->isValid())
        emit postsFetched(m_cache->load());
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

    m_cache->save(posts);
}
