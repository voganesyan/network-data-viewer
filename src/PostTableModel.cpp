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
    if (i.column() == 0)
        return p.id;
    if (i.column() == 1)
        return p.title;
    if (i.column() == 2)
        return p.body;
    return {};
}

QVariant PostTableModel::headerData(int s, Qt::Orientation o, int r) const
{
    if (o == Qt::Horizontal && r == Qt::DisplayRole)
        return QStringList{"ID", "Title", "Body"}[s];
    return {};
}
