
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

#define __NEUROGLANCER_ANNOTATION_FILE_DECLARE__
#include "NeuroglancerAnnotationFile.h"
#undef __NEUROGLANCER_ANNOTATION_FILE_DECLARE__

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>

#include "CaretAssert.h"
#include "CaretLogger.h"
#include "CaretOMP.h"
#include "DataFileContentInformation.h"
#include "DataFileException.h"
#include "FeatureLabel.h"
#include "FeatureLabelGroup.h"
#include "FeatureLabelGroupTree.h"
#include "GiftiMetaData.h"
#include "GraphicsPrimitiveV3fC4ub.h"
#include "NeuroglancerAnnotation.h"
#include "NeuroglancerAnnotationFileImporter.h"
#include "NeuroglancerPropertyInfo.h"
#include "SceneClass.h"
#include "SceneClassAssistant.h"

using namespace caret;
    
/**
 * \class caret::NeuroglancerAnnotationFile 
 * \brief Neuroglancer Annotations File
 * \ingroup Files
 */

/**
 * Constructor.
 */
NeuroglancerAnnotationFile::NeuroglancerAnnotationFile()
: CaretDataFile(DataFileTypeEnum::NEUROGLANCER_ANNOTATION)
{
    m_fileMetaData.reset(new GiftiMetaData());
    initializeIjkToXyzTransformationMatrix();
    
    m_labelTreeModel.reset(new FeatureLabelGroupTree());
    
    m_sceneAssistant = std::unique_ptr<SceneClassAssistant>(new SceneClassAssistant());
    m_sceneAssistant->add("m_leftNegxPosteriorPoszInferiorPosYOrientationFlag",
                          &m_leftNegxPosteriorPoszInferiorPosYOrientationFlag);
}

/**
 * Destructor.
 */
NeuroglancerAnnotationFile::~NeuroglancerAnnotationFile()
{
}

/**
 * @return File casted to neuroglancer annotation file (avoids use of dynamic_cast that can be slow)
 * Overidden in NeuroglancerAnnotationFile
 */
NeuroglancerAnnotationFile*
NeuroglancerAnnotationFile::castToNeuroglancerAnnotationFile()
{
    return this;
}

/**
 * @return File casted to neuroglancer annotation file (avoids use of dynamic_cast that can be slow)
 * Overidden in NeuroglancerAnnotationFile
 */
const NeuroglancerAnnotationFile*
NeuroglancerAnnotationFile::castToNeuroglancerAnnotationFile() const
{
    return this;
}

/**
 * Add information about the file to the data file information.
 *
 * @param dataFileInformation
 *    Consolidates information about a data file.
 */
void
NeuroglancerAnnotationFile::addToDataFileContentInformation(DataFileContentInformation& dataFileInformation) const
{
    CaretDataFile::addToDataFileContentInformation(dataFileInformation);
    
    dataFileInformation.addNameAndValue("Number of Annotations", getNumberOfAnnotations());
    
    for (auto& npi : m_propertyInfos) {
        npi->addToDataFileContentInformation(dataFileInformation);
    }
}

/**
 * @return Is this foci file empty (contains zero focuss)?
 */
bool
NeuroglancerAnnotationFile::isEmpty() const
{
    return m_annotations.empty();
}

/**
 * @return The structure for this file.
 */
StructureEnum::Enum
NeuroglancerAnnotationFile::getStructure() const
{
    return StructureEnum::ALL;
}

/**
 * Set the structure for this file.
 * @param structure
 *   New structure for this file.
 */
void
NeuroglancerAnnotationFile::setStructure(const StructureEnum::Enum /*structure*/)
{
    /* does nothing since focuss apply to all structures */
}

/**
 * @return Get access to the file's metadata.
 */
GiftiMetaData*
NeuroglancerAnnotationFile::getFileMetaData()
{
    return m_fileMetaData.get();
}

/**
 * @return Get access to unmodifiable file's metadata.
 */
const GiftiMetaData*
NeuroglancerAnnotationFile::getFileMetaData() const
{
    return m_fileMetaData.get();
}

/**
 * Clear the focus file.
 */
void
NeuroglancerAnnotationFile::clear()
{
    CaretDataFile::clear();
    m_fileMetaData->clear();
    initializeIjkToXyzTransformationMatrix();
}

/**
 * @return Is this foci file modified?
 */
bool
NeuroglancerAnnotationFile::isModified() const
{
    if (CaretDataFile::isModified()) {
        return true;
    }
    if (m_fileMetaData->isModified()) {
        return true;
    }
    
    return false;
}

/**
 * Clear the modification status of this foci file.
 */
void
NeuroglancerAnnotationFile::clearModified()
{
    CaretDataFile::clearModified();
    
    m_fileMetaData->clearModified();
}

/**
 * Add a property info to this file
 */
void
NeuroglancerAnnotationFile::addPropertyInfo(NeuroglancerPropertyInfo* propertyInfo)
{
    propertyInfo->setPropertyIndex(m_propertyInfos.size());
    m_propertyInfos.emplace_back(propertyInfo);
    
    if (propertyInfo->isLabels()) {
        CaretAssert(propertyInfo->getLabelGroup());
        propertyInfo->getLabelGroup()->sortChildren(0);
        m_labelTreeModel->appendRow(propertyInfo->getLabelGroup());
    }
}

/**
 * Add an annotation to this file
 * @param annotation
 *    Annontation added to this file (file takes ownership of the annotation)
 */
void
NeuroglancerAnnotationFile::addAnnotation(NeuroglancerAnnotation* annotation)
{
    m_annotations.emplace_back(annotation);
}

/**
 * @return Number of annotations in the file
 */
int32_t
NeuroglancerAnnotationFile::getNumberOfAnnotations() const
{
    return m_annotations.size();
}

/**
 * @returns Annotation at the given index
 * @param index
 *    Index of the annotation
 */
const NeuroglancerAnnotation*
NeuroglancerAnnotationFile::getAnnotation(const int32_t index) const
{
    CaretAssertVectorIndex(m_annotations, index);
    return m_annotations[index].get();
}

/**
 * @returns Annotation with the given Unique ID or NULL if not found
 * @param uniqueID
 *    Unique of the annotation
 */
const NeuroglancerAnnotation*
NeuroglancerAnnotationFile::getAnnotationWithUniqueID(const uint64_t uniqueID) const
{
    for (const auto& ann : m_annotations) {
        if (ann->getUniqueID() == uniqueID) {
            return ann.get();
        }
    }
    return NULL;
}


/**
 * @return The label models
 */
std::vector<FeatureLabelGroup*>
NeuroglancerAnnotationFile::getLabelGroups() const
{
    std::vector<FeatureLabelGroup*> labelGroups;
    
    for (auto& pi : m_propertyInfos) {
        if (pi->isLabels()) {
            labelGroups.push_back(pi->getLabelGroup());
        }
    }
    
    return labelGroups;
}

/**
 * Pointer to the feature label tree
 */
FeatureLabelGroupTree*
NeuroglancerAnnotationFile::getFeatureLabelGroupTree() const
{
    if ( ! m_labelTreeModelSortedFlag) {
        m_labelTreeModelSortedFlag = true;
        m_labelTreeModel->sort(0);
    }
    return m_labelTreeModel.get();
}

/**
 * @return Color properties for display in a combo box
 */
std::vector<ComboBoxItemInterface*>
NeuroglancerAnnotationFile::getColorPropertiesForComboBox() const
{
    std::vector<ComboBoxItemInterface*> colorProperties;
    
    for (auto& pi : m_propertyInfos) {
        if (pi->getDataType() == NeuroglancerPropertyDataTypeEnum::RGBA) {
            colorProperties.push_back(pi.get());
        }
    }

    return colorProperties;
}

/**
 * @return The property used to color the annotations, or nullptr if
 *    annotations are not colored by a property.
 */
NeuroglancerPropertyInfo*
NeuroglancerAnnotationFile::getSelectedColorProperty()
{
    validateSelectedColorProperty();
    return m_selectedColorProperty;
}

/**
 * @return The property used to color the annotations (const version), or
 *    nullptr if annotations are not colored by a property.
 */
const NeuroglancerPropertyInfo*
NeuroglancerAnnotationFile::getSelectedColorProperty() const
{
    validateSelectedColorProperty();
    return m_selectedColorProperty;
}

/**
 * Set the property used to color the annotations.
 *
 * The property is not owned by this file.  It must remain valid for as long
 * as it is the selected property.
 *
 * @param colorProperty
 *    The property for coloring, or nullptr to clear the selection.
 */
void
NeuroglancerAnnotationFile::setSelectedColorProperty(NeuroglancerPropertyInfo* colorProperty)
{
    if (m_selectedColorProperty != colorProperty) {
        m_annotationColoringValidFlag = false;
    }
    m_selectedColorProperty = colorProperty;
    validateSelectedColorProperty();
    updateColoring();
}

/**
 * Ensure the selected color property is valid
 */
void
NeuroglancerAnnotationFile::validateSelectedColorProperty() const
{
    if (m_selectedColorProperty != nullptr) {
        for (const auto& p : m_propertyInfos) {
            if ((p.get() == m_selectedColorProperty)
                && (p->getDataType() == NeuroglancerPropertyDataTypeEnum::RGBA)) {
                /*
                 * Selection is valid
                 */
                return;
            }
        }
    }
        
    /*
     * Select the first property that is RGBA
     */
    m_selectedColorProperty = NULL;
    for (const auto& p : m_propertyInfos) {
        if (p->getDataType() == NeuroglancerPropertyDataTypeEnum::RGBA) {
            m_selectedColorProperty = p.get();
            break;
        }
    }
    
    /*
     * If we got here, the color has changed
     */
    if (m_selectedColorProperty != NULL) {
        m_annotationColoringValidFlag = false;
    }
    else {
        /*
         * If no coloring, default coloring is used
         */
        m_annotationColoringValidFlag = true;
    }
}

/**
 * Set coloring for annotations
 */
void
NeuroglancerAnnotationFile::updateColoring()
{
    if (m_annotationColoringValidFlag) {
        return;
    }
    m_displayedAnnotationsPrimitive.reset();
 
    const NeuroglancerPropertyInfo* colorProperty(getSelectedColorProperty());
    if (colorProperty != NULL) {
        const int32_t propertyIndex(colorProperty->getPropertyIndex());
        
        CaretAssert(propertyIndex >= 0);
        
        const int64_t numAnn(m_annotations.size());
        #pragma omp CARET_PARFOR schedule(static)
        for (int64_t i = 0; i < numAnn; i++) {
            CaretAssertVectorIndex(m_annotations, i);
            m_annotations[i]->setRgbaFromPropertyAtIndex(propertyIndex);
        }

        printDebugAnnotations();
    }
    m_annotationColoringValidFlag = true;
}

/**
 * @return All properties information
 */
const std::vector<const NeuroglancerPropertyInfo*>
NeuroglancerAnnotationFile::getAllPropertyInfos() const
{
    std::vector<const NeuroglancerPropertyInfo*> propInfo;
    
    for (const auto& p : m_propertyInfos) {
        propInfo.push_back(p.get());
    }
    
    return propInfo;
}

/**
 * @return Property with the given name (description)
 * @param name
 *    Name of property
 */
NeuroglancerPropertyInfo*
NeuroglancerAnnotationFile::getPropertyWithName(const AString& name)
{
    for (const auto& p : m_propertyInfos) {
        if (p->getDescription() == name) {
            return p.get();
        }
    }

    return NULL;
}

/**
 * @return Property info at the given index or NULL if invalid index
 * @param propertyIndex
 *    Index of the propertry
 */
const NeuroglancerPropertyInfo*
NeuroglancerAnnotationFile::getPropertyAtIndex(const int32_t propertyIndex) const
{
    NeuroglancerPropertyInfo* propInfoOut(NULL);
    const int32_t numProps(m_propertyInfos.size());
    if ((propertyIndex >= 0)
        && (propertyIndex < numProps)) {
        propInfoOut = m_propertyInfos[propertyIndex].get();
    }
    
    return propInfoOut;
}

/**
 * @return Matrix for transforming IJK to XYZ
 */
Matrix4x4
NeuroglancerAnnotationFile::getIjkToXyzTransformationMatrix()
{
    return m_ijkToXyzTransformationMatrix;
}

/**
 * @return Matrix for transforming IJK to XYZ
 */
const Matrix4x4
NeuroglancerAnnotationFile::getIjkToXyzTransformationMatrix() const
{
    return m_ijkToXyzTransformationMatrix;
}

/**
 * Set the transformation matrix that converts voxel indices (IJK) to
 * coordinates (XYZ).
 *
 * @param matrix
 *    The new transformation matrix.
 */
void
NeuroglancerAnnotationFile::setIjkToXyzTransformationMatrix(const Matrix4x4& matrix)
{
    if (matrix != m_ijkToXyzTransformationMatrix) {
        m_ijkToXyzTransformationMatrix = matrix;
        updateAnnotationsXYZ();
    }
}

/**
 * Set one component of the IJK to XYZ transformation matrix.
 *
 * @param row
 *    Row of the component, in [0, 3].
 * @param column
 *    Column of the component, in [0, 3].
 * @param value
 *    New value for the component.
 */
void
NeuroglancerAnnotationFile::setIjkToXyzTransformationMatrixComponent(const int32_t row,
                                                                     const int32_t column,
                                                                     const float value)
{
    CaretAssertMessage((row >= 0) && (row < 4), "Row must be in [0, 3]");
    CaretAssertMessage((column >= 0) && (column < 4), "Column must be in [0, 3]");
    if ((row < 0) || (row > 3)
        || (column < 0) || (column > 3)) {
        return;
    }
    
    if (m_ijkToXyzTransformationMatrix.getMatrixElement(row, column) != value) {
        m_ijkToXyzTransformationMatrix.setMatrixElement(row,
                                                        column,
                                                        static_cast<double>(value));
        updateAnnotationsXYZ();
    }
}

/**
 * @return Flag indicating orientation is: (Left, Negative X), (Posterior, Positive Z), (Inferior, PosY)
 * when drawing annotations.
 */
bool
NeuroglancerAnnotationFile::isLeftNegxPosteriorPoszInferiorPosYOrientation() const
{
    return m_leftNegxPosteriorPoszInferiorPosYOrientationFlag;
}

/**
 * Set flag indicating orientation is: (Left, Negative X), (Posterior, Positive Z), (Inferior, PosY)
 * when drawing annotations.
 */
void
NeuroglancerAnnotationFile::setLeftNegxPosteriorPoszInferiorPosYOrientation(const bool status)
{
    m_leftNegxPosteriorPoszInferiorPosYOrientationFlag = status;
}

/**
 * Initialize the IJK to XYZ transformation matrix.
 */
void
NeuroglancerAnnotationFile::initializeIjkToXyzTransformationMatrix()
{
    /*
     Matrix is contained in the URL for the neuroglancer web page.
     Look for the "matrix as shown below.
     
     {
     "type": "annotation",
     "name": "cells",
     "source": {
     "url": "precomputed://https://allen-hmba-releases.s3.us-west-2.amazonaws.com/neuroglancer/HMBA-MERSCOPE-QM23.50.001-BG/20250630/donor/cells",
     "transform": {
     "matrix": [
     [1, 0, 0, 0],
     [0, 0, -1, 0],
     [0, -1, 0, 0]
     ],
     "outputDimensions": {
     "x": [0.001, "m"],
     "y": [0.001, "m"],
     "z": [0.001, "m"]
     }
     }
     },
     */
    
    m_ijkToXyzTransformationMatrix.setRow(0,  1.0,  0.0,  0.0,   0.0);
    m_ijkToXyzTransformationMatrix.setRow(1,  0.0,  0.0, -1.0,   0.0);
    m_ijkToXyzTransformationMatrix.setRow(2,  0.0, -1.0,  0.0,   0.0);
    m_ijkToXyzTransformationMatrix.setRow(3,  0.0,  0.0,  0.0,   1.0);
    
    m_leftNegxPosteriorPoszInferiorPosYOrientationFlag = true;
}

/**
 * Read the data file.
 *
 * @param filename
 *    Name of the data file.
 * @throws DataFileException
 *    If the file was not successfully read.
 */
void
NeuroglancerAnnotationFile::readFile(const AString& filename)
{
    clear();
    
    checkFileReadability(filename);
    
    NeuroglancerAnnotationFileImporter importer(this);
    importer.readFile(filename);
    
    setFileName(filename);
    
    updateDisplayedAnnotations();
    
    updateColoring();
    
    updateAnnotationsXYZ();

    clearModified();
}

/**
 * Write the data file.
 *
 * @param filename
 *    Name of the data file.
 * @throws DataFileException
 *    If the file was not successfully written.
 */
void
NeuroglancerAnnotationFile::writeFile(const AString& filename)
{
    throw DataFileException("Writing of NeuroglancerAnnotationFile is not supported for "
                            + filename);
}

/**
 * Save subclass data to the scene.
 *
 * @param sceneAttributes
 *    Attributes for the scene.  Scenes may be of different types
 *    (full, generic, etc) and the attributes should be checked when
 *    restoring the scene.
 *
 * @param sceneClass
 *     sceneClass to which data members should be added.  Will always
 *     be valid (non-NULL).
 */
void
NeuroglancerAnnotationFile::saveFileDataToScene(const SceneAttributes* sceneAttributes,
                                 SceneClass* sceneClass)
{
    CaretDataFile::saveFileDataToScene(sceneAttributes,
                                       sceneClass);
    m_sceneAssistant->saveMembers(sceneAttributes,
                                  sceneClass);
    
    const NeuroglancerPropertyInfo* colorProperty(getSelectedColorProperty());
    if (colorProperty != NULL) {
        sceneClass->addString("selectedColorProperty",
                              colorProperty->getDescription());
    }
    
    for (const auto& p : m_propertyInfos) {
        SceneClass* propInfoSceneClass(p->saveToScene(sceneAttributes,
                                                      p->getDescription()));
        if (propInfoSceneClass != NULL) {
            sceneClass->addClass(propInfoSceneClass);
        }
    }
    
    float m16[16];
    m_ijkToXyzTransformationMatrix.getMatrixForOpenGL(m16);
    sceneClass->addFloatArray("m_ijkToXyzTransformationMatrix", m16, 16);
}

/**
 * Restore file data from the scene.
 *
 * @param sceneAttributes
 *    Attributes for the scene.  Scenes may be of different types
 *    (full, generic, etc) and the attributes should be checked when
 *    restoring the scene.
 *
 * @param sceneClass
 *     sceneClass for the instance of a class that implements
 *     this interface.  Will NEVER be NULL.
 */
void
NeuroglancerAnnotationFile::restoreFileDataFromScene(const SceneAttributes* sceneAttributes,
                                      const SceneClass* sceneClass)
{
    m_annotationColoringValidFlag = false;
    
    CaretDataFile::restoreFileDataFromScene(sceneAttributes,
                                            sceneClass);
    m_sceneAssistant->restoreMembers(sceneAttributes,
                                     sceneClass);
    
    const AString colorPropertyName(sceneClass->getStringValue("selectedColorProperty"));
    if ( ! colorPropertyName.isEmpty()) {
        NeuroglancerPropertyInfo* propertyInfo(getPropertyWithName(colorPropertyName));
        if (propertyInfo != NULL) {
            if (propertyInfo->getDataType() == NeuroglancerPropertyDataTypeEnum::RGBA) {
                setSelectedColorProperty(propertyInfo);
            }
        }
    }
    
    for (const auto& p : m_propertyInfos) {
        const SceneClass* propInfoSceneClass(sceneClass->getClass(p->getDescription()));
        if (propInfoSceneClass != NULL) {
            p->restoreFromScene(sceneAttributes,
                                propInfoSceneClass);
        }
    }
    
    float m16[16];
    if (sceneClass->getFloatArrayValue("m_ijkToXyzTransformationMatrix", m16, 16) == 16) {
        m_ijkToXyzTransformationMatrix.setMatrixFromOpenGL(m16);
    }
    else {
        initializeIjkToXyzTransformationMatrix();
    }
    
    updateDisplayedAnnotations();
    
    updateAnnotationsXYZ();
}

/**
 * Update the displayed annotations
 */
void
NeuroglancerAnnotationFile::updateDisplayedAnnotations()
{
    m_labelTreeModel->updateCheckedStatusOfAllChildren();
    
    std::vector<const NeuroglancerPropertyInfo*> allPropInfos(getAllPropertyInfos());
    
    const int64_t numAnn(m_annotations.size());
    #pragma omp CARET_PARFOR schedule(static)
    for (int64_t i = 0; i < numAnn; i++) {
        CaretAssertVectorIndex(m_annotations, i);
        m_annotations[i]->updateDisplayedStatus(allPropInfos);
    }
    m_displayedAnnotationsPrimitive.reset();
    m_identificationPrimitive.reset();
}

/**
 * @return Points primitive containing the displayed annotations.  It is kept (so that its
 * OpenGL buffers are reused) until coloring or display status of the annotations changes.
 * @param identificationFlag
 *    If true, the RGB color of each point is the index of its annotation
 */
GraphicsPrimitiveV3fC4ub*
NeuroglancerAnnotationFile::getDisplayedAnnotationsPrimitive(const bool identificationFlag) const
{
    std::unique_ptr<GraphicsPrimitiveV3fC4ub>& primitive(identificationFlag
                                                         ? m_identificationPrimitive
                                                         : m_displayedAnnotationsPrimitive);
    if ( ! primitive) {
        primitive.reset(new GraphicsPrimitiveV3fC4ub(GraphicsPrimitive::PrimitiveType::OPENGL_POINTS));
        primitive->setUsageTypeAll(GraphicsPrimitive::UsageType::MODIFIED_ONCE_DRAWN_MANY_TIMES);
        primitive->setReleaseInstanceDataMode(GraphicsPrimitive::ReleaseInstanceDataMode::ENABLED);
        const int32_t numAnn(m_annotations.size());
        primitive->reserveForNumberOfVertices(numAnn);
        for (int32_t i = 0; i < numAnn; i++) {
            const NeuroglancerAnnotation* ann(m_annotations[i].get());
            if (ann->isDisplayed()) {
                const uint8_t indexRGBA[4] {
                    static_cast<uint8_t>(i >> 16),
                    static_cast<uint8_t>(i >> 8),
                    static_cast<uint8_t>(i),
                    255
                };
                primitive->addVertex(ann->getIJK(),
                                     (identificationFlag ? indexRGBA : ann->getRgba()));
            }
        }
    }
    return primitive.get();
}

void
/**
 * Update the XYZ for all annotations
 */
NeuroglancerAnnotationFile::updateAnnotationsXYZ()
{
    std::set<uint64_t> debugIDs(NeuroglancerAnnotationFileImporter::getAnnotionsUniqueIDsForDebugging());
    
    const int64_t numAnn(m_annotations.size());
    #pragma omp CARET_PARFOR schedule(static)
    for (int64_t i = 0; i < numAnn; i++) {
        CaretAssertVectorIndex(m_annotations, i);
        m_annotations[i]->updateXYZ(m_ijkToXyzTransformationMatrix);
    }

    printDebugAnnotations();
}

/**
 * Print info about some annotations for debugging
 */
void
NeuroglancerAnnotationFile::printDebugAnnotations()
{
    const bool printFlag(false);
    if ( ! printFlag) {
        return;
    }
    
    std::set<uint64_t> debugIDs(NeuroglancerAnnotationFileImporter::getAnnotionsUniqueIDsForDebugging());
    if ( ! debugIDs.empty()) {
        std::cout << "IJK to XYZ Matrix" << std::endl;
        std::cout << m_ijkToXyzTransformationMatrix.toFormattedString("   ") << std::endl;
    }
    for (uint64_t id : debugIDs) {
        const NeuroglancerAnnotation* ann(getAnnotationWithUniqueID(id));
        if (ann != NULL) {
            const uint8_t* rgba(ann->getRgba());
            AString rHex(AString::number(rgba[0], 16));
            AString gHex(AString::number(rgba[1], 16));
            AString bHex(AString::number(rgba[2], 16));
            AString aHex(AString::number(rgba[3], 16));
            std::cout << "Annotation UniqueID=" << ann->getUniqueID() << std::endl;
            std::cout << "   IJK=" << ann->getIJK().toString() << std::endl;
            std::cout << "   XYZ=" << ann->getXYZ().toString() << std::endl;
            std::cout << "   RGBA=" << AString::fromNumbers(rgba, 4) << std::endl;
            std::cout << "   RGBA Hex=" << rHex << ", " << gHex << ", " << bHex << ", " << aHex << std::endl;
        }
    }
}

/**
 * @return Names (absolute path) of all child data files of this file.
 * This includes the by_id and other directories and fiile in the
 * hierarchy in the same directory as the 'info' file.
 *
 * It is not necessary to read the 'info' file so calling the static method
 * will be faster if the 'info' file has not been read.
 */
std::vector<AString>
NeuroglancerAnnotationFile::getChildDataFilePathNames() const
{
    return getChildDataFilePathNames(getFileName());
}

/**
 * @return Names (absolute path) of all child data files of the given 'info' file.
 * This includes the by_id and other directories and fiile in the
 * hierarchy in the same directory as the 'info' file.
 * @param infoFileName
 *   Absolute path to 'info' file.
 */
std::vector<AString>
NeuroglancerAnnotationFile::getChildDataFilePathNames(const AString infoFileName)
{
    std::vector<AString> namesOut;
    
    const QFileInfo fileInfo(infoFileName);
    if (fileInfo.fileName() != "info") {
        const AString message("Name of file passed to NeuroglancerAnnotationFile::getChildDataFilePathNames "
                              "must be 'info'.  Name is \""
                              + infoFileName
                              + "\"");
        CaretAssertMessage(0, message);
        CaretLogSevere(message);
        return namesOut;
    }
    
    if ( ! fileInfo.isAbsolute()) {
        const AString message("'info' file must be an absolute path.  Input 'info' file is \""
                              + infoFileName
                              + "\"");
        CaretAssertMessage(0, message);
        CaretLogSevere(message);
        return namesOut;
    }
    /*
     * It appears that a neuroglancer data set consists of an
     * 'info' file and all other files are in sub-directories
     * named 'by_id', 'rel_cluster_annotation_ind', 'spatial#', etc.
     *
     * So only include files that are directories at the same
     * level of the 'info' file.   Note: that usesrs could put
     * other files in the same directory as the 'info' file
     * and we want to exclude these files.  Also note that
     * we exclude "." and "..".
     */
    QDirIterator infoDirIterator(fileInfo.path(),
                                 (QDir::Dirs
                                  | QDir::NoDotAndDotDot));
    while (infoDirIterator.hasNext()) {
        /*
         * Use QDirIterator to find files recursively.
         * Note: that symbolic links are not followed.
         */
        QDirIterator dirIterator(infoDirIterator.next(),
                                 QDir::Files,
                                 QDirIterator::Subdirectories);
        while (dirIterator.hasNext()) {
            namesOut.push_back(dirIterator.next());
        }
    }
    
    return namesOut;
    
}

