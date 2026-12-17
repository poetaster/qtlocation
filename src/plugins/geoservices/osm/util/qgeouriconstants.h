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

#ifndef QGEOURICONSTANTS_H
#define QGEOURICONSTANTS_H

#include <QtCore/QString>

QT_BEGIN_NAMESPACE

// User-overridable host parameter names
const QString PARAM_GEOCODER_HOST = QStringLiteral("geocoder.host");
const QString PARAM_ROUTER_HOST = QStringLiteral("router.host");
const QString PARAM_OSM_TILE_HOST = QStringLiteral("osm.tile.host");
const QString PARAM_OPENTOPO_TILE_HOST = QStringLiteral("opentopomap.tile.host");
const QString PARAM_USER_AGENT = QStringLiteral("useragent");

// Default host names
const QString GEOCODER_DEFAULT_HOST = QStringLiteral("nominatim.openstreetmap.org");
const QString ROUTER_DEFAULT_HOST = QStringLiteral("router.project-osrm.org");
const QString OSM_TILE_DEFAULT_HOST = QStringLiteral("tile.openstreetmap.org");
const QString OPENTOPO_TILE_DEFAULT_HOST = QStringLiteral("c.tile.opentopomap.org");

// Request path fragments
const QString GEOCODER_SEARCH_PATH = QStringLiteral("/search");
const QString GEOCODER_REVERSE_PATH = QStringLiteral("/reverse");
// Modern OSRM route API: /route/v1/{profile}/{lon1},{lat1};{lon2},{lat2};...
const QString ROUTER_ROUTE_PATH = QStringLiteral("/route/v1/");

QT_END_NAMESPACE

#endif // QGEOURICONSTANTS_H
