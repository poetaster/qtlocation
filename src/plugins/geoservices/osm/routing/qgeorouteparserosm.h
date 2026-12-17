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

#ifndef QGEOROUTEPARSEROSM_H
#define QGEOROUTEPARSEROSM_H

#include <QtCore/QList>
#include <QtCore/QString>

QT_BEGIN_NAMESPACE

class QIODevice;
class QGeoRoute;

// Parses OSRM (/viaroute) JSON responses into a list of routes,
// including geometry decoding (encoded polyline), maneuver
// directions and human-readable instruction text.
class QGeoRouteParserOsm
{
public:
    QGeoRouteParserOsm();

    bool parse(QIODevice *source);

    QList<QGeoRoute> results() const;
    QString errorString() const;

private:
    QList<QGeoRoute> m_results;
    QString m_errorString;
};

QT_END_NAMESPACE

#endif // QGEOROUTEPARSEROSM_H
