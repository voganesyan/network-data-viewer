#include "MainWindow.h"

#include "PostRepository.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableView>
#include <QUrl>
#include <QVBoxLayout>

MainWindow::MainWindow()
{
    m_repo = new PostRepository(QUrl("https://jsonplaceholder.typicode.com/posts"), "posts_cache.json", this);
    connect(m_repo, &PostRepository::postsFetched, &m_model, &PostTableModel::setData);

    auto *view = new QTableView;
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    view->setModel(&m_model);

    auto *refreshButton = new QPushButton("Refresh");

    auto *centralWidget = new QWidget;
    auto *layout = new QVBoxLayout(centralWidget);
    layout->addWidget(refreshButton);
    layout->addWidget(view);
    setCentralWidget(centralWidget);

    connect(refreshButton, &QPushButton::clicked, [&] { m_repo->getPosts(true); });

    connect(m_repo, &PostRepository::error,
            [&](const QString &message) { QMessageBox::warning(this, "Error", message); });

    m_repo->getPosts(false);
}
