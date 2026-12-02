#include "MainWindow.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>

MainWindow::MainWindow(QAbstractItemModel &model) : m_refreshButton(new QPushButton(tr("Refresh")))
{
    auto *view = new QTableView;
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    view->setModel(&model);

    auto *centralWidget = new QWidget;
    auto *layout = new QVBoxLayout(centralWidget);
    layout->addWidget(m_refreshButton);
    layout->addWidget(view);
    setCentralWidget(centralWidget);

    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::refreshRequested);
}

void MainWindow::setLoading(bool loading)
{
    m_refreshButton->setEnabled(!loading);
    m_refreshButton->setText(loading ? tr("Refreshing...") : tr("Refresh"));
}

void MainWindow::showError(const QString &message)
{
    QMessageBox::warning(this, tr("Network Data Viewer"), message);
}
