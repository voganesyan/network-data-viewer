#pragma once
#include <QDateTime>
#include <QVector>

#include "Post.h"

class Cache
{
  public:
    bool isValid() const;
    QVector<Post> load() const;
    void save(const QVector<Post> &posts);

  private:
    QString fileName() const;
};
