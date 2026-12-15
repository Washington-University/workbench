#ifndef __GRAPHICS_SHADER_BASE_H__
#define __GRAPHICS_SHADER_BASE_H__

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

#include "CaretObject.h"
#include "CaretOpenGLInclude.h"
#include "FunctionResult.h"

namespace caret {

    class GraphicsShaderBase : public CaretObject {
        
    public:
        GraphicsShaderBase(const AString& shaderName);
        
        virtual ~GraphicsShaderBase();
        
        GraphicsShaderBase(const GraphicsShaderBase&) = delete;

        GraphicsShaderBase& operator=(const GraphicsShaderBase&) = delete;

        AString getShaderName() const { return m_shaderName; }
        
        // ADD_NEW_METHODS_HERE

        virtual AString toString() const;
        
    protected:
        FunctionResult setupFragmentShader(const AString& shaderSource);
        
        FunctionResult setupVertexShader(const AString& shaderSource);
        
        FunctionResult createAndLinkProgram();
        
        /*
         * Subclass MUST make calls to glBindAttributeLocation()
         * when overriding this function
         */
        virtual void bindAttributeLocations() = 0;
        
        GLuint getProgramObject() const;
        
        void useProgram();
        
        void unuseProgram();
        
        bool isShaderValid() const;
        
        AString getShaderInfoLog() const;
        
        static void logOpenGLError(const GraphicsShaderBase* shader,
                                   const AString& infoText);
        
        static FunctionResult getOpenGLError();
        
        AString getShaderObjectInfoLog(const GLuint shaderObject) const;

        AString getProgramObjectInfoLog(const GLuint programObject) const;
        
        FunctionResult createAndCompileShader(const GLenum shaderType,
                                              const AString& shaderTypeName,
                                              const AString& shaderSource,
                                              GLuint& shaderObjectOut) const;
    private:
        FunctionResult createProgram();
        
        FunctionResult linkProgram();
        
        AString m_shaderName;
        
        GLuint m_fragmentShaderObject = 0;
        
        GLuint m_vertexShaderObject = 0;
        
        GLuint m_programObject = 0;
        
        // ADD_NEW_MEMBERS_HERE

    };
    
#ifdef __GRAPHICS_SHADER_BASE_DECLARE__
    // <PLACE DECLARATIONS OF STATIC MEMBERS HERE>
#endif // __GRAPHICS_SHADER_BASE_DECLARE__

} // namespace
#endif  //__GRAPHICS_SHADER_BASE_H__
