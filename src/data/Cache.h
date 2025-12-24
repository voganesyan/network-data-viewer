#pragma once
#include "domain/Post.h"
#include <QDateTime>
#include <QVector>

class Cache {
  public:
    bool isValid() const;
    QVector<Post> load() const;
    void save(const QVector<Post> &posts);

  private:
    QString fileName() const;
};
