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

#include "qgeomapreplyosm.h"

#include <QNetworkAccessManager>
#include <QNetworkCacheMetaData>
#include <QDateTime>

QT_BEGIN_NAMESPACE

QGeoMapReplyOsm::QGeoMapReplyOsm(QNetworkReply *reply, const QGeoTileSpec &spec, QObject *parent)
        : QGeoTiledMapReply(spec, parent)
        , m_reply(reply)
{
    m_reply->setParent(this);

    connect(m_reply, &QNetworkReply::finished,
            this, &QGeoMapReplyOsm::networkFinished);

    connect(m_reply, &QObject::destroyed,
            this, &QGeoMapReplyOsm::replyDestroyed);
}

QGeoMapReplyOsm::~QGeoMapReplyOsm()
{
}

QNetworkReply *QGeoMapReplyOsm::networkReply() const
{
    return m_reply;
}

void QGeoMapReplyOsm::abort()
{
    if (m_reply)
        m_reply->abort();
}

void QGeoMapReplyOsm::replyDestroyed()
{
    m_reply = 0;
}

void QGeoMapReplyOsm::networkFinished()
{
    if (!m_reply)
        return;

    if (m_reply->error() != QNetworkReply::NoError) {
        if (m_reply->error() != QNetworkReply::OperationCanceledError) {
            setError(QGeoTiledMapReply::CommunicationError, m_reply->errorString());
        }
    } else {
        setMapImageData(m_reply->readAll());
        setMapImageFormat(QStringLiteral("png"));
    }

    setFinished(true);
    m_reply->deleteLater();
    m_reply = 0;
}

QT_END_NAMESPACE
