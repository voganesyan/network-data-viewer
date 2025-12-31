#include "Cache.h"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

Cache::Cache(const QString &filePath, int ttlSeconds) : m_filePath(filePath), m_ttlSeconds(ttlSeconds)
{
}

bool Cache::isValid() const
{
    QFile f(m_filePath);
    if (!f.exists())
        return false;

    return f.fileTime(QFile::FileModificationTime).secsTo(QDateTime::currentDateTime()) < m_ttlSeconds;
}

QVector<Post> Cache::load() const
{
    QFile f(m_filePath);
    f.open(QIODevice::ReadOnly);

    QVector<Post> result;
    auto arr = QJsonDocument::fromJson(f.readAll()).array();
    for (auto v : arr)
    {
        auto o = v.toObject();
        result.push_back({o["id"].toInt(), o["title"].toString(), o["body"].toString()});
    }

    return result;
}

void Cache::save(const QVector<Post> &posts)
{
    QJsonArray arr;
    for (const auto &p : posts)
    {
        QJsonObject o;
        o["id"] = p.id;
        o["title"] = p.title;
        o["body"] = p.body;
        arr.append(o);
    }

    QFile f(m_filePath);
    f.open(QIODevice::WriteOnly);
    f.write(QJsonDocument(arr).toJson());
}
