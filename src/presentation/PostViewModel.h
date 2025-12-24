#pragma once
#include "domain/Post.h"
#include <QObject>
#include <QVector>

class PostViewModel : public QObject {
    Q_OBJECT
  public:
    QVector<Post> load(bool refresh);

  signals:
    void error(const QString &);
};
