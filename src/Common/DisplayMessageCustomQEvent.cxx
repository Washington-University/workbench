
/*LICENSE_START*/
/*
 *  Copyright (C) 2026 Washington University School of Medicine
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

#define __DISPLAY_MESSAGE_CUSTOM_Q_EVENT_DECLARE__
#include "DisplayMessageCustomQEvent.h"
#undef __DISPLAY_MESSAGE_CUSTOM_Q_EVENT_DECLARE__

#include <QCoreApplication>

#include "ApplicationInformation.h"
#include "CaretAssert.h"
#include "CaretLogger.h"

using namespace caret;
    
/**
 * \class caret::DisplayMessageCustomQEvent 
 * \brief  Display a message the GUI
 * \ingroup Common
 *
 * A custom Qt Event that is used to display a message in the GUI.  SInce this uses Qt's Event
 * system this is thread-safe and can be called from anywhere in Workbench.
 *
 * If the GUI is not active (ie: wb_command), the message is logged at the warning level.
 */

/**
 * Static method that will take the ERROR message, create a event, and send the event
 * for display by the GUI.  If there is no GUI, the message is logged.
 * @param message
 *    Text for message
 */
void
DisplayMessageCustomQEvent::sendCriticalMessageEvent(const QString& message)
{
    sendMessageEvent(message,
                     MessageType::CRITICAL);
}

/**
 * Static method that will take the Information message, create a event, and send the event
 * for display by the GUI.  If there is no GUI, the message is logged.
 * @param message
 *    Text for message
 */
void
DisplayMessageCustomQEvent::sendInformationMessageEvent(const QString& message)
{
    sendMessageEvent(message,
                     MessageType::INFORMATION);
}

/**
 * Static method that will take the WARNING message, create a event, and send the event
 * for display by the GUI.  If there is no GUI, the message is logged.
 * @param message
 *    Text for message
 */
void
DisplayMessageCustomQEvent::sendWarningMessageEvent(const QString& message)
{
    sendMessageEvent(message,
                     MessageType::WARNING);
}

/**
 * Static method that will take the message, create a event, and send the event
 * for display by the GUI.  If there is no GUI, the message is logged.
 * @param message
 *    Text for message
 * @param messageType
 *    Type of message
 */
void
DisplayMessageCustomQEvent::sendMessageEvent(const QString& message,
                                             const MessageType messageType)
{
    if (s_messageReceiverWidgets.empty()) {
        /*
         * Must be running wb_command OR
         * window has not been created.
         */
        switch (messageType) {
            case MessageType::CRITICAL:
                CaretLogSevere(message);
                break;
            case MessageType::INFORMATION:
                CaretLogInfo(message);
                break;
            case MessageType::WARNING:
                CaretLogWarning(message);
                break;
        }
    }
    else {
        /*
         * Display message by BrainBrowserWindow
         */
        for (QObject* widget : s_messageReceiverWidgets) {
            DisplayMessageCustomQEvent* event(new DisplayMessageCustomQEvent(message,
                                                                             messageType));
            QCoreApplication::postEvent(widget, event);
            if (s_sendMessageOnceFlag) {
                break;
            }
        }
    }
}

/**
 * Add the given widget as a receiver of this message.
 * @param widget
 *    The widget which should be a BrainBrowserWindow and should
 *    be called from the BrainBrowserWindow's constructor.
 */
void
DisplayMessageCustomQEvent::addMessageReceiverWidget(QObject* widget)
{
    CaretAssert(widget);
    s_messageReceiverWidgets.insert(widget);
}

/**
 * Remove the given widget as a receiver of this message.
 * @param widget
 *    The widget which should be a BrainBrowserWindow and should
 *    be called from the BrainBrowserWindow's destructor.
 */
void
DisplayMessageCustomQEvent::removeMessageReceiverWidget(QObject* widget)
{
    CaretAssert(widget);
    s_messageReceiverWidgets.erase(widget);
}

/**
 * @return The event type for this custom event.  This is called by
 * widget(s) that will display the message.
 */
QEvent::Type
DisplayMessageCustomQEvent::getMyEventType()
{
    if (s_myEventType == QEvent::None) {
        /*
         * Using QEvent::registerEventType() ensures that a valid
         * event type >= QEvent::User is generated.
         */
        const int intEventType(QEvent::registerEventType());
        if (intEventType < static_cast<int>(QEvent::User)) {
            const AString message("Failed to create valid event type that is "
                                  ">= QEvent::User.  int value="
                                  + AString::number(intEventType));
            CaretLogSevere(message);
            CaretAssertMessage(0, message);
        }
        else {
            s_myEventType = static_cast<QEvent::Type>(intEventType);
        }
    }
    
    return s_myEventType;
}


/**
 * Constructor.
 * @param message
 *    Message for display by event.
 * @param messageType
 *    The message type.
 */
DisplayMessageCustomQEvent::DisplayMessageCustomQEvent(const QString& message,
                                                       const MessageType messageType)
: QEvent(getMyEventType()),
m_message(message),
m_messageType(messageType)
{
    
}

/**
 * Destructor.
 */
DisplayMessageCustomQEvent::~DisplayMessageCustomQEvent()
{
}

/**
 * @return Message that is to be displayed.
 */
QString
DisplayMessageCustomQEvent::getMessage() const
{
    return m_message;
}

/**
 * @return The message type.
 */
DisplayMessageCustomQEvent::MessageType
DisplayMessageCustomQEvent::getMessageType() const
{
    return m_messageType;
}


