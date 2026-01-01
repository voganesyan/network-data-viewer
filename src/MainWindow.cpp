#include "MainWindow.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableView>
#include <QVBoxLayout>

MainWindow::MainWindow()
{
    auto *model = new PostTableModel(this);
    auto *view = new QTableView;
    view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    view->setModel(model);

    auto *refreshButton = new QPushButton("Refresh");

    auto *centralWidget = new QWidget;
    auto *layout = new QVBoxLayout(centralWidget);
    layout->addWidget(refreshButton);
    layout->addWidget(view);
    setCentralWidget(centralWidget);

    connect(refreshButton, &QPushButton::clicked, [model] { model->update(true); });
    connect(model, &PostTableModel::error,
            [this](const QString &message) { QMessageBox::warning(this, "Error", message); });

    model->update(false);
}
