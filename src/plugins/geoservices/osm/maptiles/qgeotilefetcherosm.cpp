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

#include "qgeotilefetcherosm.h"
#include "qgeomapreplyosm.h"

#include "util/qgeonetworkaccessmanager.h"
#include "util/qgeouriprovider.h"
#include "util/qgeouriconstants.h"

#include <QtLocation/private/qgeotilespec_p.h>

#include <QDebug>
#include <QUrl>

QT_BEGIN_NAMESPACE

QGeoTileFetcherOsm::QGeoTileFetcherOsm(
        const QMap<QString, QVariant> &parameters,
        QGeoNetworkAccessManager *networkManager,
        QGeoTiledMappingManagerEngine *engine,
        const QSize &tileSize)
        : QGeoTileFetcher(engine)
        , m_networkManager(networkManager)
        , m_parameters(parameters)
        , m_tileSize(tileSize)
        , m_userAgent(QStringLiteral("Qt Location based application").toLatin1())
        , m_osmUriProvider(new QGeoUriProvider(this, parameters, PARAM_OSM_TILE_HOST, OSM_TILE_DEFAULT_HOST))
        , m_opentopoUriProvider(new QGeoUriProvider(this, parameters, PARAM_OPENTOPO_TILE_HOST, OPENTOPO_TILE_DEFAULT_HOST))
{
    Q_ASSERT(networkManager);
    m_networkManager->setParent(this);

    if (parameters.contains(PARAM_USER_AGENT))
        m_userAgent = parameters.value(PARAM_USER_AGENT).toString().toLatin1();
}

QGeoTileFetcherOsm::~QGeoTileFetcherOsm() {}

QGeoTiledMapReply *QGeoTileFetcherOsm::getTileImage(const QGeoTileSpec &spec)
{
    QString rawRequest = getRequestString(spec);
    if (rawRequest.isEmpty())
        return 0;

    QNetworkRequest netRequest((QUrl(rawRequest)));
    netRequest.setRawHeader("User-Agent", m_userAgent);

    return new QGeoMapReplyOsm(m_networkManager->get(netRequest), spec);
}

QString QGeoTileFetcherOsm::getRequestString(const QGeoTileSpec &spec) const
{
    static const QString https("https://");
    static const QChar slash('/');

    QString host;
    switch (spec.mapId()) {
    case 1:
        // OpenStreetMap street map
        host = m_osmUriProvider->getCurrentHost();
        break;
    case 2:
        // OpenTopoMap topographical map
        host = m_opentopoUriProvider->getCurrentHost();
        break;
    default:
        qWarning() << "QGeoTileFetcherOsm::getRequestString() Unknown map id" << spec.mapId();
        return QString();
    }

    QString requestString = https;
    requestString += host;
    requestString += slash;
    requestString += QString::number(spec.zoom());
    requestString += slash;
    requestString += QString::number(spec.x());
    requestString += slash;
    requestString += QString::number(spec.y());
    requestString += QStringLiteral(".png");

    return requestString;
}

QT_END_NAMESPACE
