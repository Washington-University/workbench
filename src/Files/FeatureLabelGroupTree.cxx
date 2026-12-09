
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

#define __FEATURE_LABEL_GROUP_TREE_DECLARE__
#include "FeatureLabelGroupTree.h"
#undef __FEATURE_LABEL_GROUP_TREE_DECLARE__

#include "CaretAssert.h"
#include "FeatureLabelGroup.h"
#include "SceneClass.h"
#include "SceneClassAssistant.h"

using namespace caret;


    
/**
 * \class caret::FeatureLabelGroupTree 
 * \brief QStandardItemModel created as a tree of FeatureLabelGroup instances
 * \ingroup Files
 */

/**
 * Constructor.
 */
FeatureLabelGroupTree::FeatureLabelGroupTree()
: QStandardItemModel()
{
    
    m_sceneAssistant = std::unique_ptr<SceneClassAssistant>(new SceneClassAssistant());
    
}

/**
 * Destructor.
 */
FeatureLabelGroupTree::~FeatureLabelGroupTree()
{
}

/**
 * Set the checked status of all items
 * @param checkedFlag
 *   New checked status
 */
void
FeatureLabelGroupTree::setAllChecked(const bool checkedFlag)
{
    setAllCheckedHelper(invisibleRootItem(),
                        checkedFlag);
}

/**
 * Set the checked status the given item and all children
 * @param item
 *   The item
 * @param checkedFlag
 *   New checked status
 */
void
FeatureLabelGroupTree::setAllCheckedHelper(QStandardItem* item,
                                           const bool checkedFlag)
{
    for (int32_t row = 0; row < item->rowCount(); row++) {
        QStandardItem *child = item->child(row);
            FeatureLabelGroup* featureLabelGroup(dynamic_cast<FeatureLabelGroup*>(child));
            CaretAssert(featureLabelGroup);
            featureLabelGroup->setAllChildrenChecked(checkedFlag);
    }
}

/**
 * Update the checked status of all children
 */
void
FeatureLabelGroupTree::updateCheckedStatusOfAllChildren()
{
    QStandardItem* item(invisibleRootItem());
    for (int32_t row = 0; row < item->rowCount(); row++) {
        QStandardItem *child = item->child(row);
        FeatureLabelGroup* featureLabelGroup(dynamic_cast<FeatureLabelGroup*>(child));
        CaretAssert(featureLabelGroup);
        featureLabelGroup->setCheckStateFromChildren();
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
FeatureLabelGroupTree::saveToScene(const SceneAttributes* sceneAttributes,
                                 const AString& instanceName)
{
    SceneClass* sceneClass = new SceneClass(instanceName,
                                            "FeatureLabelGroupTree",
                                            1);
    m_sceneAssistant->saveMembers(sceneAttributes,
                                  sceneClass);
    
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
FeatureLabelGroupTree::restoreFromScene(const SceneAttributes* sceneAttributes,
                                      const SceneClass* sceneClass)
{
    if (sceneClass == NULL) {
        return;
    }
    
    m_sceneAssistant->restoreMembers(sceneAttributes,
                                     sceneClass);    
    
    //Uncomment if sub-classes must restore from scene
    //restoreSubClassDataFromScene(sceneAttributes,
    //                             sceneClass);
}

