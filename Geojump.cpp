#include "Geojump.h"
#include <QPainter>
#include <QPainterPath>
#include <qgsproject.h>
#include <qgscoordinatetransform.h>
#include <qgscoordinatereferencesystem.h>
#include <qgsexception.h>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleValidator>
#include <QDialogButtonBox>

GeoJump::GeoJump(QgsMapCanvas *canvas,QObject *parent)
    : QObject(parent) , m_canvas(canvas)
{
}

QgsPointXY GeoJump::latlonToCanvas(double lat,double lon)const
{
    QgsPointXY p(lon , lat);
    QgsCoordinateReferenceSystem destCrs = m_canvas->mapSettings().destinationCrs();
    if(!destCrs.isValid())
        destCrs = QgsProject::instance()->crs();
    if(!destCrs.isValid())
        return p;

    QgsCoordinateTransform xf(destCrs.toGeographicCrs(),destCrs,QgsProject::instance());

    return xf.transform(p);
}

bool GeoJump::jumpTo(double lat,double lon)
{
    try {
        QgsPointXY target = latlonToCanvas(lat,lon);
        if(!m_pin) m_pin = new PinMarker(m_canvas);
        m_pin->setCenter(target);
        m_canvas->setCenter(target);
        m_canvas->zoomScale(3500000);
        m_canvas->refresh();
        return true;
    } catch (const QgsException &)
    {
        return false;
    }
}

bool GeoJump::openDialog(QWidget *parent, double *outLat, double *outLon)
{
    QDialog dlg(parent);
    dlg.setWindowTitle("GeoJump");

    QFormLayout *layout = new QFormLayout(&dlg);

    QLineEdit *latEdit = new QLineEdit(&dlg);
    latEdit->setPlaceholderText("-90.0 to 90.0");
    auto *latValidator = new QDoubleValidator(-90.0, 90.0, 6, latEdit);
    latValidator->setNotation(QDoubleValidator::StandardNotation);
    latEdit->setValidator(latValidator);

    QLineEdit *lonEdit = new QLineEdit(&dlg);
    lonEdit->setPlaceholderText("-180.0 to 180.0");
    auto *lonValidator = new QDoubleValidator(-180.0, 180.0, 6, lonEdit);
    lonValidator->setNotation(QDoubleValidator::StandardNotation);
    lonEdit->setValidator(lonValidator);

    layout->addRow("Latitude:", latEdit);
    layout->addRow("Longitude:", lonEdit);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    layout->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    latEdit->setFocus();


    while (dlg.exec() == QDialog::Accepted)
    {
        bool okLat = false;
        bool okLon = false;
        const double lat = latEdit->text().trimmed().toDouble(&okLat);
        const double lon = lonEdit->text().trimmed().toDouble(&okLon);

        if (!okLat || !okLon || lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0)
        {
            QMessageBox::warning(&dlg, "Invalid Coordinates",
                                 "Enter valid Latitude (-90 to 90) and Longitude (-180 to 180).");
            continue;
        }

        if (jumpTo(lat, lon))
        {
            if (outLat) *outLat = lat;
            if (outLon) *outLon = lon;
            return true;
        }

        QMessageBox::warning(&dlg, "GeoJump",
                             "These coordinates cannot be shown in this map.");
        return false;
    }

    return false;
}

PinMarker::PinMarker(QgsMapCanvas *canvas) :QgsMapCanvasItem(canvas)
{}
void PinMarker::setCenter(const QgsPointXY &point)
{
    m_center = point;updatePosition();
    update();
}
void PinMarker::updatePosition()
{
    setPos(toCanvasCoordinates(m_center));
}
QRectF PinMarker::boundingRect() const
{
    return QRectF(-12,-34,24,34);
}

void PinMarker::paint(QPainter *painter)
{
    painter->setRenderHint(QPainter::Antialiasing);

    QPainterPath path;
    path.moveTo(0,0);
    path.cubicTo(-12,-16,-12,-32,0,-32);
    path.cubicTo(12,-32,12,-16,0,0);

    painter->setPen(QPen(QColor("#B31412"),1.5));
    painter->setBrush(QColor("#EA4335"));
    painter->drawPath(path);

    painter->setPen(Qt::NoPen);
    painter->setBrush(Qt::white);
    painter->drawEllipse(QPointF(0,-21),4,4);
} //GEOJUMP_CPP