#include "ApiClient.h"

#include <QEventLoop>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

ApiClient::ApiClient(const QUrl &url, QObject *parent)
    : QObject(parent), m_url(url), m_networkManager(new QNetworkAccessManager(this))
{
}

void ApiClient::fetchPosts()
{
    QNetworkRequest request(m_url);

    auto reply = m_networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, &ApiClient::handleNetworkReply);
}

void ApiClient::handleNetworkReply()
{
    auto reply = qobject_cast<QNetworkReply *>(sender());

    if (!reply)
    {
        emit error("Reply is null");
        return;
    }

    if (reply->error() != QNetworkReply::NoError)
    {
        emit error("Network error");
    }
    else
    {
        auto doc = QJsonDocument::fromJson(reply->readAll());
        emit postsFetched(doc.array());
    }

    reply->deleteLater();
}
