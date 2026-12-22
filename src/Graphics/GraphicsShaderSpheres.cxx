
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

#define __GRAPHICS_SHADER_SPHERES_DECLARE__
#include "GraphicsShaderSpheres.h"
#undef __GRAPHICS_SHADER_SPHERES_DECLARE__

#include <cmath>

#include "CaretAssert.h"
#include "CaretLogger.h"
#include "GraphicsShapeOptimizedDrawing.h"

using namespace caret;


    
/**
 * \class caret::GraphicsShaderSpheres 
 * \brief Shader for drawing spheres
 * \ingroup Graphics
 *
 * Much of this code written by Claude.
 */

/**
 * Draw spheres at the given coordinates with the given radius and all in same RGBA
 * @param spheresXYZs
 *    XYZs of the spheres
 * @param diameterMillimeters
 *    Diameter of the spheres in millimeters
 * @param rgba
 *    RGBA coloring of the spheres
 * @param viewingFromRightFlag
 *    True if view is right lateral or left medial (this is due to incorrect viewing that works)
 * @return
 *    True if drawing was successful
 */
bool
GraphicsShaderSpheres::drawSpheres(const std::vector<float>& sphereXYZs,
                                   const float diameterMillimeters,
                                   const RgbaUnsignedByte& rgba,
                                   const bool viewingFromRightFlag)
{
    const std::vector<uint8_t> emptySphereRGBAs;
    return drawSpheresPrivate(sphereXYZs,
                              emptySphereRGBAs,
                              rgba,
                              ColorMode::ONE_COLOR,
                              diameterMillimeters,
                              viewingFromRightFlag);
}

/**
 * Draw spheres at the given coordinates with the given radius and per sphere RGBA
 * @param spheresXYZs
 *    XYZs of the spheres
 * @param diameterMillimeters
 *    Diameter of the spheres in millimeters
 * @param rgba
 *    RGBA coloring of the spheres
 * @param viewingFromRightFlag
 *    True if view is right lateral or left medial (this is due to incorrect viewing that works)
 * @return
 *    True if drawing was successful
 */
bool
GraphicsShaderSpheres::drawSpheres(const std::vector<float>& sphereXYZs,
                                   const float diameterMillimeters,
                                   const std::vector<uint8_t>& rgba,
                                   const bool viewingFromRightFlag)
{
    const RgbaUnsignedByte unusedRGBA;
    return drawSpheresPrivate(sphereXYZs,
                              rgba,
                              unusedRGBA,
                              ColorMode::PER_SPHERE,
                              diameterMillimeters,
                              viewingFromRightFlag);
}

/**
 * Draw spheres at the given coordinates with the given radius and RGBA
 * @param sphereXYZs
 *    XYZs of the spheres
 * @param sphereRGBAs
 *    Per sphere color used when colorMode is PER_SPHERE
 * @param oneColorRGBA
 *    This color is used for all spheres when colorMode is ONE_COLOR
 * @param diameterMillimeters
 *    Diameter of the spheres in millimeters
 * @param viewingFromRightFlag
 *    True if view is right lateral or left medial (this is due to incorrect viewing that works)
 * @return
 *    True if drawing was successful
 */
bool
GraphicsShaderSpheres::drawSpheresPrivate(const std::vector<float>& sphereXYZs,
                                          const std::vector<uint8_t>& sphereRGBAs,
                                          const RgbaUnsignedByte& oneColorRGBA,
                                          const ColorMode colorMode,
                                          const float diameterMillimeters,
                                          const bool viewingFromRightFlag)
{
    logOpenGLError(s_sphereDrawing, "Start of drawSpheres");
    
    if (sphereXYZs.empty()) {
        return true;
    }
    
    if (s_sphereDrawing == NULL) {
        s_sphereDrawing = new GraphicsShaderSpheres();
    }
    CaretAssert(s_sphereDrawing);
    
    if (s_sphereDrawing->m_validFlag) {
        const float radius(diameterMillimeters / 2.0);
        std::vector<float>   centers;        // 3 floats per vertex
        std::vector<uint8_t> colors;         // 4 bytes per vertex
        std::vector<float>   cornerData;     // 2 floats per vertex
        
        bool perSphereColorFlag(false);
        switch (colorMode) {
            case ColorMode::ONE_COLOR:
                break;
            case ColorMode::PER_SPHERE:
                perSphereColorFlag = true;
                CaretAssert((sphereXYZs.size() / 3)
                            == (sphereRGBAs.size() / 4));
                break;
        }
        
        /*
         * Sphere is drawn as a billboard consisting of two triangles
         */
        static const float corners[6][2] = {
            {-1.f, -1.f}, { 1.f, -1.f}, { 1.f,  1.f},   // triangle 1
            {-1.f, -1.f}, { 1.f,  1.f}, {-1.f,  1.f}    // triangle 2
        };

        const size_t numSpheres(sphereXYZs.size() / 3);
        for (size_t i = 0; i < numSpheres; i++) {
            const size_t i3(i * 3);
            const size_t i4(i * 4);
            const float x(sphereXYZs[i3]);
            const float y(sphereXYZs[i3+1]);
            const float z(sphereXYZs[i3+2]);
            
            /*
             * Two triangles contain 6 vertices
             * Would a triangle strip with 4 vertices work?
             * Corner data: Instead of two vertices an index (1 to 6) to the corners?
             */
            for (int v = 0; v < 6; v++) {
                centers.insert(centers.end(), { x, y, z });
                if (perSphereColorFlag) {
                    CaretAssertVectorIndex(sphereRGBAs, (long)i4 + 3);
                    colors.insert(colors.end(),
                                  { sphereRGBAs[i4], sphereRGBAs[i4+1], sphereRGBAs[i4+2], sphereRGBAs[i4+3] });
                }
                cornerData.insert(cornerData.end(),
                                    { corners[v][0], corners[v][1] });
            }
        }
        
        logOpenGLError(s_sphereDrawing, "Before useProgram");
        
        s_sphereDrawing->useProgram();
        const GLuint programObject(s_sphereDrawing->getProgramObject());
        
        glPushAttrib(GL_ENABLE_BIT
                     | GL_POLYGON_BIT);
        
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        
        float m[16];
        glGetFloatv(GL_MODELVIEW_MATRIX, m);
        const float scale(sqrt(m[0]*m[0] + m[1]*m[1] + m[2]*m[2]));

        float oneColorRgbaFloat[4];
        oneColorRGBA.getRgbaAsFloat(oneColorRgbaFloat);
        
        /*
         * Float is passed into a shading as if lit by a simple light
         */
        const float shading(glIsEnabled(GL_LIGHTING)
                            ? 1.0    /* enable shading to appear lit and has 3D shape */
                            : 0.0);  /* flat disks */
        logOpenGLError(s_sphereDrawing, "Before uniforms");
        glUniform1f(glGetUniformLocation(programObject, "modelViewScale"), scale);
        glUniform1f(glGetUniformLocation(programObject, "shading"), shading);
        glUniform1f(glGetUniformLocation(programObject, "radius"), radius);
        glUniform1i(glGetUniformLocation(programObject, "rightViewKludgeFlag"), (viewingFromRightFlag ? 1 : 0));
        glUniform4fv(glGetUniformLocation(programObject, "fixedColor"), 1, oneColorRgbaFloat);
        glUniform1i(glGetUniformLocation(programObject, "fixedColorFlag"), ( ( ! perSphereColorFlag) ? 1 : 0));
        
        logOpenGLError(s_sphereDrawing, "After uniforms");
        
        glEnableClientState(GL_VERTEX_ARRAY);
        if (perSphereColorFlag) {
            glEnableClientState(GL_COLOR_ARRAY);
        }
        glEnableVertexAttribArray(1);
        
        glVertexPointer(3, GL_FLOAT, 0, centers.data());
        if (perSphereColorFlag) {
            glColorPointer(4, GL_UNSIGNED_BYTE, 0, colors.data());
        }
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, cornerData.data());
        
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)(numSpheres * 6));
        
        glDisableVertexAttribArray(1);
        if (perSphereColorFlag) {
            glDisableClientState(GL_COLOR_ARRAY);
        }
        glDisableClientState(GL_VERTEX_ARRAY);
        
        s_sphereDrawing->unuseProgram();
        
        glPopAttrib();
        
        return true;
        
    }
        
    return false;
}

/**
 * Destroy the sphere shader if it exists
 */
void
GraphicsShaderSpheres::deleteShaderSphere()
{
    if (s_sphereDrawing != NULL) {
        delete s_sphereDrawing;
        s_sphereDrawing = NULL;
    }
}


/**
 * Constructor.
 */
GraphicsShaderSpheres::GraphicsShaderSpheres()
: GraphicsShaderBase("Sphere Points")
{
    FunctionResult vertexResult(setupVertexShader(getVertexShaderSource()));
    if (vertexResult.isError()) {
        CaretLogSevere(getShaderName()
                       + " creating vertex shader: "
                       + vertexResult.getErrorMessage());
        return;
    }
    
    
    FunctionResult fragmentResult(setupFragmentShader(getFragmentShaderSource()));
    if (fragmentResult.isError()) {
        CaretLogSevere(getShaderName()
                       + " creating fragment shader: "
                       + fragmentResult.getErrorMessage());
        return;
    }
    
    FunctionResult progLinkResult(createAndLinkProgram());
    if (progLinkResult.isError()) {
        CaretLogSevere(getShaderName()
                       + " creating program: "
                       + progLinkResult.getErrorMessage());
        return;
    }
    
    logOpenGLError(s_sphereDrawing, "After create/link program");
    
    m_validFlag = true;
}

/**
 * Destructor.
 */
GraphicsShaderSpheres::~GraphicsShaderSpheres()
{
}

/**
 * Bind the attributes.   Called by GraphicsShaderBase
 */
void
GraphicsShaderSpheres::bindAttributeLocations()
{
    glBindAttribLocation(getProgramObject(), 1, "cornerData");
}


AString
GraphicsShaderSpheres::getVertexShaderSource() const
{
    std::string source(R"(
#version 120

// x,y = quad corner (-1 or +1)
attribute vec2 cornerData;

uniform float modelViewScale;   // scale extracted from the modelview matrix (computed on the CPU)
uniform float radius;           // radius of spheres
uniform vec4  fixedColor;       // RGBA for fixed color
uniform int   fixedColorFlag;   // If non-zero, use fixed color else per vertex color

varying vec2  quadCoord;          // -1..1 across the quad
varying vec3  eyeCenter;
varying float eyeRadius;
varying vec4  sphereColor;

void main() {
    // gl_Vertex holds the sphere center and is repeated for all 6 vertices of a sphere

    // Eye coordinate of the vertex (also known as camera space)
    // Space as seen from camera's point of view
    vec4 eye = gl_ModelViewMatrix * gl_Vertex;

    eyeCenter   = eye.xyz;
    eyeRadius   = radius * modelViewScale;
    quadCoord   = cornerData.xy;

    // Set color of sphere to fixed or vertex color
    if (fixedColorFlag != 0) {
        sphereColor = fixedColor;
    }
    else {
        sphereColor = gl_Color;
    }

    // Expand the billboard in eye space so it always faces the camera
    // two triangles define the sphere and this scales the triangle
    // coorinate to make the triangle larger or smaller
    eye.xy += cornerData.xy * eyeRadius;

    // Converts to clipping space
    gl_Position = gl_ProjectionMatrix * eye;
}
)");
    return source;
}

AString
GraphicsShaderSpheres::getFragmentShaderSource() const
{
    std::string source(R"(
#version 120

uniform float shading;            // 0.0 = pure solid color, 1.0 = headlight shaded
uniform int rightViewKludgeFlag;  // Temporary use, that accounts for a bad implementation of right lateral/left medial view

varying vec2  quadCoord;
varying vec3  eyeCenter;
varying float eyeRadius;
varying vec4  sphereColor;

void main() {
    // dot of vector with itself is magnitude squared
    float r2 = dot(quadCoord, quadCoord);
    if (r2 > 1.0) {
        discard;                  // outside the sphere's silhouette
    }

    float z = sqrt(1.0 - r2);     // 0..1 height of the sphere surface

    // Eye-space z of this surface point (camera looks down -z)
    float eyeZ = eyeCenter.z + z * eyeRadius;

    if (rightViewKludgeFlag != 0) {
        eyeZ = eyeCenter.z - z * eyeRadius;
    }

    // Orthographic depth is linear in eye z (w == 1)
    // ndc -> normalized depth coordinate
    float ndcZ = gl_ProjectionMatrix[2][2] * eyeZ + gl_ProjectionMatrix[2][3]; // was generated this way but wrong: [3][2];
    gl_FragDepth = 0.5 * (gl_DepthRange.diff * ndcZ
                          + gl_DepthRange.near + gl_DepthRange.far);

    // sharding is 0 or 1 and "lights" the sphere
    float lighting = mix(1.0, 0.3 + 0.7 * z, shading);
    gl_FragColor = vec4(sphereColor.rgb * lighting, sphereColor.a);
}
)");
    return source;
}

