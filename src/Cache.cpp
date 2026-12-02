#include "Cache.h"

#include "PostJson.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>

Cache::Cache(const QString &filePath, int ttlSeconds) : m_filePath(filePath), m_ttlSeconds(ttlSeconds)
{
}

std::optional<QVector<Post>> Cache::loadFresh() const
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly))
        return std::nullopt;

    const auto modified = file.fileTime(QFileDevice::FileModificationTime);
    const auto age = modified.secsTo(QDateTime::currentDateTimeUtc());
    if (!modified.isValid() || age < 0 || age >= m_ttlSeconds)
        return std::nullopt;

    const auto bytes = file.readAll();
    if (file.error() != QFileDevice::NoError)
        return std::nullopt;

    const auto result = PostJson::decode(bytes);
    if (const auto *posts = std::get_if<QVector<Post>>(&result))
        return *posts;
    return std::nullopt;
}

QString Cache::save(const QVector<Post> &posts) const
{
    const auto directory = QFileInfo(m_filePath).absolutePath();
    if (!QDir().mkpath(directory))
        return QStringLiteral("Could not create cache directory %1").arg(directory);

    QSaveFile file(m_filePath);
    const auto bytes = PostJson::encode(posts);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit())
        return file.errorString();
    return {};
}
