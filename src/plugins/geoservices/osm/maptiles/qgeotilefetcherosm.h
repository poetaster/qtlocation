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

#ifndef QGEOTILEFETCHEROSM_H
#define QGEOTILEFETCHEROSM_H

#include <QtLocation/private/qgeotilefetcher_p.h>

#include <QtCore/QMap>
#include <QtCore/QVariant>
#include <QtCore/QString>
#include <QtCore/QByteArray>

QT_BEGIN_NAMESPACE

class QGeoTiledMapReply;
class QGeoTileSpec;
class QGeoTiledMappingManagerEngine;
class QGeoNetworkAccessManager;
class QGeoUriProvider;

class QGeoTileFetcherOsm : public QGeoTileFetcher
{
    Q_OBJECT

public:
    QGeoTileFetcherOsm(
            const QMap<QString, QVariant> &parameters,
            QGeoNetworkAccessManager *networkManager,
            QGeoTiledMappingManagerEngine *engine,
            const QSize &tileSize);
    ~QGeoTileFetcherOsm();

    QGeoTiledMapReply *getTileImage(const QGeoTileSpec &spec);

private:
    Q_DISABLE_COPY(QGeoTileFetcherOsm)

    QString getRequestString(const QGeoTileSpec &spec) const;

    QGeoNetworkAccessManager *m_networkManager;
    QMap<QString, QVariant> m_parameters;
    QSize m_tileSize;
    QByteArray m_userAgent;
    QGeoUriProvider *m_osmUriProvider;
    QGeoUriProvider *m_opentopoUriProvider;
};

QT_END_NAMESPACE

#endif // QGEOTILEFETCHEROSM_H
