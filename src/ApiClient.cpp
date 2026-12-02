#include "ApiClient.h"

#include "PostJson.h"

#include <QNetworkReply>
#include <QNetworkRequest>

ApiClient::ApiClient(const QUrl &url, QObject *parent) : QObject(parent), m_url(url), m_networkManager(this)
{
}

void ApiClient::fetchPosts()
{
    auto *reply = m_networkManager.get(QNetworkRequest(m_url));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError)
        {
            emit error(reply->errorString());
            return;
        }

        const auto result = PostJson::decode(reply->readAll());
        if (const auto *posts = std::get_if<QVector<Post>>(&result))
            emit postsFetched(*posts);
        else
            emit error(std::get<QString>(result));
    });
}
