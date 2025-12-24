#include "MainWindow.h"
#include <QTableView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>

MainWindow::MainWindow() {
    auto* view = new QTableView;
    view->setModel(&model);

    auto* refresh = new QPushButton("Обновить");

    auto* w = new QWidget;
    auto* l = new QVBoxLayout(w);
    l->addWidget(refresh);
    l->addWidget(view);
    setCentralWidget(w);

    connect(refresh, &QPushButton::clicked, [&] {
        model.setData(vm.load(true));
    });

    connect(&vm, &PostViewModel::error, [&](auto m) {
        QMessageBox::warning(this, "Ошибка", m);
    });

    model.setData(vm.load(false));
}

