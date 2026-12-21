#ifndef __BORDER_DRAWING_TYPE_ENUM__H_
#define __BORDER_DRAWING_TYPE_ENUM__H_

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


#include <stdint.h>
#include <vector>
#include "AString.h"

namespace caret {

class BorderDrawingTypeEnum {

public:
    /**
     * Enumerated values for border drawing types.
     */
    enum Enum {
        /** draw as lines */
        DRAW_AS_LINES,
        /** draw as lines but thicker and slower */
        DRAW_AS_POLYLINES,
        /** draw as spherical points using a shader*/
        DRAW_AS_SHADER_SPHERES,
        /** draw as spherical points */
        DRAW_AS_POINTS_SPHERES,
        /** draw as square points */
        DRAW_AS_POINTS_SQUARES,
        /** draw as spherical points using a shader and normal lines */
        DRAW_AS_SHADER_SPHERES_AND_LINES,
        /** draw as points and lines */
        DRAW_AS_POINTS_AND_LINES,
        /** draw using testing mode 1*/
        DRAW_AS_TESTING_MODE_ONE,
        /** draw using testing mode 2*/
        DRAW_AS_TESTING_MODE_TWO
    };


    ~BorderDrawingTypeEnum();

    static AString toName(Enum enumValue);
    
    static Enum fromName(const AString& name, bool* isValidOut);
    
    static AString toGuiName(Enum enumValue);
    
    static Enum fromGuiName(const AString& guiName, bool* isValidOut);
    
    static int32_t toIntegerCode(Enum enumValue);
    
    static Enum fromIntegerCode(const int32_t integerCode, bool* isValidOut);

    static void getAllEnums(std::vector<Enum>& allEnums);

    static void getAllNames(std::vector<AString>& allNames, const bool isSorted);

    static void getAllGuiNames(std::vector<AString>& allGuiNames, const bool isSorted);

private:
    BorderDrawingTypeEnum(const Enum enumValue, 
                 const AString& name,
                 const AString& guiName);

    static const BorderDrawingTypeEnum* findData(const Enum enumValue);

    /** Holds all instance of enum values and associated metadata */
    static std::vector<BorderDrawingTypeEnum> enumData;

    /** Initialize instances that contain the enum values and metadata */
    static void initialize();

    /** Indicates instance of enum values and metadata have been initialized */
    static bool initializedFlag;
    
    /** Auto generated integer codes */
    static int32_t integerCodeCounter;
    
    /** The enumerated type value for an instance */
    Enum enumValue;

    /** The integer code associated with an enumerated value */
    int32_t integerCode;

    /** The name, a text string that is identical to the enumerated value */
    AString name;
    
    /** A user-friendly name that is displayed in the GUI */
    AString guiName;
};

#ifdef __BORDER_DRAWING_TYPE_ENUM_DECLARE__
std::vector<BorderDrawingTypeEnum> BorderDrawingTypeEnum::enumData;
bool BorderDrawingTypeEnum::initializedFlag = false;
int32_t BorderDrawingTypeEnum::integerCodeCounter = 0; 
#endif // __BORDER_DRAWING_TYPE_ENUM_DECLARE__

} // namespace
#endif  //__BORDER_DRAWING_TYPE_ENUM__H_
