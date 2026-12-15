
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

#define __GRAPHICS_SHADER_BASE_DECLARE__
#include "GraphicsShaderBase.h"
#undef __GRAPHICS_SHADER_BASE_DECLARE__

#include <vector>

#include "CaretAssert.h"
#include "CaretLogger.h"
using namespace caret;

/**
 * \class caret::GraphicsShaderBase
 * \brief Base class for OpenGL shader programs (vertex + fragment).
 *
 * Subclasses supply shader source code by calling setupVertexShader()
 * and setupFragmentShader(), then call createAndLinkProgram().  All
 * methods that call OpenGL require a valid, current OpenGL context.
 */

/**
 * Constructor.
 * @param shaderName
 *    Name of shader
 */
GraphicsShaderBase::GraphicsShaderBase(const AString& shaderName)
: CaretObject(),
m_shaderName(shaderName)
{
}

/**
 * Destructor.  Releases OpenGL objects.  The OpenGL context
 * in which the objects were created must be current.
 */
GraphicsShaderBase::~GraphicsShaderBase()
{
    /* Deleting the program detaches its shaders */
    if (m_programObject != 0) {
        glDeleteProgram(m_programObject);
        m_programObject = 0;
    }
    if (m_vertexShaderObject != 0) {
        glDeleteShader(m_vertexShaderObject);
        m_vertexShaderObject = 0;
    }
    if (m_fragmentShaderObject != 0) {
        glDeleteShader(m_fragmentShaderObject);
        m_fragmentShaderObject = 0;
    }
}

/**
 * @return The program object
 */
GLuint
GraphicsShaderBase::getProgramObject() const
{
    return m_programObject;
}


/**
 * Compile the fragment shader.
 *
 * @param shaderSource
 *     Source code for the fragment shader
 * @return
 *     Result of compilation; on error contains the compiler log
 */
FunctionResult
GraphicsShaderBase::setupFragmentShader(const AString& shaderSource)
{
    return createAndCompileShader(GL_FRAGMENT_SHADER,
                                  "Fragment",
                                  shaderSource,
                                  m_fragmentShaderObject);
}

/**
 * Compile the vertex shader.
 *
 * @param shaderSource
 *     Source code for the vertex shader
 * @return
 *     Result of compilation; on error contains the compiler log
 */
FunctionResult
GraphicsShaderBase::setupVertexShader(const AString& shaderSource)
{
    return createAndCompileShader(GL_VERTEX_SHADER,
                                  "Vertex",
                                  shaderSource,
                                  m_vertexShaderObject);
}

/**
 * Create the program, attach the compiled vertex and fragment
 * shaders, bind attributes, and then link the program.
 *
 * @return
 *     Result with success or failure
 */
FunctionResult
GraphicsShaderBase::createAndLinkProgram()
{
    FunctionResult programResult(createProgram());
    if (programResult.isError()) {
        return programResult;
    }
    
    /*
     * Attributes MUST be setup after program is
     * created but before linking.
     */
    bindAttributeLocations();
    
    FunctionResult linkResult(linkProgram());
    if (linkResult.isError()) {
        return linkResult;
    }
    
    return FunctionResult::ok();
}

/**
 * Create the program, attach the compiled vertex and fragment
 * shadera,
 *
 * @return
 *     Result of creating program; on error contains the log
 */
FunctionResult
GraphicsShaderBase::createProgram()
{
    if (m_vertexShaderObject == 0) {
        return FunctionResult::error(m_shaderName
                                     + " vertex shader has not been successfully compiled.");
    }
    if (m_fragmentShaderObject == 0) {
        return FunctionResult::error(m_shaderName
                                     + " fragment shader has not been successfully compiled.");
    }
    
    /* Discard any previous program */
    if (m_programObject != 0) {
        CaretLogWarning(m_shaderName
                        + " shader program has already been created.  Should not do this again.");
        glDeleteProgram(m_programObject);
        m_programObject = 0;
    }
    
    const GLuint programObject = glCreateProgram();
    if (programObject == 0) {
        return FunctionResult::error(m_shaderName
                                     + " failed to create OpenGL program object.");
    }
    
    glAttachShader(programObject, m_vertexShaderObject);
    glAttachShader(programObject, m_fragmentShaderObject);
    
    m_programObject = programObject;
    
    return FunctionResult::ok();
}

/**
 * Link the program.  Attribute locations that need to be bound
 * with glBindAttribLocation() must be bound by the caller
 * before calling this function.
 *
 * @return
 *     Result of linking; on error contains the linker log
 */
FunctionResult
GraphicsShaderBase::linkProgram()
{
    GLint linkStatus = GL_FALSE;
    glLinkProgram(m_programObject);
    glGetProgramiv(m_programObject, GL_LINK_STATUS, &linkStatus);
    if (linkStatus != GL_TRUE) {
        const AString log = getProgramObjectInfoLog(m_programObject);
        glDeleteProgram(m_programObject);
        m_programObject = 0;
        return FunctionResult::error(m_shaderName
                                     + " failed to link shader program:\n" + log);
    }
    
    return FunctionResult::ok();
}

/**
 * Make this shader program the active program.
 */
void
GraphicsShaderBase::useProgram()
{
    CaretAssert(m_programObject != 0);
    glUseProgram(m_programObject);
}

/**
 * Stop using this shader program (return to fixed-function pipeline).
 */
void
GraphicsShaderBase::unuseProgram()
{
    /*
     * In compatibility profile, reverts for fixed function pipeline
     */
    glUseProgram(0);
}

/**
 * @return True if the program has been successfully linked
 * and is ready for use.
 */
bool
GraphicsShaderBase::isShaderValid() const
{
    if (m_programObject == 0) {
        return false;
    }
    
    return true;
}

/**
 * @return Combined info logs from the vertex shader, fragment shader,
 * and program.  Empty if there is nothing to report.
 */
AString
GraphicsShaderBase::getShaderInfoLog() const
{
    AString text;
    
    const AString vertexLog = getShaderObjectInfoLog(m_vertexShaderObject);
    if ( ! vertexLog.isEmpty()) {
        text.append(m_shaderName
                    + " vertex Shader Log:\n" + vertexLog + "\n");
    }
    
    const AString fragmentLog = getShaderObjectInfoLog(m_fragmentShaderObject);
    if ( ! fragmentLog.isEmpty()) {
        text.append(m_shaderName
                    + " fragment Shader Log:\n" + fragmentLog + "\n");
    }
    
    const AString programLog = getProgramObjectInfoLog(m_programObject);
    if ( ! programLog.isEmpty()) {
        text.append(m_shaderName
                    + " program Log:\n" + programLog + "\n");
    }
    
    return text;
}

void
GraphicsShaderBase::logOpenGLError(const GraphicsShaderBase* shader,
                                   const AString& infoText)
{
    FunctionResult result(getOpenGLError());
    if (result.isError()) {
        AString text;
        if (shader != NULL) {
            text.appendWithNewLine(shader->m_shaderName + " ");
        }
        text.appendWithNewLine("OpenGL Error: "
                               + infoText
                               + result.getErrorMessage());
        CaretLogSevere(text);
    }
}


/**
 * Check for OpenGL errors.  All pending errors are consumed.
 *
 * @return Result that is an error if any OpenGL error was pending,
 * otherwise a successful result.
 */
FunctionResult
GraphicsShaderBase::getOpenGLError()
{
    AString errorText;
    
    /* Limit iterations in case a context is invalid and always reports an error */
    for (int32_t i = 0; i < 100; i++) {
        const GLenum errorCode = glGetError();
        if (errorCode == GL_NO_ERROR) {
            break;
        }
        
        AString name;
        switch (errorCode) {
            case GL_INVALID_ENUM:
                name = "GL_INVALID_ENUM";
                break;
            case GL_INVALID_VALUE:
                name = "GL_INVALID_VALUE";
                break;
            case GL_INVALID_OPERATION:
                name = "GL_INVALID_OPERATION";
                break;
            case GL_INVALID_FRAMEBUFFER_OPERATION:
                name = "GL_INVALID_FRAMEBUFFER_OPERATION";
                break;
            case GL_OUT_OF_MEMORY:
                name = "GL_OUT_OF_MEMORY";
                break;
            default:
                name = "Unknown OpenGL error " + AString::number(static_cast<int>(errorCode));
                break;
        }
        
        if ( ! errorText.isEmpty()) {
            errorText.append(", ");
        }
        errorText.append(name);
    }
    
    if (errorText.isEmpty()) {
        return FunctionResult::ok();
    }
    
    return FunctionResult::error("OpenGL error(s): " + errorText);
}

/**
 * @return The info log for the given shader object
 * @param shaderObject
 *    The shader object
 */
AString
GraphicsShaderBase::getShaderObjectInfoLog(const GLuint shaderObject) const
{
    if (shaderObject == 0) {
        return AString();
    }
    
    GLint logLength = 0;
    glGetShaderiv(shaderObject, GL_INFO_LOG_LENGTH, &logLength);
    if (logLength <= 1) {
        return AString();
    }
    
    std::vector<GLchar> buffer(static_cast<size_t>(logLength) + 1, 0);
    GLsizei actualLength = 0;
    glGetShaderInfoLog(shaderObject, logLength, &actualLength, buffer.data());
    return AString::fromUtf8(buffer.data(), actualLength);
}

/**
 * @return The info log for the given program object
 * @param programObject
 *    The program object.
 */
AString
GraphicsShaderBase::getProgramObjectInfoLog(const GLuint programObject) const
{
    if (programObject == 0) {
        return AString();
    }
    
    GLint logLength = 0;
    glGetProgramiv(programObject, GL_INFO_LOG_LENGTH, &logLength);
    if (logLength <= 1) {
        return AString();
    }
    
    std::vector<GLchar> buffer(static_cast<size_t>(logLength) + 1, 0);
    GLsizei actualLength = 0;
    glGetProgramInfoLog(programObject, logLength, &actualLength, buffer.data());
    return AString::fromUtf8(buffer.data(), actualLength);
}

/**
 * Create and compile a shader of the given type.
 *
 * @param shaderType
 *     GL_VERTEX_SHADER or GL_FRAGMENT_SHADER
 * @param shaderTypeName
 *     Name of the shader type for error messages
 * @param shaderSource
 *     Source code for the shader
 * @param shaderObjectOut
 *     On success, contains the new shader object.  Any previous
 *     shader object is deleted.  On failure, it is unchanged.
 * @return
 *     Result of the operation
 */
FunctionResult
GraphicsShaderBase::createAndCompileShader(const GLenum shaderType,
                                           const AString& shaderTypeName,
                                           const AString& shaderSource,
                                           GLuint& shaderObjectOut) const
{
    if (shaderSource.trimmed().isEmpty()) {
        return FunctionResult::error(m_shaderName
                                     + " "
                                     + shaderTypeName
                                     + " shader source is empty.");
    }
    
    const GLuint shaderObject = glCreateShader(shaderType);
    if (shaderObject == 0) {
        return FunctionResult::error(m_shaderName
                                     + " failed to create "
                                     + shaderTypeName
                                     + " shader object.");
    }
    
    const QByteArray sourceBytes = shaderSource.toUtf8();
    const GLchar* sourcePointers[1] = { sourceBytes.constData() };
    const GLint   sourceLengths[1]  = { static_cast<GLint>(sourceBytes.length()) };
    glShaderSource(shaderObject, 1, sourcePointers, sourceLengths);
    glCompileShader(shaderObject);
    
    GLint compileStatus = GL_FALSE;
    glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &compileStatus);
    if (compileStatus != GL_TRUE) {
        const AString log = getShaderObjectInfoLog(shaderObject);
        glDeleteShader(shaderObject);
        return FunctionResult::error(m_shaderName
                                     + " failed to compile "
                                     + shaderTypeName
                                     + " shader:\n"
                                     + log);
    }
    
    /* Replace any previously compiled shader */
    if (shaderObjectOut != 0) {
        glDeleteShader(shaderObjectOut);
    }
    shaderObjectOut = shaderObject;
    
    return FunctionResult::ok();
}

/**
 * @return String describing this object's content.
 */
AString
GraphicsShaderBase::toString() const
{
    AString text("GraphicsShaderBase: " + m_shaderName + " ");
    text.append("vertexShader=" + AString::number(static_cast<qulonglong>(m_vertexShaderObject)));
    text.append(", fragmentShader=" + AString::number(static_cast<qulonglong>(m_fragmentShaderObject)));
    text.append(", program=" + AString::number(static_cast<qulonglong>(m_programObject)));
    text.append(", valid=" + AString::fromBool(isShaderValid()));
    return text;
}
