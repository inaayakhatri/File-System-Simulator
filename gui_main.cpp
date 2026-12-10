#include <QApplication>
#include <QDir>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window(qEnvironmentVariable("USER", "root"));
    window.setAutosavePath(QDir::cleanPath(app.applicationDirPath() + "/../filesystem.txt"));
    if (argc > 1)
        window.openTree(QString::fromLocal8Bit(argv[1]));
    window.show();

    return app.exec();
}
