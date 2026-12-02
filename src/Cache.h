#pragma once

#include "Post.h"

#include <QVector>

#include <optional>

class Cache
{
  public:
    explicit Cache(const QString &filePath, int ttlSeconds = 300);
    std::optional<QVector<Post>> loadFresh() const;
    QString save(const QVector<Post> &posts) const;

  private:
    QString m_filePath;
    int m_ttlSeconds;
};
