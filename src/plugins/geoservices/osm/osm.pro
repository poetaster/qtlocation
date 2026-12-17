TARGET = qtgeoservices_osm
QT += location-private positioning-private network

PLUGIN_TYPE = geoservices
PLUGIN_CLASS_NAME = QGeoServiceProviderFactoryOsm
load(qt_plugin)

include(geocoding/geocoding.pri)
include(maptiles/maptiles.pri)
include(routing/routing.pri)
include(util/util.pri)

HEADERS += qgeoserviceproviderpluginosm.h
SOURCES += qgeoserviceproviderpluginosm.cpp

OTHER_FILES += \
    osm_plugin.json
