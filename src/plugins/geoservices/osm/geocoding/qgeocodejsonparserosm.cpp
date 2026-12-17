/*
 * Copyright (C) 2026 Jolla Ltd. and/or its affiliates.
 *
 * Contact: Jolla Ltd. Contact at: https://www.jolla.com/contact
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License version 2.1 of the License.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "geocoding/qgeocodejsonparserosm.h"

#include <QtPositioning/QGeoAddress>
#include <QtPositioning/QGeoCoordinate>
#include <QtPositioning/QGeoLocation>
#include <QtPositioning/QGeoRectangle>

#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonParseError>
#include <QtCore/QIODevice>

QT_BEGIN_NAMESPACE


namespace {

QGeoAddress addressFromObject(const QJsonObject &object)
{
    QJsonObject ao = object.value(QStringLiteral("address")).toObject();

    QGeoAddress address;
    address.setText(object.value(QStringLiteral("display_name")).toString());
    address.setCountry(ao.value(QStringLiteral("country")).toString());
    address.setCountryCode(ao.value(QStringLiteral("country_code")).toString());
    address.setState(ao.value(QStringLiteral("state")).toString());
    address.setCity(ao.value(QStringLiteral("city")).toString());
    address.setDistrict(ao.value(QStringLiteral("suburb")).toString());
    address.setPostalCode(ao.value(QStringLiteral("postcode")).toString());
    address.setStreet(ao.value(QStringLiteral("road")).toString());

    return address;
}

} // namespace

QGeoCodeJsonParserOsm::QGeoCodeJsonParserOsm()
{
}

QGeoCodeJsonParserOsm::~QGeoCodeJsonParserOsm()
{
}

bool QGeoCodeJsonParserOsm::parse(QIODevice *source)
{
    if (source == 0) {
        m_errorString = QStringLiteral("Invalid input device");
        return false;
    }

    QJsonParseError parseError;
    m_document = QJsonDocument::fromJson(source->readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        m_errorString = QStringLiteral("Invalid JSON data: ") + parseError.errorString();
        return false;
    }

    if (m_document.isObject()) {
        // Nominatim /reverse returns a single result object
        QJsonObject object = m_document.object();

        QGeoCoordinate coordinate;
        coordinate.setLatitude(object.value(QStringLiteral("lat")).toString().toDouble());
        coordinate.setLongitude(object.value(QStringLiteral("lon")).toString().toDouble());

        if (!coordinate.isValid()) {
            m_errorString = QStringLiteral("Missing or invalid coordinates in response");
            return false;
        }

        QGeoLocation location;
        location.setCoordinate(coordinate);
        location.setAddress(addressFromObject(object));
        m_results.append(location);
    } else if (m_document.isArray()) {
        // Nominatim /search returns an array of results
        QJsonArray results = m_document.array();

        for (int i = 0; i < results.count(); ++i) {
            if (!results.at(i).isObject())
                continue;

            QJsonObject object = results.at(i).toObject();

            QGeoCoordinate coordinate;
            coordinate.setLatitude(object.value(QStringLiteral("lat")).toString().toDouble());
            coordinate.setLongitude(object.value(QStringLiteral("lon")).toString().toDouble());

            if (!coordinate.isValid())
                continue;

            QGeoRectangle rectangle;

            if (object.contains(QStringLiteral("boundingbox"))) {
                QJsonArray a = object.value(QStringLiteral("boundingbox")).toArray();
                if (a.count() == 4) {
                    rectangle.setTopLeft(QGeoCoordinate(a.at(1).toString().toDouble(),
                                                        a.at(2).toString().toDouble()));
                    rectangle.setBottomRight(QGeoCoordinate(a.at(0).toString().toDouble(),
                                                            a.at(3).toString().toDouble()));
                }
            }

            QGeoLocation location;
            location.setCoordinate(coordinate);
            location.setBoundingBox(rectangle);
            location.setAddress(addressFromObject(object));
            m_results.append(location);
        }
    } else {
        m_errorString = QStringLiteral("Unexpected JSON document type in response");
        return false;
    }

    return true;
}

QList<QGeoLocation> QGeoCodeJsonParserOsm::results() const
{
    return m_results;
}

QString QGeoCodeJsonParserOsm::errorString() const
{
    return m_errorString;
}

QT_END_NAMESPACE
