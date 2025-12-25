#include "PostTableModel.h"

void PostTableModel::setData(const QVector<Post> &posts)
{
    beginResetModel();
    m_posts = posts;
    endResetModel();
}

int PostTableModel::rowCount(const QModelIndex &) const
{
    return m_posts.size();
}

int PostTableModel::columnCount(const QModelIndex &) const
{
    return 3;
}

QVariant PostTableModel::data(const QModelIndex &i, int role) const
{
    if (role != Qt::DisplayRole)
        return {};

    const auto &p = m_posts[i.row()];

    switch (i.column())
    {
    case 0:
        return p.id;
    case 1:
        return p.title;
    case 2:
        return p.body;
    default:
        return {};
    }
}

QVariant PostTableModel::headerData(int s, Qt::Orientation o, int r) const
{
    if (o == Qt::Horizontal && r == Qt::DisplayRole)
        return QStringList{"ID", "Title", "Body"}[s];
    return {};
}
