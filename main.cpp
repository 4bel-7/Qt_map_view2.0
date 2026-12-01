#include "mainwindow.h"
#include <QString>
#include <qgsapplication.h>

int main(int argc, char *argv[])
{
    QgsApplication a(argc ,argv, true);
    QgsApplication::setPrefixPath("C:/QGIS/msys64_QtQGisAll/mingw64",true);
    QgsApplication::initQgis();
    const QString STARTUP_MAP_PATH = "C:/QGIS/msys64_QtQGisAll/worldTiff/world.tif";

    int exitCode=0;
    {
    MainWindow w;
    w.show();
    w.openStartupMap(STARTUP_MAP_PATH);
    exitCode=QgsApplication::exec();
    }
    QgsApplication::exitQgis();
    return exitCode;
} //MAIN_CPP