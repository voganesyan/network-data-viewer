#pragma once
#include <QVector>

#include "Post.h"

class Cache
{
  public:
    Cache(const QString &filePath, int ttlSeconds = 300);
    bool isValid() const;
    QVector<Post> load() const;
    void save(const QVector<Post> &posts);

  private:
    QString m_filePath;
    int m_ttlSeconds = 0;
};
