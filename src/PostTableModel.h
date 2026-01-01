#pragma once
#include <QAbstractTableModel>

#include "Post.h"

class PostRepository;

class PostTableModel : public QAbstractTableModel
{
    Q_OBJECT

  public:
    PostTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &) const override;
    int columnCount(const QModelIndex &) const override;
    QVariant data(const QModelIndex &, int) const override;
    QVariant headerData(int, Qt::Orientation, int) const override;

  signals:
    void error(const QString &);

  public slots:
    void update(bool forceRefresh);

  private:
    void setData(const QVector<Post> &posts);

    PostRepository *m_repo = nullptr;
    QVector<Post> m_posts;
};
