#include "MainWindow.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>

MainWindow::MainWindow()
{
    auto *view = new QTableView;
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    view->setModel(&m_model);

    auto *refreshButton = new QPushButton("Обновить");

    auto *centralWidget = new QWidget;
    auto *layout = new QVBoxLayout(centralWidget);
    layout->addWidget(refreshButton);
    layout->addWidget(view);
    setCentralWidget(centralWidget);

    connect(refreshButton, &QPushButton::clicked, [&] { m_model.setData(m_repo.getPosts(true)); });

    connect(&m_repo, &PostRepository::error,
            [&](const QString &message) { QMessageBox::warning(this, "Ошибка", message); });

    m_model.setData(m_repo.getPosts(false));
}
