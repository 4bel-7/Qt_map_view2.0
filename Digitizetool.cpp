#include "DigitizeTool.h"
#include <qgsmapcanvas.h>
#include <qgsmapmouseevent.h>
#include <qgsrubberband.h>

DigitizeTool::DigitizeTool(QgsMapCanvas *canvas)
    : QgsMapTool(canvas)
{
}

void DigitizeTool::setMode(Mode mode)
{
    m_mode = mode;
    clear();
}

DigitizeTool::Mode DigitizeTool::mode() const
{
    return m_mode;
}

void DigitizeTool::clear()
{
    m_points.clear();
    delete m_band;
    m_band = nullptr;
}

QVector<QgsPointXY> DigitizeTool::points() const
{
    return m_points;
}

void DigitizeTool::canvasPressEvent(QgsMapMouseEvent *e)
{
    // Right-click finishes a Line (min 2 points) or Polygon (min 3 points)
    if (e->button() == Qt::RightButton)
    {
        if (m_mode == Line && m_points.size() >= 2)
        {
            const QgsGeometry geom = QgsGeometry::fromPolylineXY(m_points);
            emit featureDigitized(geom);
            clear();
        }
        else if (m_mode == Polygon && m_points.size() >= 3)
        {
            QgsPolygonXY polygon;
            polygon.append(m_points);
            const QgsGeometry geom = QgsGeometry::fromPolygonXY(polygon);
            emit featureDigitized(geom);
            clear();
        }
        return;
    }

    if (e->button() != Qt::LeftButton)
        return;

    const QgsPointXY pt = toMapCoordinates(e->pos());

    // Point mode finishes immediately on a single left-click
    if (m_mode == Point)
    {
        clear();
        emit featureDigitized(QgsGeometry::fromPointXY(pt));
        return;
    }

    // Line / Polygon mode: add vertex to temporary rubber band
    if (!m_band)
    {
        switch (m_mode)
        {
        case Line:
            m_band = new QgsRubberBand(mCanvas, Qgis::GeometryType::Line);
            m_band->setColor(Qt::blue);
            m_band->setWidth(2);
            break;
        case Polygon:
            m_band = new QgsRubberBand(mCanvas, Qgis::GeometryType::Polygon);
            m_band->setColor(QColor(255, 0, 0, 100));
            m_band->setStrokeColor(Qt::red);
            m_band->setWidth(2);
            break;
            default:
            break;
        }
    }

    m_points.append(pt);
    m_band->addPoint(pt);
}