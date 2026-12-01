#ifndef LAYERMANAGER_H
#define LAYERMANAGER_H

#include <QObject>
#include <QString>
#include <qgsgeometry.h>
#include <qgsmapcanvas.h>
#include <qgsvectorlayer.h>

class QWidget;

class LayerManager : public QObject
{
    Q_OBJECT
public:
    explicit LayerManager(QgsMapCanvas *canvas, QObject *parent = nullptr);

    bool loadFile(const QString &path, QString &message);
    bool openFile(QWidget *parent, QString &message);
    bool createMemoryLayer(const QString &name, const QString &geometryType, QString &message);
    bool createVectorLayer(QWidget *parent, QString &message);

    QgsVectorLayer *activeLayer() const;
    QString activeGeometryName() const;

    bool addFeature(const QgsGeometry &geometry, QString &message);
    bool saveActiveLayer(QWidget *parent, QString &message);

private:
    bool isVectorFile(const QString &path) const;

    QgsMapCanvas *m_canvas = nullptr;
    QgsVectorLayer *m_activeLayer = nullptr;
    QString m_activeGeometry;
    QString m_savedPath;
    QString m_savedDriver;
};

#endif // LAYERMANAGER_H