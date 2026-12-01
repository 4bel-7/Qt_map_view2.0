#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include <QMessageBox>
#include <qgscoordinatereferencesystem.h>
#include <qgsgeometry.h>
#include <qgspointxy.h>
#include <qgsrectangle.h>

static bool checkActiveLayer(QWidget *parent, LayerManager *layerManager, const QString &expectedType)
{
    const QString activeType = layerManager->activeGeometryName();
    if (activeType.isEmpty())
    {
        QMessageBox::warning(parent, "No Active Layer",
                             "Create a vector layer first (File → Create Vector Layer).");
        return false;
    }
    if (activeType != expectedType)
    {
        QMessageBox::warning(parent, "Geometry Mismatch",
                             QString("Active layer is '%1', so you cannot digitize '%2'.")
                                 .arg(activeType, expectedType));
        return false;
    }
    return true;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::QGISmap)
{
    ui->setupUi(this);
    ui->menubar->addAction("GeoJump", this, &MainWindow::on_actionGoTo_triggered);
    this->showMaximized();

    m_canvas = new QgsMapCanvas(this);
    m_canvas->setCanvasColor(Qt::white);
    m_canvas->enableAntiAliasing(true);
    ui->verticalLayout->addWidget(m_canvas);

    m_geoJump = new GeoJump(m_canvas, this);
    m_layerManager = new LayerManager(m_canvas, this);

    // Default map tool: Pan
    m_panTool = new QgsMapToolPan(m_canvas);
    m_canvas->setMapTool(m_panTool);
    m_digitizeTool = new DigitizeTool(m_canvas);

    // Save finished shapes from DigitizeTool into the active vector layer
    connect(m_digitizeTool, &DigitizeTool::featureDigitized, this, [this](const QgsGeometry &geom) {
        QString message;
        m_layerManager->addFeature(geom, message);
        if (!message.isEmpty())
            ui->statusbar->showMessage(message, 4000);
    });

    // Status bar readouts
    auto *coordLabel = new QLabel("Lat: 0.0000, Lon: 0.0000", this);
    auto *scaleLabel = new QLabel("Scale: 1:0", this);
    auto *crsLabel = new QLabel("CRS: None", this);

    coordLabel->setMinimumWidth(200);
    scaleLabel->setMinimumWidth(100);
    crsLabel->setMinimumWidth(150);

    ui->statusbar->addPermanentWidget(coordLabel);
    ui->statusbar->addPermanentWidget(scaleLabel);
    ui->statusbar->addPermanentWidget(crsLabel);

    connect(m_canvas, &QgsMapCanvas::xyCoordinates, this, [coordLabel](const QgsPointXY &p) {
        coordLabel->setText(QString("LATITUDE: %1, LONGITUDE: %2").arg(p.y(), 0, 'f', 4).arg(p.x(), 0, 'f', 4));
    });

    connect(m_canvas, &QgsMapCanvas::scaleChanged, this, [scaleLabel](double s) {
        scaleLabel->setText(QString("Scale 1:%1").arg(qRound(s)));
    });

    auto updateCrs = [this, crsLabel]() {
        const QgsCoordinateReferenceSystem crs = m_canvas->mapSettings().destinationCrs();
        crsLabel->setText(crs.isValid()
                              ? "CRS: " + crs.authid() + " (" + crs.description() + ")"
                              : "CRS: None");
    };
    updateCrs();
    connect(m_canvas, &QgsMapCanvas::destinationCrsChanged, this, updateCrs);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openStartupMap(const QString &path)
{
    QString message;
    m_layerManager->loadFile(path, message);
    if (!message.isEmpty())
        ui->statusbar->showMessage(message, 4000);
}

void MainWindow::on_ZoomIN_clicked()
{
    m_canvas->zoomIn();
    m_canvas->refresh();
}

void MainWindow::on_ZoomOUT_clicked()
{
    if (m_canvas->layers().isEmpty())
        return;

    m_canvas->zoomOut();
    const QgsRectangle full = m_canvas->fullExtent();
    if (!full.isEmpty() && m_canvas->extent().width() > full.width())
        m_canvas->setExtent(full);
    m_canvas->refresh();
}

void MainWindow::on_NORTH_clicked()
{
    m_canvas->setRotation(0.0);
    m_canvas->refresh();
}

void MainWindow::on_FitScreen_clicked()
{
    if (m_canvas->layers().isEmpty())
        return;

    m_canvas->zoomToFullExtent();
    m_canvas->setRotation(0.0);
    m_canvas->refresh();
}

void MainWindow::on_RotateLEFT_clicked()
{
    m_canvas->setRotation(m_canvas->rotation() - 15.0);
    m_canvas->refresh();
}

void MainWindow::on_RotateRIGHT_clicked()
{
    m_canvas->setRotation(m_canvas->rotation() + 15.0);
    m_canvas->refresh();
}

void MainWindow::on_actionOpen_triggered()
{
    QString message;
    m_layerManager->openFile(this, message);
    if (!message.isEmpty())
        ui->statusbar->showMessage(message, 4000);
}

void MainWindow::on_actionCreateLayer_triggered()
{
    QString message;
    m_layerManager->createVectorLayer(this, message);
    if (!message.isEmpty())
        ui->statusbar->showMessage(message, 4000);
}

void MainWindow::on_actionPoint_triggered()
{
    if (!m_digitizeTool || !checkActiveLayer(this, m_layerManager, "Point"))
        return;

    m_digitizeTool->setMode(DigitizeTool::Point);
    m_canvas->setMapTool(m_digitizeTool);
    ui->statusbar->showMessage("Digitize mode: Point (Left-click to place)", 4000);
}

void MainWindow::on_actionLine_triggered()
{
    if (!m_digitizeTool || !checkActiveLayer(this, m_layerManager, "Line"))
        return;

    m_digitizeTool->setMode(DigitizeTool::Line);
    m_canvas->setMapTool(m_digitizeTool);
    ui->statusbar->showMessage("Digitize mode: Line (Left-click points, Right-click to finish)", 4000);
}

void MainWindow::on_actionPolygon_triggered()
{
    if (!m_digitizeTool || !checkActiveLayer(this, m_layerManager, "Polygon"))
        return;

    m_digitizeTool->setMode(DigitizeTool::Polygon);
    m_canvas->setMapTool(m_digitizeTool);
    ui->statusbar->showMessage("Digitize mode: Polygon (Left-click vertices, Right-click to finish)", 4000);
}

void MainWindow::on_actionGoTo_triggered()
{
    double lat = 0.0;
    double lon = 0.0;
    if (m_geoJump->openDialog(this, &lat, &lon))
    {
        ui->statusbar->showMessage(
            QString("Jumped to Lat %1, Lon %2").arg(lat, 0, 'f', 4).arg(lon, 0, 'f', 4), 4000);
    }
}

void MainWindow::on_actionExit_triggered()
{
    close();
}

void MainWindow::on_actionNew_triggered()
{
    if (m_digitizeTool) m_digitizeTool->clear();
    ui->statusbar->showMessage("Cleared", 2000);
}
void MainWindow::on_actionSave_triggered()
{
    QString message;
    m_layerManager->saveActiveLayer(this, message);
    if (!message.isEmpty())
        ui->statusbar->showMessage(message, 4000);
}

