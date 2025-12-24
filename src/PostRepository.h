#pragma once
#include "Post.h"
#include <QVector>

class PostRepository {
  public:
    QVector<Post> getPosts(bool forceRefresh);
};
