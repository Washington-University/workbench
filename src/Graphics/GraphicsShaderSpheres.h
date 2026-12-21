#ifndef __GRAPHICS_SHADER_SPHERES_H__
#define __GRAPHICS_SHADER_SPHERES_H__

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

#include "GraphicsShaderBase.h"
#include "RgbaUnsignedByte.h"


namespace caret {

    class GraphicsShaderSpheres : public GraphicsShaderBase {
        
    public:
        static bool drawSpheres(const std::vector<float>& sphereXYZs,
                                const float diameterMillimeters,
                                const RgbaUnsignedByte& rgba,
                                const bool viewingFromRightFlag);
        
        static bool drawSpheres(const std::vector<float>& sphereXYZs,
                                const float diameterMillimeters,
                                const std::vector<uint8_t>& sphereRGBAs,
                                const bool viewingFromRightFlag);
        
        static void deleteShaderSphere();
        
        virtual ~GraphicsShaderSpheres();
        
        GraphicsShaderSpheres(const GraphicsShaderSpheres&) = delete;

        GraphicsShaderSpheres& operator=(const GraphicsShaderSpheres&) = delete;
        

        // ADD_NEW_METHODS_HERE

    protected:
        virtual void bindAttributeLocations() override;
        
    private:
        /**
         * Mode for coloring
         */
        enum class ColorMode {
            /**
             * All spheres one color
             */
            ONE_COLOR,
            /**
             * Color for each sphere
             */
            PER_SPHERE,
        };
        
        GraphicsShaderSpheres();
        
        static bool drawSpheresPrivate(const std::vector<float>& sphereXYZs,
                                       const std::vector<uint8_t>& sphereRGBAs,
                                       const RgbaUnsignedByte& rgba,
                                       const ColorMode colorMode,
                                       const float diameterMillimeters,
                                       const bool viewingFromRightFlag);
        
        AString getVertexShaderSource() const;
        
        AString getFragmentShaderSource() const;
        
        bool m_validFlag = false;
        
        static GraphicsShaderSpheres* s_sphereDrawing;
        
        // ADD_NEW_MEMBERS_HERE

    };
    
#ifdef __GRAPHICS_SHADER_SPHERES_DECLARE__
    GraphicsShaderSpheres* GraphicsShaderSpheres::s_sphereDrawing = NULL;
#endif // __GRAPHICS_SHADER_SPHERES_DECLARE__

} // namespace
#endif  //__GRAPHICS_SHADER_SPHERES_H__
