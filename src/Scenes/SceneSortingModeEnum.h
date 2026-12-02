#ifndef __SCENE_SORTING_MODE_ENUM_H__
#define __SCENE_SORTING_MODE_ENUM_H__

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


#include <cstdint>
#include <vector>
#include "AString.h"

namespace caret {

class SceneSortingModeEnum {

public:
    /**
     * Enumerated values.
     */
    enum Enum {
        /** Default File Order */
        DEFAULT_FILE_ORDER,
        /** Date Created Newest */
        DATE_CREATED_NEWEST,
        /** Date Created Oldest */
        DATE_CREATED_OLDEST,
        /** Date Modified Newest */
        DATE_MODIFIED_NEWEST,
        /** Date Modified Oldest */
        DATE_MODIFIED_OLDEST,
        /** Name Ascending */
        NAME_ASCENDING,
        /** Name Descending */
        NAME_DESCENDING
    };


    ~SceneSortingModeEnum();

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
    SceneSortingModeEnum(const Enum enumValue, 
                 const AString& name,
                 const AString& guiName);

    static const SceneSortingModeEnum* findData(const Enum enumValue);

    /** Holds all instance of enum values and associated metadata */
    static std::vector<SceneSortingModeEnum> enumData;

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

#ifdef __SCENE_SORTING_MODE_ENUM_DECLARE__
std::vector<SceneSortingModeEnum> SceneSortingModeEnum::enumData;
bool SceneSortingModeEnum::initializedFlag = false;
int32_t SceneSortingModeEnum::integerCodeCounter = 0; 
#endif // __SCENE_SORTING_MODE_ENUM_DECLARE__

} // namespace
#endif  //__SCENE_SORTING_MODE_ENUM_H__
