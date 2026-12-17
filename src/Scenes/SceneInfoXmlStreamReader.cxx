
/*LICENSE_START*/
/*
 *  Copyright (C) 2019 Washington University School of Medicine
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

#define __SCENE_INFO_XML_STREAM_READER_DECLARE__
#include "SceneInfoXmlStreamReader.h"
#undef __SCENE_INFO_XML_STREAM_READER_DECLARE__

#include <QXmlStreamAttributes>
#include <QXmlStreamReader>
#include <QTimeZone>

#include "CaretAssert.h"
#include "CaretLogger.h"
#include "GiftiMetaData.h"
#include "GiftiXmlElements.h"
#include "SceneInfo.h"

using namespace caret;

namespace {
    /**
     * Parse a date/time written by SceneInfoXmlStreamWriter.  The text is
     * UTC but has no time zone designator.  Parsing it with a format string
     * interprets it as LOCAL time, which fails (or shifts the time by an
     * hour) when the time falls in the local daylight-saving "gap".  So
     * append the ISO-8601 'Z' (UTC) designator and parse it directly as UTC.
     * @param text
     *    Text in format SceneInfo::getDataTimeFormatForFileReadingSaving()
     * @return
     *    The date/time in UTC (invalid if parsing failed)
     */
    QDateTime parseUtcDateTime(const QString& text)
    {
        QString isoText(text.trimmed());
        if ( ! isoText.endsWith('Z')) {
            isoText.append('Z');
        }
        QDateTime dateTime(QDateTime::fromString(isoText, Qt::ISODate));
        if (dateTime.isValid()) {
            dateTime = dateTime.toUTC();
        }
        return dateTime;
    }
}


    
/**
 * \class caret::SceneInfoXmlStreamReader 
 * \brief XML Stream Reader for SceneInfo
 * \ingroup Scenes
 */

/**
 * Constructor.
 */
SceneInfoXmlStreamReader::SceneInfoXmlStreamReader()
: SceneInfoXmlStreamBase()
{
    
}

/**
 * Destructor.
 */
SceneInfoXmlStreamReader::~SceneInfoXmlStreamReader()
{
}

/**
 * Read the scene info.
 * If, after calling this method, xmlReader.hasError() return true,
 * there was an error reading the SceneInfo.
 *
 * @param xmlReader
 *     The XML stream reader
 * @param sceneInfo
 *     Read into this sceneInfo
 */
void
SceneInfoXmlStreamReader::readSceneInfo(QXmlStreamReader& xmlReader,
                                        SceneInfo* sceneInfo)
{
    CaretAssert(sceneInfo);
    if (sceneInfo == NULL) {
        return;
    }
    
    if (xmlReader.name() != ELEMENT_SCENE_INFO) {
        xmlReader.raiseError("First element is \""
                             + xmlReader.name().toString()
                             + "\" but should be "
                             + ELEMENT_SCENE_INFO);
        return;
    }
    
    /*
     * Gets set when ending scene info directory element is read
     */
    bool endElementFound(false);

    while ( (! xmlReader.atEnd())
           && ( ! endElementFound)) {
        xmlReader.readNext();
        switch (xmlReader.tokenType()) {
            case QXmlStreamReader::StartElement:
                if (xmlReader.name() == ELEMENT_NAME) {
                    sceneInfo->setName(xmlReader.readElementText());
                }
                else if (xmlReader.name() == ELEMENT_BALSA_SCENE_ID) {
                    sceneInfo->setBalsaSceneID(xmlReader.readElementText());
                }
                else if (xmlReader.name() == ELEMENT_DESCRIPTION) {
                    sceneInfo->setDescription(xmlReader.readElementText());
                }
                else if (xmlReader.name() == ELEMENT_DATE_TIME_CREATED) {
                    QDateTime dateTime;  /* Default is invalid */
                    const AString dateTimeText(xmlReader.readElementText());
                    if ( ! dateTimeText.isEmpty()) {
                        dateTime = parseUtcDateTime(dateTimeText);
                        if ( ! dateTime.isValid()) {
                            CaretLogWarning("Invalid date/time created string: "
                                            + dateTimeText);
                        }
                    }
                    sceneInfo->setDateTimeUtcCreated(dateTime);
                }
                else if (xmlReader.name() == ELEMENT_DATE_TIME_MODIFIED) {
                    QDateTime dateTime;  /* Default is invalid */
                    const AString dateTimeText(xmlReader.readElementText());
                    if ( ! dateTimeText.isEmpty()) {
                        dateTime = parseUtcDateTime(dateTimeText);
                        if ( ! dateTime.isValid()) {
                            CaretLogWarning("Invalid date/time modified string: "
                                            + dateTimeText);
                        }
                    }
                    sceneInfo->setDateTimeUtcModified(dateTime);
                }
                else if (xmlReader.name() == ELEMENT_IMAGE) {
                    const QXmlStreamAttributes atts = xmlReader.attributes();
                    const QString encodingName = atts.value(ATTRIBUTE_IMAGE_ENCODING).toString();
                    const QString formatName   = atts.value(ATTRIBUTE_IMAGE_FORMAT).toString();
                    sceneInfo->setImageFromText(xmlReader.readElementText(),
                                                encodingName,
                                                formatName);
                }
                else if (xmlReader.name() == GiftiXmlElements::TAG_METADATA) {
                    sceneInfo->getMetaData()->readSceneFile3(xmlReader);
                }
                else {
                    m_unexpectedXmlElements.insert(xmlReader.name().toString());
                    xmlReader.skipCurrentElement();
                }
                break;
            case QXmlStreamReader::EndElement:
                if (xmlReader.name() == ELEMENT_SCENE_INFO) {
                    endElementFound = true;
                }
                break;
            default:
                break;
        }
    }
}

/**
 * @return Any unexpected elements that were found,
 * and ignored, while reading the SceneInfo XML.
 */
std::set<AString>
SceneInfoXmlStreamReader::getUnexpectedElements() const
{
    return m_unexpectedXmlElements;
}
