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

#include "routing/qgeoroutingmanagerengineosm.h"
#include "routing/qgeoroutereplyosm.h"
#include "util/qgeonetworkaccessmanager.h"
#include "util/qgeouriprovider.h"
#include "util/qgeouriconstants.h"

#include <QtCore/QUrl>
#include <QtCore/QUrlQuery>
#include <QtNetwork/QNetworkRequest>
#include <QtPositioning/QGeoCoordinate>

QT_BEGIN_NAMESPACE

QGeoRoutingManagerEngineOsm::QGeoRoutingManagerEngineOsm(QGeoNetworkAccessManager *networkManager,
                                                          const QMap<QString, QVariant> &parameters,
                                                          QGeoServiceProvider::Error *error,
                                                          QString *errorString)
    : QGeoRoutingManagerEngine(parameters)
    , m_networkManager(networkManager)
    , m_uriProvider(new QGeoUriProvider(this, parameters, PARAM_ROUTER_HOST, ROUTER_DEFAULT_HOST))
{
    Q_ASSERT(networkManager);
    m_networkManager->setParent(this);

    if (parameters.contains(PARAM_USER_AGENT))
        m_userAgent = parameters.value(PARAM_USER_AGENT).toString().toLatin1();
    else
        m_userAgent = "Qt Location based application";

    if (error)
        *error = QGeoServiceProvider::NoError;
    if (errorString)
        errorString->clear();
}

QGeoRoutingManagerEngineOsm::~QGeoRoutingManagerEngineOsm()
{
}

QGeoRouteReply *QGeoRoutingManagerEngineOsm::calculateRoute(const QGeoRouteRequest &request)
{
    QNetworkRequest networkRequest;
    networkRequest.setRawHeader("User-Agent", m_userAgent);

    QUrl url(QStringLiteral("https://") + m_uriProvider->getCurrentHost() + ROUTER_VIA_ROUTE_PATH);
    QUrlQuery query;

    query.addQueryItem(QStringLiteral("instructions"), QStringLiteral("true"));

    foreach (const QGeoCoordinate &c, request.waypoints()) {
        query.addQueryItem(QStringLiteral("loc"),
                           QString::number(c.latitude()) + QLatin1Char(',') + QString::number(c.longitude()));
    }

    url.setQuery(query);
    networkRequest.setUrl(url);

    QGeoRouteReplyOsm *routeReply = new QGeoRouteReplyOsm(m_networkManager->get(networkRequest), request, this);

    connect(routeReply, &QGeoRouteReplyOsm::finished, this, &QGeoRoutingManagerEngineOsm::routesFinished);
    connect(routeReply, static_cast<void (QGeoRouteReply::*)(QGeoRouteReply::Error, const QString &)>(&QGeoRouteReplyOsm::error),
            this, &QGeoRoutingManagerEngineOsm::routesError);

    return routeReply;
}

void QGeoRoutingManagerEngineOsm::routesFinished()
{
    QGeoRouteReply *reply = qobject_cast<QGeoRouteReply *>(sender());
    if (!reply)
        return;

    if (receivers(SIGNAL(finished(QGeoRouteReply*))) == 0) {
        reply->deleteLater();
        return;
    }

    emit finished(reply);
}

void QGeoRoutingManagerEngineOsm::routesError(QGeoRouteReply::Error error, const QString &errorString)
{
    QGeoRouteReply *reply = qobject_cast<QGeoRouteReply *>(sender());
    if (!reply)
        return;

    if (receivers(SIGNAL(error(QGeoRouteReply *, QGeoRouteReply::Error, QString))) == 0) {
        reply->deleteLater();
        return;
    }

    emit this->error(reply, error, errorString);
}

QT_END_NAMESPACE
