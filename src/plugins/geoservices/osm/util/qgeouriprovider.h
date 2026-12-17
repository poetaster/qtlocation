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

#ifndef QGEOURIPROVIDER_H
#define QGEOURIPROVIDER_H

#include <QtCore/QObject>
#include <QtCore/QMap>
#include <QtCore/QVariant>

QT_BEGIN_NAMESPACE

class QGeoUriProvider : public QObject
{
    Q_OBJECT
public:
    QGeoUriProvider(QObject *parent,
                    const QMap<QString, QVariant> &params,
                    const QString &uriParamName,
                    const QString &defaultUri);
    ~QGeoUriProvider();

    QString getCurrentHost() const;

private:
    QMap<QString, QVariant> m_params;
    QString m_uriParamName;
    QString m_defaultUri;
};

QT_END_NAMESPACE

#endif // QGEOURIPROVIDER_H
