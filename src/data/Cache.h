#pragma once
#include <QVector>
#include <QDateTime>
#include "domain/Post.h"

class Cache {
public:
    bool isValid() const;
    QVector<Post> load() const;
    void save(const QVector<Post>& posts);

private:
    QString fileName() const;
};

