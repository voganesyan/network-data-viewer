#pragma once
#include <QJsonArray>

class ApiClient {
  public:
    QJsonArray fetchPosts();
};
