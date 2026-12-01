#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <qgsmapcanvas.h>
#include <qgsmaptoolpan.h>
#include <Qstring>
#include "layermanager.h"
#include "DigitizeTool.h"
#include "GeoJump.h"

QT_BEGIN_NAMESPACE
namespace Ui {class QGISmap;}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
     MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
     void openStartupMap(const QString &path);

 private slots:
     void on_ZoomIN_clicked();

     void on_ZoomOUT_clicked();

     void on_NORTH_clicked();

     void on_RotateLEFT_clicked();

     void on_RotateRIGHT_clicked();

     void on_actionPoint_triggered();

     void on_actionLine_triggered();

     void on_actionPolygon_triggered();

     void on_actionGoTo_triggered();

     void on_actionExit_triggered();

     void on_actionNew_triggered();

     void on_FitScreen_clicked();

     void on_actionOpen_triggered();

     void on_actionCreateLayer_triggered();

     void on_actionSave_triggered();

 private:
    Ui::QGISmap *ui;

    QgsMapCanvas *m_canvas=nullptr;
    LayerManager *m_layerManager = nullptr;
    QgsMapToolPan *m_panTool = nullptr;
    DigitizeTool *m_digitizeTool=nullptr;
    GeoJump *m_geoJump=nullptr;
};
#endif //MAINWINDOW_H