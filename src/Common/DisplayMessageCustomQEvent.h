#ifndef __DISPLAY_MESSAGE_CUSTOM_Q_EVENT_H__
#define __DISPLAY_MESSAGE_CUSTOM_Q_EVENT_H__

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



#include <memory>
#include <set>

#include <QEvent>
#include <QString>

namespace caret {

    class DisplayMessageCustomQEvent : public QEvent {
        
    public:
        enum class MessageType {
            CRITICAL,
            INFORMATION,
            WARNING
        };
        
        static void sendCriticalMessageEvent(const QString& message);

        static void sendInformationMessageEvent(const QString& message);
        
        static void sendWarningMessageEvent(const QString& message);
        
        static QEvent::Type getMyEventType();
        
        static void addMessageReceiverWidget(QObject* widget);
        
        static void removeMessageReceiverWidget(QObject* widget);
        
        virtual ~DisplayMessageCustomQEvent();
        
        DisplayMessageCustomQEvent(const DisplayMessageCustomQEvent&) = delete;

        DisplayMessageCustomQEvent& operator=(const DisplayMessageCustomQEvent&) = delete;
        
        QString getMessage() const;
        
        MessageType getMessageType() const;
        
        // ADD_NEW_METHODS_HERE

    private:
        static void sendMessageEvent(const QString& message,
                                     const MessageType messageType);
        
        DisplayMessageCustomQEvent(const QString& message,
                                   const MessageType messageType);
        
        const QString m_message;
        
        const MessageType m_messageType;
        
        static std::set<QObject*> s_messageReceiverWidgets;
        
        static QEvent::Type s_myEventType;
        
        static bool s_sendMessageOnceFlag;
        
        // ADD_NEW_MEMBERS_HERE

    };
    
#ifdef __DISPLAY_MESSAGE_CUSTOM_Q_EVENT_DECLARE__
    std::set<QObject*> DisplayMessageCustomQEvent::s_messageReceiverWidgets;
    QEvent::Type DisplayMessageCustomQEvent::s_myEventType = QEvent::None;
    bool DisplayMessageCustomQEvent::s_sendMessageOnceFlag = true;
#endif // __DISPLAY_MESSAGE_CUSTOM_Q_EVENT_DECLARE__

} // namespace
#endif  //__DISPLAY_MESSAGE_CUSTOM_Q_EVENT_H__
