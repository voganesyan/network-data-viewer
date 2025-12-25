#pragma once
#include <QObject>
#include <QVector>

#include "Post.h"

class ApiClient;

class PostRepository : public QObject
{
    Q_OBJECT
  public:
    PostRepository(const QUrl &url, QObject *parent = nullptr);

    QVector<Post> getPosts(bool forceRefresh);

  signals:
    void error(const QString &);

  private:
    ApiClient *m_apiClient = nullptr;
};
