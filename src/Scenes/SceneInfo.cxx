
/*LICENSE_START*/
/*
 *  Copyright (C) 2014  Washington University School of Medicine
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 */
/*LICENSE_END*/

#define __SCENE_INFO_DECLARE__
#include "SceneInfo.h"
#undef __SCENE_INFO_DECLARE__

#include <QDateTime>
#include <QLocale>
#include <QSysInfo>

#include "ApplicationInformation.h"
#include "CaretAssert.h"
#include "CaretLogger.h"
#include "GiftiMetaData.h"
#include "SceneInfoXmlStreamBase.h"
#include "XmlAttributes.h"
#include "XmlUtilities.h"
#include "XmlWriter.h"

using namespace caret;

/**
 * \class caret::SceneInfo 
 * \brief Contains information about a scene.
 * \ingroup Scenes
 */

/**
 * @return Date/time format used for reading and writing date/times to file.
 * While it would be preferable to use Qt:DateFormat::ISODate, the "string"
 * methods in QDateTime that use the enumerated type were not added
 * until Qt 6.
 *
 * This class and the XML reader use "Qt::TimeSpec" which is deprecated in
 * Qt 6.9 and recommends switching to QTimeZone().  However we need to
 * support Qt as old as 5.7 and many of the parts of QTimeZone() are not
 * in older versions of Qt.
 */
QString
SceneInfo::getDataTimeFormatForFileReadingSaving()
{
    /* Equivilent to Qt::ISODate */
    return "yyyy-MM-ddTHH:mm:ss";
}

/**
 * Constructor.
 */
SceneInfo::SceneInfo()
: CaretObjectTracksModification()
{
    m_metaData.reset(new GiftiMetaData());
    m_dateTimeUtcCreated  = QDateTime(); /* invalid */
    m_dateTimeUtcModified = QDateTime(); /* invalid */
}

SceneInfo::SceneInfo(const SceneInfo& rhs) : CaretObjectTracksModification()
{
    m_sceneName = rhs.m_sceneName;
    m_sceneDescription = rhs.m_sceneDescription;
    m_balsaSceneID = rhs.m_balsaSceneID;
    m_imageFormat = rhs.m_imageFormat;
    m_imageBytes = rhs.m_imageBytes;
    m_metaData.reset(new GiftiMetaData(*(rhs.m_metaData)));
    m_dateTimeUtcCreated = rhs.m_dateTimeUtcCreated;
    m_dateTimeUtcModified = rhs.m_dateTimeUtcModified;
}

/**
 * Destructor.
 */
SceneInfo::~SceneInfo()
{
}

/**
 * @return True if this scene info is modified
 */
bool
SceneInfo::isModified() const
{
    if (CaretObjectTracksModification::isModified()) {
        return true;
    }
    
    return false;
}

/**
 * @return Is this instance modified?
 */
void
SceneInfo::clearModified()
{
    CaretObjectTracksModification::clearModified();
}

/**
 * @return name of scene
 */
AString
SceneInfo::getName() const
{
    return m_sceneName;
}

/**
 * Set name of scene
 * @param sceneName
 *    New value for name of scene
 */
void
SceneInfo::setName(const AString& sceneName)
{
    if (sceneName != m_sceneName) {
        m_sceneName = sceneName;
        setModified();
    }
}

/**
 * @return description of scene
 */
AString
SceneInfo::getDescription() const
{
    return m_sceneDescription;
}

/**
 * Set description of scene
 * @param sceneDescription
 *    New value for description of scene
 */
void
SceneInfo::setDescription(const AString& sceneDescription)
{
    if (sceneDescription != m_sceneDescription) {
        m_sceneDescription = sceneDescription;
        setModified();
    }
}

/**
 * @return Pointer to metadata
 */
GiftiMetaData*
SceneInfo::getMetaData()
{
    return m_metaData.get();
}

/**
 * @return Pointer to metadata (const method)
 */
const GiftiMetaData*
SceneInfo::getMetaData() const
{
    return m_metaData.get();
}


/**
 * Set bytes containing the thumbnail image.  
 *
 * @param imageBytes
 *    Byte array containing the image file.
 * @param imageFormat 
 *    Format of the image (jpg, ppm, etc.).
 */
void
SceneInfo::setImageBytes(const QByteArray& imageBytes,
                                  const AString& imageFormat)
{
    if ((imageBytes != m_imageBytes)
        || (imageFormat != m_imageFormat)) {
        m_imageBytes  = imageBytes;
        m_imageFormat = imageFormat;
    }
}

/**
 * Get bytes containing the thumbnail image.
 *
 * @param imageBytesOut
 *    Byte array containing the image file.
 * @param imageFormatOut
 *    Format of the image (jpg, ppm, etc.).
 */
void
SceneInfo::getImageBytes(QByteArray& imageBytesOut,
                                  AString& imageFormatOut) const
{
    imageBytesOut  = m_imageBytes;
    imageFormatOut = m_imageFormat;
}

/**
 * @return true if the scene contains an image, else false.
 *
 * The image is considered valid if the image bytes are not empty and,
 * if not empty, it is assumed that the image is valid.
 */
bool
SceneInfo::hasImage() const
{
    if (m_imageBytes.isEmpty()) {
        return false;
    }
    
    return true;
}

/**
 * Add data about Workbench Version to the scene's metadata
 */
void
SceneInfo::addWorkbenchVersionInfoToSceneMetaData()
{
    addWorkbenchVersionInfoToMetaData(m_metaData.get());
}

/**
 * Add (or replace) informatrion about this version of Workbench to the
 * given metadata that may be a scene or the scene file's metadfata
 * @param metaData
 *    The metadata
 */
void
SceneInfo::addWorkbenchVersionInfoToMetaData(GiftiMetaData* metaData)
{
    CaretAssert(metaData);

    const AString dateTimeString(QDateTime(QDateTime::currentDateTime()).toString(Qt::ISODate));
    ApplicationInformation appInfo;

    metaData->set(METADATA_WORKBENCH_COMMIT_DATE_NAME,       SceneInfo::removeNamePrefix(appInfo.getCommitDate()));
    metaData->set(METADATA_WORKBENCH_COMMIT_NAME,            SceneInfo::removeNamePrefix(appInfo.getCommit()));
    metaData->set(METADATA_WORKBENCH_CURRENT_TIME_NAME,      dateTimeString);
    metaData->set(METADATA_WORKBENCH_SYSTEM_INFO,            QSysInfo::prettyProductName());
    metaData->set(METADATA_WORKBENCH_WORKBENCH_VERSION_NAME, appInfo.getVersion());
}

/**
 * @return Text after the ": " from the given string
 * @param text
 *    The text string
 *
 * The commit and commit data from ApplicationInfo are like this:
 *    Commit: 512308ecc04b66c1ce5650653bee869b12d9965c
 *    Commit Date: 2022-03-17 08:53:20 -0500
 *  just need data without title
 */
AString
SceneInfo::removeNamePrefix(const AString& text)
{
    AString s(text);
    const int32_t offset(s.indexOf(": "));
    if (offset > 0) {
        s = s.mid(offset + 2);
    }
    
    return s;
}

/**
 * @return The BALSA Scene ID.
 */
AString
SceneInfo::getBalsaSceneID() const
{
    return m_balsaSceneID;
}

/**
 * Set the BALSA Scene ID.
 *
 * @param balsaSceneID
 *     The BALSA scene ID.
 */
void
SceneInfo::setBalsaSceneID(const AString& balsaSceneID)
{
    if (balsaSceneID != m_balsaSceneID) {
        m_balsaSceneID = balsaSceneID;
        setModified();
    }
}

/**
 * Set an image form text.
 *
 * @param text
 *     Text containing the image.
 * @param encoding
 *     Encoding of the image data.
 * @param imageFormat
 *     Format of the image.
 */
void
SceneInfo::setImageFromText(const AString& text,
                               const AString& encoding,
                               const AString& imageFormat)
{
    m_imageBytes.clear();
    m_imageFormat = "";
    
    if ( ! text.isEmpty()) {
        if (encoding == SceneInfoXmlStreamBase::VALUE_ENCODING_BASE64) {
            m_imageBytes = QByteArray::fromBase64(text.toLatin1());
            m_imageFormat = imageFormat;
        }
        else {
            CaretLogSevere("Invalid encoding ("
                           + encoding
                           + ") for scene thumbnail image.");
        }
    }
}

/**
 * @return data/time in coordinated universal time (UTC) this scene was created (invalid if unknown)
 */
QDateTime
SceneInfo::getDateTimeUtcCreated() const
{
    return m_dateTimeUtcCreated;
}

/**
 * @return data/time scene was created as a string ("unknown" if invalid)
 */
AString
SceneInfo::getDateTimeCreatedAsText() const
{
    return utcDateTimeToLocaleString(m_dateTimeUtcCreated);
}

/**
 * Set data/time in coordinated universal time (UTC) scene was created (invalid if unknown)
 * See SceneInfo::getDataTimeFormatForFileReadingSaving() for format
 * @param dateTimeUTC
 *    Qt date/time instance
 */
void
SceneInfo::setDateTimeUtcCreated(const QDateTime& dateTimeUTC)
{
    /*
     * An invalid date/time means "unknown" (scenes created before dates were
     * added) and its time spec is irrelevant, so do not warn about it
     * (setDateTimeUtcCreatedFromSceneInfo() already checks validity).
     */
    if (dateTimeUTC.isValid()
        && (dateTimeUTC.timeSpec() != Qt::UTC)) {
        const AString msg("The QDateTime is not Qt::UTC but is "
                          + getTimeSpecAsText(dateTimeUTC.timeSpec()));
        CaretLogWarning(msg);
    }
    m_dateTimeUtcCreated = dateTimeUTC;
}

/**
 * Set data/time in coordinated universal time (UTC) from the given scene info
 * @param sceneInfo
 *    Scene info from which time is obtained
 */
void
SceneInfo::setDateTimeUtcCreatedFromSceneInfo(const SceneInfo* sceneInfo)
{
    CaretAssert(sceneInfo);
    if (sceneInfo->getDateTimeUtcCreated().isValid()) {
        if (sceneInfo->getDateTimeUtcCreated().timeSpec() != Qt::UTC) {
            const AString msg("The QDateTime is not Qt::UTC but is "
                              + getTimeSpecAsText(sceneInfo->getDateTimeUtcCreated().timeSpec())
                              + " for scene: "
                              + m_sceneName);
            CaretLogWarning(msg);
        }
    }
    
    m_dateTimeUtcCreated = sceneInfo->getDateTimeUtcCreated();
}

/**
 * Set data/time in coordinated universal time (UTC) scene was created to the current time.
 */
void
SceneInfo::setDateTimeUtcCreatedToCurrentTime()
{
    m_dateTimeUtcCreated = QDateTime::currentDateTimeUtc();
}

/**
 * @return data/time in coordinated universal time (UTC) this scene was modified (invalid if unknown)
 */
QDateTime
SceneInfo::getDateTimeUtcModified() const
{
    return m_dateTimeUtcModified;
}

/**
 * @return data/time scene was created as a string ("unknown" if invalid)
 */
AString
SceneInfo::getDateTimeModifiedAsText() const
{
    return utcDateTimeToLocaleString(m_dateTimeUtcModified);
}

/**
 * Set data/time in coordinated universal time (UTC) scene was modified (invalid if unknown)
 * See SceneInfo::getDataTimeFormatForFileReadingSaving()
 * @param dateTime
 *    Qt date/time instance
 */
void
SceneInfo::setDateTimeUtcModified(const QDateTime& dateTimeUTC)
{
    /*
     * An invalid date/time means "unknown" (scenes created before dates were
     * added) and its time spec is irrelevant, so do not warn about it
     * (setDateTimeUtcCreatedFromSceneInfo() already checks validity).
     */
    if (dateTimeUTC.isValid()
        && (dateTimeUTC.timeSpec() != Qt::UTC)) {
        const AString msg("The QDateTime is not Qt::UTC but is "
                          + getTimeSpecAsText(dateTimeUTC.timeSpec()));
        CaretLogWarning(msg);
    }
    
    m_dateTimeUtcModified = dateTimeUTC;
}

/**
 * Set data/time in coordinated universal time (UTC) scene was modified to the current time.
 */
void
SceneInfo::setDateTimeUtcModifiedToCurrentTime()
{
    m_dateTimeUtcModified = QDateTime::currentDateTimeUtc();
}

/**
 * @return The given time spec as a string
 * @param timeSpec
 *    The time spec
 */
QString
SceneInfo::getTimeSpecAsText(const Qt::TimeSpec timeSpec)
{
    QString text("Unknown");
    
    switch (timeSpec) {
        case Qt::LocalTime:
            text = "Qt::LocalTime";
            break;
        case Qt::UTC:
            text = "Qt::UTC";
            break;
        case Qt::OffsetFromUTC:
            text = "Qt::OffsetFromUTC";
            break;
        case Qt::TimeZone:
            text = "Qt::TimeZone";
            break;
    }
    
    return text;
}

/**
 * @return UTC date/time converted to a locale formatted string ("Unknown" if data/time instance is invalid)
 * @param dateTimeUTC
 *    The date time in UTC
 */
QString
SceneInfo::utcDateTimeToLocaleString(const QDateTime& dateTimeUTC)
{
    /*
     * Scenes created before December 2026 did not have
     * created/modified times and are invalid.
     */
    if ( ! dateTimeUTC.isValid()) {
        return "Unknown";
    }
    
    /*
     * Need to convert UTC to local time
     */
    const QDateTime localTime(dateTimeUTC.toLocalTime());
    
    QString text;
    
    /*
     * Uses system's default locale
     *
     * LongFormat: Tuesday, December 1, 2026 5:04:42 PM Central Standard Time
     * ShortFormat: 12/1/26 5:04 PM
     * Narrow Format: Qt recommends not using this format (same as ShortFormat in US)
     */
    QLocale locale;
    
    const bool longShortFlag(true);
    if (longShortFlag) {
        /*
         * This format is "Tuesday, December 1, 2026 5:04 PM CST"
         */
        const QString dateString(locale.toString(localTime.date(),
                                                 QLocale::LongFormat));
        const QString timeString(locale.toString(localTime.time(),
                                                 QLocale::ShortFormat));
        text = (dateString
                + " "
                + timeString
                + " "
                + localTime.timeZoneAbbreviation());
    }
    else {
        text = locale.toString(localTime,
                               QLocale::ShortFormat);
    }
    return text;
}


