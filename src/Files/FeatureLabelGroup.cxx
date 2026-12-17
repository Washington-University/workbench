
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

#define __FEATURE_LABEL_GROUP_DECLARE__
#include "FeatureLabelGroup.h"
#undef __FEATURE_LABEL_GROUP_DECLARE__

#include "CaretAssert.h"
#include "FeatureLabel.h"
#include "SceneClass.h"
#include "SceneClassAssistant.h"
#include "SceneObjectMapIntegerKey.h"

using namespace caret;


    
/**
 * \class caret::FeatureLabelGroup 
 * \brief Model for a set of labels from a feature property
 * \ingroup Files
 */

/**
 * Constructor.
 * @param description
 *    Description of the property containing the labels
 */
FeatureLabelGroup::FeatureLabelGroup(const AString& description)
: FeatureBase(FeatureBase::BaseType::FEATURE_LABEL_GROUP),
m_description(description)
{
    setText(description);
    m_sceneAssistant = std::unique_ptr<SceneClassAssistant>(new SceneClassAssistant());

    setFlags(flags()
             | Qt::ItemIsSelectable
             | Qt::ItemIsEnabled
             | Qt::ItemIsUserCheckable);
    
    setCheckable(true);
    setCheckState(Qt::Checked);
}

/**
 * Destructor.
 */
FeatureLabelGroup::~FeatureLabelGroup()
{
}

/**
 * @return Description of the model
 */
AString
FeatureLabelGroup::getDescription() const
{
    return m_description;
}

/**
 * Add a label to this model
 * @param label
 *    The label.
 */
void
FeatureLabelGroup::addLabel(FeatureLabel* label)
{
    appendRow(label);
    
    m_valueToLabelMap.insert(std::make_pair(label->getValue(),
                                            label));
    m_labelTextToValueMap.insert(std::make_pair(label->text(),
                                                label->getValue()));
}

/**
 * @return Label with the given value or NULL if no label with the index
 * @param value
 *    Value of the label
 */
FeatureLabel*
FeatureLabelGroup::getLabelWithValue(const int32_t value)
{
    FeatureLabel* labelOut(NULL);
    
    const auto iter(m_valueToLabelMap.find(value));
    if (iter != m_valueToLabelMap.end()) {
        labelOut = iter->second;
    }
    
    return labelOut;
}

const FeatureLabel*
FeatureLabelGroup::getLabelWithValue(const int32_t value) const
{
    FeatureLabel* labelOut(NULL);
    
    const auto iter(m_valueToLabelMap.find(value));
    if (iter != m_valueToLabelMap.end()) {
        labelOut = iter->second;
    }
    
    return labelOut;
}

/**
 * @return the value (index) for the label name or negative if not found
 * @param labelName
 *    name of label
 */
int32_t
FeatureLabelGroup::getValueForLabel(const AString& labelName) const
{
    int32_t value(-1);
    
    const auto iter(m_labelTextToValueMap.find(labelName));
    if (iter != m_labelTextToValueMap.end()) {
        value = iter->second;
    }
    
    return value;
}

/**
 * Set display status of all labels in this model
 * @param displayStatus
 *    If true, display all.
 */
void
FeatureLabelGroup::setAllLabelsDisplayed(const bool displayStatus)
{
    const Qt::CheckState checkState(displayStatus
                                    ? Qt::Checked
                                    : Qt::Unchecked);
    const int32_t numLabels(rowCount());
    for (int32_t i = 0; i < numLabels; i++) {
        child(i)->setCheckState(checkState);
    }
}

/**
 * Get the values of all labels that are NOT checked (not displayed).
 * Labels anywhere in the hierarchy are included since all labels are
 * registered in the value-to-label map.
 *
 * @param disabledValuesOut
 *    Output containing values of labels that are not checked.
 */
void
FeatureLabelGroup::getDisabledLabelValues(std::unordered_set<int32_t>& disabledValuesOut) const
{
    disabledValuesOut.clear();
    for (const auto& valueAndLabel : m_valueToLabelMap) {
        const FeatureLabel* label(valueAndLabel.second);
        if ((label != NULL)
            && (label->checkState() != Qt::Checked)) {
            disabledValuesOut.insert(valueAndLabel.first);
        }
    }
}

/**
 * Save information specific to this type of model to the scene.
 *
 * @param sceneAttributes
 *    Attributes for the scene.  Scenes may be of different types
 *    (full, generic, etc) and the attributes should be checked when
 *    saving the scene.
 *
 * @param instanceName
 *    Name of instance in the scene.
 */
SceneClass*
FeatureLabelGroup::saveToScene(const SceneAttributes* sceneAttributes,
                                 const AString& instanceName)
{
    SceneClass* sceneClass = new SceneClass(instanceName,
                                            "FeatureLabelGroup",
                                            1);
    m_sceneAssistant->saveMembers(sceneAttributes,
                                  sceneClass);
    
    SceneObjectMapIntegerKey* labelsMap(new SceneObjectMapIntegerKey("labelsMap",
                                                                    SceneObjectDataTypeEnum::SCENE_CLASS));
    
    for (const auto& iter : m_valueToLabelMap) {
        const int32_t value(iter.first);
        const AString className("Label_"
                                + AString::number(value));
        labelsMap->addClass(value,
                            iter.second->saveToScene(sceneAttributes, className));
    }
    
    sceneClass->addChild(labelsMap);
    // Uncomment if sub-classes must save to scene
    //saveSubClassDataToScene(sceneAttributes,
    //                        sceneClass);
    
    return sceneClass;
}

/**
 * Restore information specific to the type of model from the scene.
 *
 * @param sceneAttributes
 *    Attributes for the scene.  Scenes may be of different types
 *    (full, generic, etc) and the attributes should be checked when
 *    restoring the scene.
 *
 * @param sceneClass
 *     sceneClass from which model specific information is obtained.
 */
void
FeatureLabelGroup::restoreFromScene(const SceneAttributes* sceneAttributes,
                                      const SceneClass* sceneClass)
{
    if (sceneClass == NULL) {
        return;
    }
    
    m_sceneAssistant->restoreMembers(sceneAttributes,
                                     sceneClass);    
    
    const SceneObjectMapIntegerKey* labelsMap(sceneClass->getMapIntegerKey("labelsMap"));
    if (labelsMap != NULL) {
        const std::vector<int32_t> allKeys(labelsMap->getKeys());
        for (const int32_t key : allKeys) {
            const SceneClass* sc(labelsMap->classValue(key));
            if (sc != NULL) {
                FeatureLabel* label(getLabelWithValue(key));
                if (label != NULL) {
                    label->restoreFromScene(sceneAttributes,
                                            sc);
                }
            }
        }
    }
    //Uncomment if sub-classes must restore from scene
    //restoreSubClassDataFromScene(sceneAttributes,
    //                             sceneClass);
    
}

/**
 * @return Text description of this FeatureLabelGroup
 */
AString
FeatureLabelGroup::toString() const
{
    AString txt("FeatureLabelGroup: " + text());
    const int32_t numLabels(rowCount());
    for (int32_t i = 0; i < numLabels; i++) {
        txt.appendWithNewLine("   " + child(i)->text());
    }
    return txt;
}

