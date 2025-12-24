#pragma once
#include <QVector>
#include "domain/Post.h"

class PostRepository {
public:
    QVector<Post> getPosts(bool forceRefresh);
};

