#include "ApiClient.h"
#include "Cache.h"
#include "MainWindow.h"
#include "PostRepository.h"
#include "PostTableModel.h"

#include <QApplication>
#include <QDir>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("network-data-viewer");

    const QDir cacheDir(QStandardPaths::writableLocation(QStandardPaths::CacheLocation));
    Cache cache(cacheDir.filePath("posts_cache.json"));
    ApiClient apiClient(QUrl(QStringLiteral("https://jsonplaceholder.typicode.com/posts")));
    PostRepository repository(apiClient, cache);
    PostTableModel model;
    MainWindow window(model);

    QObject::connect(&window, &MainWindow::refreshRequested, &repository, &PostRepository::refresh);
    QObject::connect(&repository, &PostRepository::postsFetched, &model, &PostTableModel::setPosts);
    QObject::connect(&repository, &PostRepository::loadingChanged, &window, &MainWindow::setLoading);
    QObject::connect(&repository, &PostRepository::error, &window, &MainWindow::showError);

    window.resize(900, 600);
    window.show();
    repository.load();
    return app.exec();
}
