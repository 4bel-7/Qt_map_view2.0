#ifndef GEOJUMP_H
#define GEOJUMP_H

#include <QObject>
#include <qgsmapcanvas.h>
#include <qgsmapcanvasitem.h>
#include <qgspointxy.h>
#include <QKeyEvent>

class QWidget;

class PinMarker : public QgsMapCanvasItem
{
public:
    explicit PinMarker(QgsMapCanvas *canvas);
    void setCenter(const QgsPointXY &point);
    void updatePosition()override;
    QRectF boundingRect() const override;
    void paint(QPainter *painter)override;
private:
    QgsPointXY m_center;
};

class GeoJump : public QObject
{
    Q_OBJECT
public:
    explicit GeoJump(QgsMapCanvas *canvas,QObject *parent = nullptr);
    bool jumpTo(double lat, double lon);
    bool openDialog(QWidget *parent = nullptr,double *outLat = nullptr,double *outLon =nullptr);

private:
    QgsPointXY latlonToCanvas(double lat,double lon)const;
    QgsMapCanvas *m_canvas=nullptr;
    PinMarker *m_pin = nullptr;

signals:
};

#endif // GEOJUMP_H