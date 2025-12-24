#pragma once
#include <QObject>
#include <QVector>
#include "domain/Post.h"

class PostViewModel : public QObject {
    Q_OBJECT
public:
    QVector<Post> load(bool refresh);

signals:
    void error(const QString&);
};

