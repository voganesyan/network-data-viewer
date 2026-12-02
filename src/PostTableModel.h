#pragma once

#include "Post.h"

#include <QAbstractTableModel>
#include <QVector>

class PostTableModel : public QAbstractTableModel
{
  public:
    using QAbstractTableModel::QAbstractTableModel;

    void setPosts(const QVector<Post> &posts);
    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

  private:
    QVector<Post> m_posts;
};
