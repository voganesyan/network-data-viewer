#include "ApiClient.h"

#include <QEventLoop>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

ApiClient::ApiClient(const QUrl &url, QObject *parent) : QObject(parent), m_url(url)
{
}

QJsonArray ApiClient::fetchPosts()
{
    QNetworkAccessManager manager;
    QNetworkRequest request(m_url);

    auto reply = manager.get(request);
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError)
        emit error("Network error");

    auto doc = QJsonDocument::fromJson(reply->readAll());
    return doc.array();
}
