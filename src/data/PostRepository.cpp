#include "PostRepository.h"
#include "ApiClient.h"
#include "Cache.h"

#include <QJsonObject>

QVector<Post> PostRepository::getPosts(bool forceRefresh) {
    Cache cache;

    if (!forceRefresh && cache.isValid())
        return cache.load();

    ApiClient api;
    auto json = api.fetchPosts();

    QVector<Post> posts;
    for (auto v : json) {
        auto o = v.toObject();

        // защита от невалидных данных
        if (!o.contains("id") || !o.contains("title"))
            continue;

        posts.push_back({
            o["id"].toInt(),
            o["title"].toString(),
            o["body"].toString()
        });
    }

    cache.save(posts);
    return posts;
}

