#pragma once
#include "domain/Post.h"
#include <QVector>

class PostRepository {
  public:
    QVector<Post> getPosts(bool forceRefresh);
};
