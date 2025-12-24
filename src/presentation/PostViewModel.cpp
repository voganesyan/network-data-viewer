#include "PostViewModel.h"
#include "data/PostRepository.h"

QVector<Post> PostViewModel::load(bool refresh) {
    try {
        PostRepository repo;
        return repo.getPosts(refresh);
    } catch (...) {
        emit error("Ошибка загрузки данных");
        return {};
    }
}

