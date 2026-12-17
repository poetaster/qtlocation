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

#ifndef QGEOCODEREPLYOSM_H
#define QGEOCODEREPLYOSM_H

#include <QtLocation/QGeoCodeReply>

#include <QtNetwork/QNetworkReply>

QT_BEGIN_NAMESPACE

class QGeoCodeReplyOsm : public QGeoCodeReply
{
    Q_OBJECT
public:
    explicit QGeoCodeReplyOsm(QNetworkReply *reply, QObject *parent = 0);
    ~QGeoCodeReplyOsm();

    void abort();

private Q_SLOTS:
    void networkFinished();

private:
    QNetworkReply *m_reply;
};

QT_END_NAMESPACE

#endif // QGEOCODEREPLYOSM_H
