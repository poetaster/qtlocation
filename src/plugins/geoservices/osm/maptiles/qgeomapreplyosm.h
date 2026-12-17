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

#ifndef QGEOMAPREPLYOSM_H
#define QGEOMAPREPLYOSM_H

#include <QtLocation/private/qgeotilespec_p.h>
#include <QtLocation/private/qgeotiledmapreply_p.h>

#include <QtNetwork/QNetworkReply>

QT_BEGIN_NAMESPACE

class QGeoMapReplyOsm : public QGeoTiledMapReply
{
    Q_OBJECT

public:
    explicit QGeoMapReplyOsm(QNetworkReply *reply, const QGeoTileSpec &spec, QObject *parent = 0);
    ~QGeoMapReplyOsm();

    void abort();

    QNetworkReply *networkReply() const;

private Q_SLOTS:
    void replyDestroyed();
    void networkFinished();

private:
    QNetworkReply *m_reply;
};

QT_END_NAMESPACE

#endif // QGEOMAPREPLYOSM_H
