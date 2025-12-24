#pragma once
#include "domain/Post.h"
#include <QAbstractTableModel>

class PostTableModel : public QAbstractTableModel {
  public:
    void setData(const QVector<Post> &posts);

    int rowCount(const QModelIndex &) const override;
    int columnCount(const QModelIndex &) const override;
    QVariant data(const QModelIndex &, int) const override;
    QVariant headerData(int, Qt::Orientation, int) const override;

  private:
    QVector<Post> m_posts;
};
