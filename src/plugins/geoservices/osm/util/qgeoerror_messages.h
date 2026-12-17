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

#ifndef QGEOERROR_MESSAGES_H
#define QGEOERROR_MESSAGES_H

#include <QString>

QT_BEGIN_NAMESPACE

#define GEO_OSM_ERROR_STRINGS "QtLocationQML"
#define GEO_OSM_SAVING_PLACE_NOT_SUPPORTED \
    QT_TRANSLATE_NOOP(GEO_OSM_ERROR_STRINGS, "Saving place is not supported by the OSM provider.")

#define GEO_OSM_PARSING_ERROR \
    QT_TRANSLATE_NOOP(GEO_OSM_ERROR_STRINGS, "Error while parsing data. Invalid format received from the OSM provider.")

#define GEO_OSM_NETWORK_ERROR \
    QT_TRANSLATE_NOOP(GEO_OSM_ERROR_STRINGS, "Error while sending/receiving data to/from the OSM provider.")

#define GEO_OSM_CANCEL_ERROR \
    QT_TRANSLATE_NOOP(GEO_OSM_ERROR_STRINGS, "Canceled the request to the OSM provider.")

QT_END_NAMESPACE

#endif // QGEOERROR_MESSAGES_H
