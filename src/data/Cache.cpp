#include "Cache.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

QString Cache::fileName() const { return "posts_cache.json"; }

bool Cache::isValid() const {
    QFile f(fileName());
    if (!f.exists())
        return false;

    return f.fileTime(QFile::FileModificationTime)
               .secsTo(QDateTime::currentDateTime()) < 300;
}

QVector<Post> Cache::load() const {
    QFile f(fileName());
    f.open(QIODevice::ReadOnly);

    QVector<Post> result;
    auto arr = QJsonDocument::fromJson(f.readAll()).array();
    for (auto v : arr) {
        auto o = v.toObject();
        result.push_back(
            {o["id"].toInt(), o["title"].toString(), o["body"].toString()});
    }
    return result;
}

void Cache::save(const QVector<Post> &posts) {
    QJsonArray arr;
    for (const auto &p : posts) {
        QJsonObject o;
        o["id"] = p.id;
        o["title"] = p.title;
        o["body"] = p.body;
        arr.append(o);
    }

    QFile f(fileName());
    f.open(QIODevice::WriteOnly);
    f.write(QJsonDocument(arr).toJson());
}
