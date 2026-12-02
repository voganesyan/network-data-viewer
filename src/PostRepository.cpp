#include "PostRepository.h"

#include "ApiClient.h"
#include "Cache.h"

PostRepository::PostRepository(ApiClient &apiClient, const Cache &cache, QObject *parent)
    : QObject(parent), m_apiClient(apiClient), m_cache(cache)
{
    connect(&m_apiClient, &ApiClient::postsFetched, this, [this](const QVector<Post> &posts) {
        const auto cacheError = m_cache.save(posts);
        emit postsFetched(posts);
        m_loading = false;
        emit loadingChanged(false);
        if (!cacheError.isEmpty())
            emit error(tr("Posts loaded, but the cache could not be saved: %1").arg(cacheError));
    });
    connect(&m_apiClient, &ApiClient::error, this, [this](const QString &message) {
        m_loading = false;
        emit loadingChanged(false);
        emit error(message);
    });
}

void PostRepository::load()
{
    if (m_loading)
        return;
    if (const auto posts = m_cache.loadFresh())
        emit postsFetched(*posts);
    else
        refresh();
}

void PostRepository::refresh()
{
    if (m_loading)
        return;

    m_loading = true;
    emit loadingChanged(true);
    m_apiClient.fetchPosts();
}
