#include "PostTableModel.h"

void PostTableModel::setPosts(const QVector<Post> &posts)
{
    beginResetModel();
    m_posts = posts;
    endResetModel();
}

int PostTableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_posts.size();
}

int PostTableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 3;
}

QVariant PostTableModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole || !index.isValid() || index.model() != this || index.row() >= m_posts.size())
        return {};

    const auto &post = m_posts[index.row()];
    switch (index.column())
    {
    case 0: return post.id;
    case 1: return post.title;
    case 2: return post.body;
    default: return {};
    }
}

QVariant PostTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return {};

    switch (section)
    {
    case 0: return "ID";
    case 1: return "Title";
    case 2: return "Body";
    default: return {};
    }
}
