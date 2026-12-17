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

#include "routing/qgeorouteparserosm.h"

#include <QtCore/QByteArray>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonValue>
#include <QtCore/QIODevice>
#include <QtCore/QCoreApplication>

#include <QtLocation/QGeoRoute>
#include <QtLocation/QGeoRouteSegment>
#include <QtLocation/QGeoManeuver>

#include <QtPositioning/QGeoCoordinate>

#include <QDebug>

QT_BEGIN_NAMESPACE

namespace {

QString tr(const char *sourceText)
{
    return QCoreApplication::translate("QGeoRouteReplyOsm", sourceText);
}

// OSRM returns geometry as GeoJSON "coordinates" arrays whose elements are
// [longitude, latitude] pairs (the reverse of QGeoCoordinate's order).
QList<QGeoCoordinate> parseGeoJsonCoordinates(const QJsonValue &coordinatesValue)
{
    QList<QGeoCoordinate> path;
    const QJsonArray coordinates = coordinatesValue.toArray();
    for (const QJsonValue &coordinateValue : coordinates) {
        const QJsonArray coordinate = coordinateValue.toArray();
        if (coordinate.size() < 2)
            continue;
        const double longitude = coordinate.at(0).toDouble();
        const double latitude = coordinate.at(1).toDouble();
        path.append(QGeoCoordinate(latitude, longitude));
    }
    return path;
}

QGeoManeuver::InstructionDirection maneuverDirection(const QString &type, const QString &modifier)
{
    if (type == QLatin1String("depart") || type == QLatin1String("arrive"))
        return QGeoManeuver::NoDirection;
    if (type == QLatin1String("continue") || type == QLatin1String("new name"))
        return QGeoManeuver::DirectionForward;

    if (modifier == QLatin1String("straight"))
        return QGeoManeuver::DirectionForward;
    if (modifier == QLatin1String("left"))
        return QGeoManeuver::DirectionLeft;
    if (modifier == QLatin1String("right"))
        return QGeoManeuver::DirectionRight;
    if (modifier == QLatin1String("slight left"))
        return QGeoManeuver::DirectionBearLeft;
    if (modifier == QLatin1String("slight right"))
        return QGeoManeuver::DirectionBearRight;
    if (modifier == QLatin1String("sharp left"))
        return QGeoManeuver::DirectionHardLeft;
    if (modifier == QLatin1String("sharp right"))
        return QGeoManeuver::DirectionHardRight;
    if (modifier == QLatin1String("uturn"))
        return QGeoManeuver::DirectionUTurnLeft;

    return QGeoManeuver::NoDirection;
}

QString maneuverInstructionText(const QString &type, const QString &modifier, const QString &name)
{
    if (type == QLatin1String("depart"))
        return name.isEmpty() ? tr("Head out.") : tr("Head out onto %1.").arg(name);

    if (type == QLatin1String("arrive"))
        return tr("You have arrived at your destination.");

    if (type == QLatin1String("continue"))
        return name.isEmpty() ? tr("Continue straight.") : tr("Continue straight onto %1.").arg(name);

    if (type == QLatin1String("new name"))
        return name.isEmpty() ? tr("The road continues.") : tr("Continue onto %1.").arg(name);

    if (type == QLatin1String("roundabout") || type == QLatin1String("rotary"))
        return tr("Enter the roundabout.");

    if (type == QLatin1String("exit roundabout") || type == QLatin1String("exit rotary"))
        return name.isEmpty() ? tr("Exit the roundabout.") : tr("Exit the roundabout onto %1.").arg(name);

    if (type == QLatin1String("merge"))
        return name.isEmpty() ? tr("Merge onto the road.") : tr("Merge onto %1.").arg(name);

    if (type == QLatin1String("on ramp"))
        return name.isEmpty() ? tr("Take the ramp.") : tr("Take the ramp onto %1.").arg(name);

    if (type == QLatin1String("off ramp"))
        return name.isEmpty() ? tr("Take the exit.") : tr("Take the exit onto %1.").arg(name);

    if (type == QLatin1String("fork")) {
        if (modifier == QLatin1String("left"))
            return name.isEmpty() ? tr("Keep left at the fork.") : tr("Keep left onto %1.").arg(name);
        if (modifier == QLatin1String("right"))
            return name.isEmpty() ? tr("Keep right at the fork.") : tr("Keep right onto %1.").arg(name);
        return name.isEmpty() ? tr("Take the fork.") : tr("Take the fork onto %1.").arg(name);
    }

    if (type == QLatin1String("end of road")) {
        if (modifier == QLatin1String("left"))
            return name.isEmpty() ? tr("At the end of the road, turn left.")
                                  : tr("At the end of the road, turn left onto %1.").arg(name);
        if (modifier == QLatin1String("right"))
            return name.isEmpty() ? tr("At the end of the road, turn right.")
                                  : tr("At the end of the road, turn right onto %1.").arg(name);
        return name.isEmpty() ? tr("Continue at the end of the road.")
                              : tr("Continue onto %1.").arg(name);
    }

    if (type == QLatin1String("turn")) {
        if (modifier == QLatin1String("left"))
            return name.isEmpty() ? tr("Turn left.") : tr("Turn left onto %1.").arg(name);
        if (modifier == QLatin1String("right"))
            return name.isEmpty() ? tr("Turn right.") : tr("Turn right onto %1.").arg(name);
        if (modifier == QLatin1String("slight left"))
            return name.isEmpty() ? tr("Turn slightly left.") : tr("Turn slightly left onto %1.").arg(name);
        if (modifier == QLatin1String("slight right"))
            return name.isEmpty() ? tr("Turn slightly right.") : tr("Turn slightly right onto %1.").arg(name);
        if (modifier == QLatin1String("sharp left"))
            return name.isEmpty() ? tr("Make a sharp left turn.") : tr("Make a sharp left turn onto %1.").arg(name);
        if (modifier == QLatin1String("sharp right"))
            return name.isEmpty() ? tr("Make a sharp right turn.") : tr("Make a sharp right turn onto %1.").arg(name);
        if (modifier == QLatin1String("straight"))
            return name.isEmpty() ? tr("Continue straight.") : tr("Continue straight onto %1.").arg(name);
        if (modifier == QLatin1String("uturn"))
            return tr("Make a U-turn.");
        return name.isEmpty() ? tr("Turn.") : tr("Turn onto %1.").arg(name);
    }

    // Fallback for any unrecognised maneuver type.
    return name.isEmpty() ? tr("Continue along the route.") : tr("Continue along %1.").arg(name);
}

QGeoRouteSegment buildSegment(const QJsonObject &step)
{
    QGeoRouteSegment segment;

    const double distance = step.value(QStringLiteral("distance")).toDouble();
    const double duration = step.value(QStringLiteral("duration")).toDouble();
    const QString name = step.value(QStringLiteral("name")).toString();

    const QJsonObject maneuver = step.value(QStringLiteral("maneuver")).toObject();
    const QString type = maneuver.value(QStringLiteral("type")).toString();
    const QString modifier = maneuver.value(QStringLiteral("modifier")).toString();

    segment.setDistance(distance);
    segment.setTravelTime(static_cast<int>(duration));

    QGeoManeuver qManeuver;
    qManeuver.setDirection(maneuverDirection(type, modifier));
    qManeuver.setInstructionText(maneuverInstructionText(type, modifier, name));
    qManeuver.setDistanceToNextInstruction(distance);
    qManeuver.setTimeToNextInstruction(static_cast<int>(duration));

    // maneuver.location is a GeoJSON [longitude, latitude] pair.
    const QJsonArray location = maneuver.value(QStringLiteral("location")).toArray();
    if (location.size() >= 2)
        qManeuver.setPosition(QGeoCoordinate(location.at(1).toDouble(), location.at(0).toDouble()));

    segment.setManeuver(qManeuver);

    // Each step carries its own per-step geometry.
    const QJsonObject stepGeometry = step.value(QStringLiteral("geometry")).toObject();
    segment.setPath(parseGeoJsonCoordinates(stepGeometry.value(QStringLiteral("coordinates"))));

    return segment;
}

QGeoRoute constructRoute(const QJsonObject &route)
{
    QGeoRoute qRoute;

    const double distance = route.value(QStringLiteral("distance")).toDouble();
    const double duration = route.value(QStringLiteral("duration")).toDouble();

    qRoute.setDistance(distance);
    qRoute.setTravelTime(static_cast<int>(duration));

    const QJsonObject geometry = route.value(QStringLiteral("geometry")).toObject();
    const QList<QGeoCoordinate> path = parseGeoJsonCoordinates(geometry.value(QStringLiteral("coordinates")));
    qRoute.setPath(path);

    // Collect the turn-by-turn steps from all legs, in order.
    QJsonArray steps;
    const QJsonArray legs = route.value(QStringLiteral("legs")).toArray();
    for (const QJsonValue &legValue : legs)
        for (const QJsonValue &stepValue : legValue.toObject().value(QStringLiteral("steps")).toArray())
            steps.append(stepValue);

    QGeoRouteSegment firstSegment;
    if (steps.isEmpty()) {
        // No turn-by-turn steps were returned: expose the whole route as a
        // single segment so the route still has usable segment data.
        QGeoRouteSegment segment;
        segment.setDistance(distance);
        segment.setTravelTime(static_cast<int>(duration));
        segment.setPath(path);
        QGeoManeuver maneuver;
        maneuver.setDirection(QGeoManeuver::NoDirection);
        maneuver.setInstructionText(tr("Travel to the destination."));
        segment.setManeuver(maneuver);
        firstSegment = segment;
    } else {
        // Build the linked list of segments in route order.
        for (int i = steps.count() - 1; i >= 0; --i) {
            QGeoRouteSegment segment = buildSegment(steps.at(i).toObject());
            segment.setNextRouteSegment(firstSegment);
            firstSegment = segment;
        }
    }

    qRoute.setFirstRouteSegment(firstSegment);

    return qRoute;
}

} // namespace

QGeoRouteParserOsm::QGeoRouteParserOsm()
{
}

bool QGeoRouteParserOsm::parse(QIODevice *source)
{
    if (!source) {
        m_errorString = QStringLiteral("No source device.");
        return false;
    }

    QJsonDocument document = QJsonDocument::fromJson(source->readAll());
    if (!document.isObject()) {
        m_errorString = QStringLiteral("Couldn't parse json.");
        return false;
    }

    const QJsonObject object = document.object();

    // A successful OSRM response has "code":"Ok". Failures use "NoRoute",
    // "Unknown" or "InvalidUrl" and do not carry a "routes" array.
    const QString code = object.value(QStringLiteral("code")).toString();
    if (code != QLatin1String("Ok")) {
        m_errorString = QStringLiteral("Routing failed: %1")
                             .arg(code.isEmpty() ? tr("unknown error") : code);
        return false;
    }

    const QJsonArray routes = object.value(QStringLiteral("routes")).toArray();
    if (routes.isEmpty()) {
        m_errorString = QStringLiteral("No routes found.");
        return false;
    }

    for (const QJsonValue &routeValue : routes) {
        const QJsonObject routeObject = routeValue.toObject();
        if (routeObject.isEmpty())
            continue;
        m_results.append(constructRoute(routeObject));
    }

    if (m_results.isEmpty()) {
        m_errorString = QStringLiteral("No valid routes in response.");
        return false;
    }

    return true;
}

QList<QGeoRoute> QGeoRouteParserOsm::results() const
{
    return m_results;
}

QString QGeoRouteParserOsm::errorString() const
{
    return m_errorString;
}

QT_END_NAMESPACE
