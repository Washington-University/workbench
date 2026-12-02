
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

#include <algorithm>
#define __SCENE_SORTING_MODE_ENUM_DECLARE__
#include "SceneSortingModeEnum.h"
#undef __SCENE_SORTING_MODE_ENUM_DECLARE__

#include "CaretAssert.h"

using namespace caret;

    
/**
 * \class caret::SceneSortingModeEnum 
 * \brief Mode for sorting scenes
 *
 *
 * Using this enumerated type in the GUI with an EnumComboBoxTemplate
 * 
 * Header File (.h)
 *     Forward declare the data type:
 *         class EnumComboBoxTemplate;
 * 
 *     Declare the member:
 *         EnumComboBoxTemplate* m_sceneSortingModeEnumComboBox;
 * 
 *     Declare a slot that is called when user changes selection
 *         private slots:
 *             void sceneSortingModeEnumComboBoxItemActivated();
 * 
 * Implementation File (.cxx)
 *     Include the header files
 *         #include "EnumComboBoxTemplate.h"
 *         #include "SceneSortingModeEnum.h"
 * 
 *     Instatiate:
 *         m_sceneSortingModeEnumComboBox = new EnumComboBoxTemplate(this);
 *         m_sceneSortingModeEnumComboBox->setup<SceneSortingModeEnum,SceneSortingModeEnum::Enum>();
 * 
 *     Get notified when the user changes the selection: 
 *         QObject::connect(m_sceneSortingModeEnumComboBox, SIGNAL(itemActivated()),
 *                          this, SLOT(sceneSortingModeEnumComboBoxItemActivated()));
 * 
 *     Update the selection:
 *         m_sceneSortingModeEnumComboBox->setSelectedItem<SceneSortingModeEnum,SceneSortingModeEnum::Enum>(NEW_VALUE);
 * 
 *     Read the selection:
 *         const SceneSortingModeEnum::Enum VARIABLE = m_sceneSortingModeEnumComboBox->getSelectedItem<SceneSortingModeEnum,SceneSortingModeEnum::Enum>();
 * 
 */

/*
switch (value) {
    case SceneSortingModeEnum::DEFAULT_FILE_ORDER:
        break;
    case SceneSortingModeEnum::DATE_CREATED_NEWEST:
        break;
    case SceneSortingModeEnum::DATE_CREATED_OLDEST:
        break;
    case SceneSortingModeEnum::DATE_MODIFIED_NEWEST:
        break;
    case SceneSortingModeEnum::DATE_MODIFIED_OLDEST:
        break;
    case SceneSortingModeEnum::NAME_ASCENDING:
        break;
    case SceneSortingModeEnum::NAME_DESCENDING:
        break;
}
*/

/**
 * Constructor.
 *
 * @param enumValue
 *    An enumerated value.
 * @param name
 *    Name of enumerated value.
 *
 * @param guiName
 *    User-friendly name for use in user-interface.
 */
SceneSortingModeEnum::SceneSortingModeEnum(const Enum enumValue,
                           const AString& name,
                           const AString& guiName)
{
    this->enumValue = enumValue;
    this->integerCode = integerCodeCounter++;
    this->name = name;
    this->guiName = guiName;
}

/**
 * Destructor.
 */
SceneSortingModeEnum::~SceneSortingModeEnum()
{
}

/**
 * Initialize the enumerated metadata.
 */
void
SceneSortingModeEnum::initialize()
{
    if (initializedFlag) {
        return;
    }
    initializedFlag = true;

    enumData.push_back(SceneSortingModeEnum(DEFAULT_FILE_ORDER, 
                                    "DEFAULT_FILE_ORDER", 
                                    "Default"));
    
    enumData.push_back(SceneSortingModeEnum(DATE_CREATED_NEWEST, 
                                    "DATE_CREATED_NEWEST", 
                                    "Created (New)"));
    
    enumData.push_back(SceneSortingModeEnum(DATE_CREATED_OLDEST, 
                                    "DATE_CREATED_OLDEST", 
                                    "Created (Old)"));
    
    enumData.push_back(SceneSortingModeEnum(DATE_MODIFIED_NEWEST, 
                                    "DATE_MODIFIED_NEWEST", 
                                    "Modified (New)"));
    
    enumData.push_back(SceneSortingModeEnum(DATE_MODIFIED_OLDEST, 
                                    "DATE_MODIFIED_OLDEST", 
                                    "Modified (Old)"));
    
    enumData.push_back(SceneSortingModeEnum(NAME_ASCENDING, 
                                    "NAME_ASCENDING", 
                                    "Name (Ascend)"));
    
    enumData.push_back(SceneSortingModeEnum(NAME_DESCENDING, 
                                    "NAME_DESCENDING", 
                                    "Name (Descend)"));
    
}

/**
 * Find the data for and enumerated value.
 * @param enumValue
 *     The enumerated value.
 * @return Pointer to data for this enumerated type
 * or NULL if no data for type or if type is invalid.
 */
const SceneSortingModeEnum*
SceneSortingModeEnum::findData(const Enum enumValue)
{
    if ( ! initializedFlag) initialize();

    size_t num = enumData.size();
    for (size_t i = 0; i < num; i++) {
        const SceneSortingModeEnum* d = &enumData[i];
        if (d->enumValue == enumValue) {
            return d;
        }
    }

    return NULL;
}

/**
 * Get a string representation of the enumerated type.
 * @param enumValue 
 *     Enumerated value.
 * @return 
 *     String representing enumerated value.
 */
AString 
SceneSortingModeEnum::toName(Enum enumValue) {
    if ( ! initializedFlag) initialize();
    
    const SceneSortingModeEnum* enumInstance = findData(enumValue);
    return enumInstance->name;
}

/**
 * Get an enumerated value corresponding to its name.
 * @param name 
 *     Name of enumerated value.
 * @param isValidOut 
 *     If not NULL, it is set indicating that a
 *     enum value exists for the input name.
 * @return 
 *     Enumerated value.
 */
SceneSortingModeEnum::Enum 
SceneSortingModeEnum::fromName(const AString& name, bool* isValidOut)
{
    if ( ! initializedFlag) initialize();
    
    bool validFlag = false;
    Enum enumValue = SceneSortingModeEnum::enumData[0].enumValue;
    
    for (std::vector<SceneSortingModeEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        const SceneSortingModeEnum& d = *iter;
        if (d.name == name) {
            enumValue = d.enumValue;
            validFlag = true;
            break;
        }
    }
    
    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if ( ! validFlag) {
        CaretAssertMessage(0, AString("Name " + name + " failed to match enumerated value for type SceneSortingModeEnum"));
    }
    return enumValue;
}

/**
 * Get a GUI string representation of the enumerated type.
 * @param enumValue 
 *     Enumerated value.
 * @return 
 *     String representing enumerated value.
 */
AString 
SceneSortingModeEnum::toGuiName(Enum enumValue) {
    if ( ! initializedFlag) initialize();
    
    const SceneSortingModeEnum* enumInstance = findData(enumValue);
    return enumInstance->guiName;
}

/**
 * Get an enumerated value corresponding to its GUI name.
 * @param s 
 *     Name of enumerated value.
 * @param isValidOut 
 *     If not NULL, it is set indicating that a
 *     enum value exists for the input name.
 * @return 
 *     Enumerated value.
 */
SceneSortingModeEnum::Enum 
SceneSortingModeEnum::fromGuiName(const AString& guiName, bool* isValidOut)
{
    if ( ! initializedFlag) initialize();
    
    bool validFlag = false;
    Enum enumValue = SceneSortingModeEnum::enumData[0].enumValue;
    
    for (std::vector<SceneSortingModeEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        const SceneSortingModeEnum& d = *iter;
        if (d.guiName == guiName) {
            enumValue = d.enumValue;
            validFlag = true;
            break;
        }
    }
    
    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if ( ! validFlag) {
        CaretAssertMessage(0, AString("guiName " + guiName + " failed to match enumerated value for type SceneSortingModeEnum"));
    }
    return enumValue;
}

/**
 * Get the integer code for a data type.
 *
 * @return
 *    Integer code for data type.
 */
int32_t
SceneSortingModeEnum::toIntegerCode(Enum enumValue)
{
    if ( ! initializedFlag) initialize();
    const SceneSortingModeEnum* enumInstance = findData(enumValue);
    return enumInstance->integerCode;
}

/**
 * Find the data type corresponding to an integer code.
 *
 * @param integerCode
 *     Integer code for enum.
 * @param isValidOut
 *     If not NULL, on exit isValidOut will indicate if
 *     integer code is valid.
 * @return
 *     Enum for integer code.
 */
SceneSortingModeEnum::Enum
SceneSortingModeEnum::fromIntegerCode(const int32_t integerCode, bool* isValidOut)
{
    if ( ! initializedFlag) initialize();
    
    bool validFlag = false;
    Enum enumValue = SceneSortingModeEnum::enumData[0].enumValue;
    
    for (std::vector<SceneSortingModeEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        const SceneSortingModeEnum& enumInstance = *iter;
        if (enumInstance.integerCode == integerCode) {
            enumValue = enumInstance.enumValue;
            validFlag = true;
            break;
        }
    }
    
    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if ( ! validFlag) {
        CaretAssertMessage(0, AString("Integer code " + AString::number(integerCode) + " failed to match enumerated value for type SceneSortingModeEnum"));
    }
    return enumValue;
}

/**
 * Get all of the enumerated type values.  The values can be used
 * as parameters to toXXX() methods to get associated metadata.
 *
 * @param allEnums
 *     A vector that is OUTPUT containing all of the enumerated values.
 */
void
SceneSortingModeEnum::getAllEnums(std::vector<SceneSortingModeEnum::Enum>& allEnums)
{
    if ( ! initializedFlag) initialize();
    
    allEnums.clear();
    
    for (std::vector<SceneSortingModeEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        allEnums.push_back(iter->enumValue);
    }
}

/**
 * Get all of the names of the enumerated type values.
 *
 * @param allNames
 *     A vector that is OUTPUT containing all of the names of the enumerated values.
 * @param isSorted
 *     If true, the names are sorted in alphabetical order.
 */
void
SceneSortingModeEnum::getAllNames(std::vector<AString>& allNames, const bool isSorted)
{
    if ( ! initializedFlag) initialize();
    
    allNames.clear();
    
    for (std::vector<SceneSortingModeEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        allNames.push_back(SceneSortingModeEnum::toName(iter->enumValue));
    }
    
    if (isSorted) {
        std::sort(allNames.begin(), allNames.end());
    }
}

/**
 * Get all of the GUI names of the enumerated type values.
 *
 * @param allNames
 *     A vector that is OUTPUT containing all of the GUI names of the enumerated values.
 * @param isSorted
 *     If true, the names are sorted in alphabetical order.
 */
void
SceneSortingModeEnum::getAllGuiNames(std::vector<AString>& allGuiNames, const bool isSorted)
{
    if ( ! initializedFlag) initialize();
    
    allGuiNames.clear();
    
    for (std::vector<SceneSortingModeEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        allGuiNames.push_back(SceneSortingModeEnum::toGuiName(iter->enumValue));
    }
    
    if (isSorted) {
        std::sort(allGuiNames.begin(), allGuiNames.end());
    }
}

