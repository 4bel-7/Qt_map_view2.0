#ifndef DIGITIZETOOL_H
#define DIGITIZETOOL_H

#include <QVector>
#include <qgsgeometry.h>
#include <qgsmaptool.h>
#include <qgspointxy.h>

class QgsMapCanvas;
class QgsRubberBand;
class QgsMapMouseEvent;

class DigitizeTool : public QgsMapTool
{
    Q_OBJECT
public:
    enum Mode { Point, Line, Polygon };

    explicit DigitizeTool(QgsMapCanvas *canvas);

    void setMode(Mode mode);
    Mode mode() const;
    QVector<QgsPointXY> points() const;
    void clear();

signals:
    void featureDigitized(const QgsGeometry &geometry);

protected:
    void canvasPressEvent(QgsMapMouseEvent *e) override;

private:
    Mode m_mode = Point;
    QVector<QgsPointXY> m_points;
    QgsRubberBand *m_band = nullptr;
};

#endif // DIGITIZETOOL_H