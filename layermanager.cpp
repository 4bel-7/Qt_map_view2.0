#include "layermanager.h"
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QStringList>
#include <qgsfeature.h>
#include <qgsgeometry.h>
#include <qgsproject.h>
#include <qgsrasterlayer.h>
#include <qgsvectorfilewriter.h>

LayerManager::LayerManager(QgsMapCanvas *canvas, QObject *parent)
    : QObject(parent), m_canvas(canvas)
{
}

bool LayerManager::isVectorFile(const QString &path) const
{
    const QStringList vectorTypes = { "shp", "geojson", "kml" };
    return vectorTypes.contains(QFileInfo(path).suffix().toLower());
}

QgsVectorLayer *LayerManager::activeLayer() const
{
    return m_activeLayer;
}

QString LayerManager::activeGeometryName() const
{
    return m_activeLayer ? m_activeGeometry : QString();
}

bool LayerManager::loadFile(const QString &path, QString &message)
{
    const QFileInfo info(path);
    if (path.isEmpty() || !info.exists())
    {
        message = "File not found: " + info.fileName();
        return false;
    }

    const QString name = info.completeBaseName();
    const bool isVector = isVectorFile(path);

    QgsMapLayer *layer = isVector
                             ? static_cast<QgsMapLayer *>(new QgsVectorLayer(path, name, "ogr"))
                             : static_cast<QgsMapLayer *>(new QgsRasterLayer(path, name, "gdal"));

    if (!layer || !layer->isValid())
    {
        delete layer;
        message = "Could not open: " + info.fileName();
        return false;
    }

    const bool firstLayer = m_canvas->layers().isEmpty();
    QgsProject::instance()->addMapLayer(layer);

    if (firstLayer && layer->crs().isValid())
        m_canvas->setDestinationCrs(layer->crs());

    QList<QgsMapLayer *> layers = m_canvas->layers();
    if (isVector)
        layers.prepend(layer);
    else
        layers.append(layer);

    m_canvas->setLayers(layers);
    m_canvas->zoomToFullExtent();
    m_canvas->refresh();

    message = "Opened: " + name;
    return true;
}

bool LayerManager::openFile(QWidget *parent, QString &message)
{
    const QString filter = "GIS files (*.tif *.tiff *.shp *.geojson *.kml);;"
                           "Raster (*.tif *.tiff);;"
                           "Vector (*.shp *.geojson *.kml);;"
                           "All files (*.*)";

    const QString path = QFileDialog::getOpenFileName(parent, "Open File", QString(), filter);
    if (path.isEmpty())
    {
        message.clear();
        return false;
    }

    return loadFile(path, message);
}

bool LayerManager::createMemoryLayer(const QString &name, const QString &geometryType, QString &message)
{
    const QString trimmedName = name.trimmed();
    if (trimmedName.isEmpty())
    {
        message = "Layer name cannot be empty.";
        return false;
    }

    // QGIS memory provider expects "LineString" for line layers
    const QString uriGeom = (geometryType == "Line") ? "LineString" : geometryType;

    QString crsId = m_canvas->mapSettings().destinationCrs().authid();
    if (crsId.isEmpty())
        crsId = "EPSG:4326";

    auto *layer = new QgsVectorLayer(uriGeom + "?crs=" + crsId, trimmedName, "memory");
    if (!layer || !layer->isValid())
    {
        delete layer;
        message = "Could not create vector layer.";
        return false;
    }

    const bool firstLayer = m_canvas->layers().isEmpty();
    QgsProject::instance()->addMapLayer(layer);

    if (firstLayer && layer->crs().isValid())
        m_canvas->setDestinationCrs(layer->crs());

    QList<QgsMapLayer *> layers = m_canvas->layers();
    layers.prepend(layer);
    m_canvas->setLayers(layers);
    m_canvas->refresh();

    m_activeLayer = layer;
    m_activeGeometry = (geometryType == "LineString") ? "Line" : geometryType;
    m_savedPath.clear();
    m_savedDriver.clear();

    message = "Created active layer: " + trimmedName + " (" + geometryType + ")";
    return true;
}

bool LayerManager::createVectorLayer(QWidget *parent, QString &message)
{
    QDialog dlg(parent);
    dlg.setWindowTitle("Create Vector Layer");

    QFormLayout form(&dlg);
    auto *nameEdit = new QLineEdit("New Layer", &dlg);
    nameEdit->selectAll();

    auto *geomCombo = new QComboBox(&dlg);
    geomCombo->addItems({ "Point", "Line", "Polygon" });

    form.addRow("Layer Name:", nameEdit);
    form.addRow("Geometry Type:", geomCombo);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    form.addRow(buttons);

    QObject::connect(buttons, &QDialogButtonBox::accepted, &dlg, [&]() {
        if (nameEdit->text().trimmed().isEmpty())
        {
            QMessageBox::warning(&dlg, "Invalid Name", "Please enter a layer name.");
            nameEdit->setFocus();
            return;
        }
        dlg.accept();
    });
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    nameEdit->setFocus();

    if (dlg.exec() != QDialog::Accepted)
    {
        message.clear();
        return false;
    }

    return createMemoryLayer(nameEdit->text(), geomCombo->currentText(), message);
}

bool LayerManager::addFeature(const QgsGeometry &geometry, QString &message)
{
    if (!m_activeLayer)
    {
        message = "Create a vector layer first.";
        return false;
    }

    if (geometry.isNull() || geometry.isEmpty())
    {
        message = "Cannot save an empty shape.";
        return false;
    }

    QgsFeature feature(m_activeLayer->fields());
    feature.setGeometry(geometry);

    if (!m_activeLayer->dataProvider()->addFeatures(QgsFeatureList() << feature))
    {
        message = "Failed to save feature to " + m_activeLayer->name();
        return false;
    }

    m_activeLayer->updateExtents();
    m_activeLayer->triggerRepaint();
    m_canvas->refresh();

    message = "Saved " + activeGeometryName() + " to " + m_activeLayer->name();
    return true;
}

bool LayerManager::saveActiveLayer(QWidget *parent, QString &message)
{
    if (!m_activeLayer)
    {
        message = "No active vector layer to save.";
        QMessageBox::warning(parent, "Nothing to Save",
                             "Create a vector layer first (File → Create Vector Layer).");
        return false;
    }

    if (m_activeLayer->featureCount() == 0)
    {
        message = "Active layer has no features to save.";
        QMessageBox::warning(parent, "Empty Layer",
                             "Digitize at least one feature before saving.");
        return false;
    }

    if (m_savedPath.isEmpty())
    {
        QString selectedFilter;
        const QString filter = "ESRI Shapefile (*.shp);;"
                               "GeoJSON (*.geojson);;"
                               "KML (*.kml)";

        QString path = QFileDialog::getSaveFileName(
            parent, "Save Vector Layer", m_activeLayer->name(), filter, &selectedFilter);

        if (path.isEmpty())
        {
            message.clear();
            return false;
        }

        QString driver = "ESRI Shapefile";
        if (selectedFilter.contains("GeoJSON") || path.endsWith(".geojson", Qt::CaseInsensitive))
        {
            driver = "GeoJSON";
            if (!path.endsWith(".geojson", Qt::CaseInsensitive))
                path += ".geojson";
        }
        else if (selectedFilter.contains("KML") || path.endsWith(".kml", Qt::CaseInsensitive))
        {
            driver = "KML";
            if (!path.endsWith(".kml", Qt::CaseInsensitive))
                path += ".kml";
        }
        else if (!path.endsWith(".shp", Qt::CaseInsensitive))
        {
            path += ".shp";
        }

        m_savedPath = path;
        m_savedDriver = driver;
    }

    QgsVectorFileWriter::SaveVectorOptions options;
    options.driverName = m_savedDriver;
    options.fileEncoding = "UTF-8";
    options.actionOnExistingFile = QgsVectorFileWriter::CreateOrOverwriteFile;

    QString errorMessage;
    const QgsVectorFileWriter::WriterError err = QgsVectorFileWriter::writeAsVectorFormatV3(
        m_activeLayer,
        m_savedPath,
        QgsProject::instance()->transformContext(),
        options,
        &errorMessage);

    if (err != QgsVectorFileWriter::NoError)
    {
        m_savedPath.clear();
        m_savedDriver.clear();
        message = "Save failed: " + errorMessage;
        QMessageBox::critical(parent, "Save Failed", message);
        return false;
    }

    message = "Saved to " + QFileInfo(m_savedPath).fileName();
    return true;
}