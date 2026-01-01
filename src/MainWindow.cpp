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

    auto *refreshButton = new QPushButton("Refresh");

    auto *centralWidget = new QWidget;
    auto *layout = new QVBoxLayout(centralWidget);
    layout->addWidget(refreshButton);
    layout->addWidget(view);
    setCentralWidget(centralWidget);

    connect(refreshButton, &QPushButton::clicked, [this] { m_model.update(true); });
    connect(&m_model, &PostTableModel::error,
            [this](const QString &message) { QMessageBox::warning(this, "Error", message); });

    m_model.update(false);
}
