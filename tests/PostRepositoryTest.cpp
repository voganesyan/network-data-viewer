#include "ApiClient.h"
#include "Cache.h"
#include "MainWindow.h"
#include "PostRepository.h"
#include "PostTableModel.h"

#include <QAbstractItemModelTester>
#include <QDateTime>
#include <QFile>
#include <QPushButton>
#include <QSignalSpy>
#include <QTableView>
#include <QTemporaryDir>
#include <QTest>

namespace
{
const QByteArray validPosts = R"([{"id":7,"title":"Title","body":"Body"}])";

bool writeFile(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size();
}

struct Scenario
{
    QTemporaryDir directory;
    QString source = directory.filePath("source.json");
    QString cachePath = directory.filePath("cache.json");
    ApiClient api{QUrl::fromLocalFile(source)};
    Cache cache{cachePath};
    PostRepository repository{api, cache};
    PostTableModel model;
    QSignalSpy errors{&repository, &PostRepository::error};
    QSignalSpy loading{&repository, &PostRepository::loadingChanged};

    Scenario()
    {
        QObject::connect(&repository, &PostRepository::postsFetched, &model, &PostTableModel::setPosts);
    }
};
}

class PostRepositoryTest : public QObject
{
    Q_OBJECT

  private slots:
    void invalidRefreshPreservesPosts_data()
    {
        QTest::addColumn<QByteArray>("response");
        QTest::newRow("invalid JSON") << QByteArray("{");
        QTest::newRow("wrong root") << QByteArray("{}");
        QTest::newRow("invalid record after valid record")
            << QByteArray(R"([{"id":8,"title":"New","body":"New"},{"id":9}])");
        QTest::newRow("string id") << QByteArray(R"([{"id":"7","title":"Title","body":"Body"}])");
        QTest::newRow("fractional id") << QByteArray(R"([{"id":7.5,"title":"Title","body":"Body"}])");
        QTest::newRow("wrong body type") << QByteArray(R"([{"id":7,"title":"Title","body":false}])");
    }

    void invalidRefreshPreservesPosts()
    {
        QFETCH(QByteArray, response);
        Scenario s;
        QVERIFY(writeFile(s.cachePath, validPosts));
        QVERIFY(writeFile(s.source, response));
        s.repository.load();
        QCOMPARE(s.model.rowCount(), 1);
        QVERIFY(s.loading.isEmpty());

        QSignalSpy resets(&s.model, &QAbstractItemModel::modelReset);
        s.repository.refresh();
        QTRY_COMPARE(s.errors.size(), 1);
        QVERIFY(resets.isEmpty());
        QCOMPARE(s.model.data(s.model.index(0, 0)).toInt(), 7);
        QFile cached(s.cachePath);
        QVERIFY(cached.open(QIODevice::ReadOnly));
        QCOMPARE(cached.readAll(), validPosts);
    }

    void unusableCacheLoadsSource_data()
    {
        QTest::addColumn<bool>("expired");
        QTest::newRow("corrupt") << false;
        QTest::newRow("expired") << true;
    }

    void unusableCacheLoadsSource()
    {
        QFETCH(bool, expired);
        Scenario s;
        QVERIFY(writeFile(s.cachePath, expired ? "[]" : "invalid"));
        if (expired)
        {
            QFile file(s.cachePath);
            QVERIFY(file.open(QIODevice::ReadWrite));
            QVERIFY(file.setFileTime(QDateTime::currentDateTimeUtc().addSecs(-600), QFileDevice::FileModificationTime));
        }
        QVERIFY(writeFile(s.source, validPosts));
        s.repository.load();
        QTRY_COMPARE(s.model.rowCount(), 1);
        const auto cached = s.cache.loadFresh();
        QVERIFY(cached.has_value());
        QCOMPARE(cached->size(), 1);
        QCOMPARE(cached->first().title, QStringLiteral("Title"));
        QVERIFY(s.errors.isEmpty());
    }

    void repeatedRefreshAndEmptyResult()
    {
        Scenario s;
        QAbstractItemModelTester modelTester(&s.model, QAbstractItemModelTester::FailureReportingMode::QtTest);
        QVERIFY(writeFile(s.cachePath, validPosts));
        s.repository.load();
        QCOMPARE(s.model.rowCount(), 1);
        QVERIFY(!s.model.data({}).isValid());
        QVERIFY(writeFile(s.source, "[]"));
        QSignalSpy resets(&s.model, &QAbstractItemModel::modelReset);
        s.repository.refresh();
        s.repository.refresh();
        s.repository.load();
        QCOMPARE(s.loading.size(), 1);
        QCOMPARE(s.loading.first().first().toBool(), true);
        QTRY_COMPARE(s.loading.size(), 2);
        QCOMPARE(s.loading.last().first().toBool(), false);
        QCOMPARE(resets.size(), 1);
        QCOMPARE(s.model.rowCount(), 0);

        QVERIFY(QFile::remove(s.source));
        s.repository.load();
        QCOMPARE(resets.size(), 2);
        QCOMPARE(s.loading.size(), 2);
        QVERIFY(s.errors.isEmpty());
    }

    void windowRefreshAndTable()
    {
        Scenario s;
        MainWindow window(s.model);
        QObject::connect(&window, &MainWindow::refreshRequested, &s.repository, &PostRepository::refresh);
        QObject::connect(&s.repository, &PostRepository::loadingChanged, &window, &MainWindow::setLoading);
        auto *button = window.findChild<QPushButton *>();
        auto *table = window.findChild<QTableView *>();
        QVERIFY(button);
        QVERIFY(table);
        QCOMPARE(table->model(), &s.model);
        QVERIFY(writeFile(s.source, validPosts));

        button->click();
        QVERIFY(!button->isEnabled());
        QTRY_VERIFY(button->isEnabled());
        QCOMPARE(table->model()->data(table->model()->index(0, 1)).toString(), QStringLiteral("Title"));
    }

    void sourceErrorAllowsRetry()
    {
        Scenario s;
        s.repository.load();
        QTRY_COMPARE(s.errors.size(), 1);
        QCOMPARE(s.loading.size(), 2);
        QVERIFY(writeFile(s.source, validPosts));
        s.repository.refresh();
        QTRY_COMPARE(s.model.rowCount(), 1);
        QCOMPARE(s.errors.size(), 1);
    }

    void cacheWriteErrorStillPublishesPosts()
    {
        Scenario s;
        QVERIFY(QDir().mkdir(s.cachePath));
        QVERIFY(writeFile(s.source, validPosts));
        s.repository.refresh();
        QTRY_COMPARE(s.errors.size(), 1);
        QCOMPARE(s.model.rowCount(), 1);
        QCOMPARE(s.model.data(s.model.index(0, 2)).toString(), QStringLiteral("Body"));
    }
};

QTEST_MAIN(PostRepositoryTest)
#include "PostRepositoryTest.moc"
