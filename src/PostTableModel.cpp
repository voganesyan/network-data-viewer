#include "PostTableModel.h"

#include "PostRepository.h"

#include <QUrl>

PostTableModel::PostTableModel(QObject *parent) : QAbstractTableModel(parent)
{
    m_repo = new PostRepository(QUrl("https://jsonplaceholder.typicode.com/posts"), "posts_cache.json", this);
    connect(m_repo, &PostRepository::postsFetched, this, &PostTableModel::setData);
    connect(m_repo, &PostRepository::error, this, &PostTableModel::error);
}

void PostTableModel::update(bool forceRefresh)
{
    m_repo->fetchPosts(forceRefresh);
}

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

QVariant PostTableModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole)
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
