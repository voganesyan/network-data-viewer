#include "ApiClient.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QJsonDocument>
#include <stdexcept>

QJsonArray ApiClient::fetchPosts() {
    QNetworkAccessManager manager;
    QNetworkRequest request(
        QUrl("https://jsonplaceholder.typicode.com/posts")
    );

    auto reply = manager.get(request);
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError)
        throw std::runtime_error("Network error");

    auto doc = QJsonDocument::fromJson(reply->readAll());
    return doc.array();
}

