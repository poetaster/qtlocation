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

#ifndef QGEOCODEJSONPARSEROSM_H
#define QGEOCODEJSONPARSEROSM_H

#include <QtCore/QString>
#include <QtCore/QList>
#include <QtCore/QJsonDocument>

QT_BEGIN_NAMESPACE

class QIODevice;
class QGeoLocation;

// Parses the Nominatim (OpenStreetMap) JSON responses for both
// forward geocoding (/search, array of results) and reverse
// geocoding (/reverse, single result object).
class QGeoCodeJsonParserOsm
{
public:
    QGeoCodeJsonParserOsm();
    ~QGeoCodeJsonParserOsm();

    bool parse(QIODevice *source);

    QList<QGeoLocation> results() const;
    QString errorString() const;

private:
    QJsonDocument m_document;
    QList<QGeoLocation> m_results;
    QString m_errorString;
};

QT_END_NAMESPACE

#endif // QGEOCODEJSONPARSEROSM_H
