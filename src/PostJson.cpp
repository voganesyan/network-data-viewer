#include "PostJson.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <limits>

std::variant<QVector<Post>, QString> PostJson::decode(const QByteArray &json)
{
    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(json, &error);
    if (error.error != QJsonParseError::NoError)
        return QStringLiteral("Invalid JSON at byte %1: %2").arg(error.offset).arg(error.errorString());
    if (!document.isArray())
        return QStringLiteral("Expected an array of posts.");

    QVector<Post> posts;
    const auto array = document.array();
    posts.reserve(array.size());
    for (const auto &value : array)
    {
        const auto object = value.toObject();
        const auto id = object.value("id").toInteger(std::numeric_limits<qint64>::max());
        const auto title = object.value("title");
        const auto body = object.value("body");
        if (id < std::numeric_limits<int>::min() || id > std::numeric_limits<int>::max() ||
            !title.isString() || !body.isString())
            return QStringLiteral("Invalid post at array index %1. Expected an integer id and string title and body.")
                .arg(posts.size());

        posts.push_back({static_cast<int>(id), title.toString(), body.toString()});
    }
    return posts;
}

QByteArray PostJson::encode(const QVector<Post> &posts)
{
    QJsonArray array;
    for (const auto &post : posts)
        array.append(QJsonObject{{"id", post.id}, {"title", post.title}, {"body", post.body}});
    return QJsonDocument(array).toJson(QJsonDocument::Compact);
}
