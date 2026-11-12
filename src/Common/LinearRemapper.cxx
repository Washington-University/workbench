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

#define __LINEAR_REMAPPER_DECLARE__
#include "LinearRemapper.h"
#undef __LINEAR_REMAPPER_DECLARE__

#include <cmath>

#include "AString.h"
#include "CaretAssert.h"

using namespace caret;

/**
 * \class caret::LinearRemapper
 * \brief Linearly remaps a value from one range to another
 *
 * Maps a value in [fromMinimum, fromMaximum] to [toMinimum, toMaximum]:
 *
 *    result = toMinimum + (value - fromMinimum) * (toMaximum - toMinimum)
 *                                              / (fromMaximum - fromMinimum)
 *
 * Values outside the "to" range are clamped to the "to" range.
 * The "to" range may be reversed (toMinimum > toMaximum).
 */

/**
 * Constructor.
 *
 * @param fromMinimum
 *    Minimum of the input range.
 * @param fromMaximum
 *    Maximum of the input range.
 * @param toMinimum
 *    Minimum of the output range (value produced for fromMinimum).
 * @param toMaximum
 *    Maximum of the output range (value produced for fromMaximum).
 */
LinearRemapper::LinearRemapper(const float fromMinimum,
                               const float fromMaximum,
                               const float toMinimum,
                               const float toMaximum)
: CaretObject(),
m_fromMinimum(fromMinimum),
m_fromMaximum(fromMaximum),
m_toMinimum(toMinimum),
m_toMaximum(toMaximum)
{
    m_validInputFlag = (std::isfinite(m_fromMinimum)
                        && std::isfinite(m_fromMaximum)
                        && std::isfinite(m_toMinimum)
                        && std::isfinite(m_toMaximum)
                        && (m_fromMaximum != m_fromMinimum));
    if (m_validInputFlag) {
        m_fromRange = m_fromMaximum - m_fromMinimum;
    }
    else {
        m_fromRange = 1.0;
    }
}

/**
 * Destructor.
 */
LinearRemapper::~LinearRemapper()
{
}

/**
 * Copy constructor.
 *
 * @param obj
 *    Object that is copied.
 */
LinearRemapper::LinearRemapper(const LinearRemapper& obj)
: CaretObject(obj)
{
    this->copyHelperLinearRemapper(obj);
}

/**
 * Assignment operator.
 *
 * @param obj
 *    Data copied from obj to this.
 * @return
 *    Reference to this object.
 */
LinearRemapper&
LinearRemapper::operator=(const LinearRemapper& obj)
{
    if (this != &obj) {
        CaretObject::operator=(obj);
        this->copyHelperLinearRemapper(obj);
    }
    return *this;
}

/**
 * Helper for copy constructor and assignment operator.
 *
 * @param obj
 *    Object that is copied.
 */
void
LinearRemapper::copyHelperLinearRemapper(const LinearRemapper& obj)
{
    m_fromMinimum    = obj.m_fromMinimum;
    m_fromMaximum    = obj.m_fromMaximum;
    m_toMinimum      = obj.m_toMinimum;
    m_toMaximum      = obj.m_toMaximum;
    m_validInputFlag = obj.m_validInputFlag;
}

/**
 * Remap a value from the "from" range to the "to" range.
 *
 * @param value
 *    Value to remap.  Values outside the "from" range are extrapolated.
 * @return
 *    The remapped value.  If the ranges are invalid (the "from" range has zero
 *    width or any limit is not finite), the "to" minimum is returned.
 */
float
LinearRemapper::remapValue(const float value) const
{
    if ( ! m_validInputFlag) {
        return m_toMinimum;
    }
    
    /*
     * Fraction of the way through the input range.  Written as
     * min*(1-t) + max*t so that value == fromMaximum yields exactly toMaximum.
     */
    const float t = (value - m_fromMinimum) / m_fromRange;;
    float valueOut = (m_toMinimum * (1.0f - t)) + (m_toMaximum * t);
    if (valueOut < m_toMinimum) {
        valueOut = m_toMinimum;
    }
    else if (valueOut > m_toMaximum) {
        valueOut = m_toMaximum;
    }
    
    return valueOut;
}

/**
 * @return String describing this object's content.
 */
AString
LinearRemapper::toString() const
{
    return ("LinearRemapper: from ["
            + AString::number(m_fromMinimum)
            + ", "
            + AString::number(m_fromMaximum)
            + "] to ["
            + AString::number(m_toMinimum)
            + ", "
            + AString::number(m_toMaximum)
            + "], valid="
            + AString::fromBool(m_validInputFlag));
}
