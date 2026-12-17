#ifndef __FLOAT_OUTPUT_FORMAT_H__
#define __FLOAT_OUTPUT_FORMAT_H__

/*LICENSE_START*/
/*
 *  Copyright (C) 2026  Washington University School of Medicine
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

#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

namespace caret {

    /**
     * Text for a float value that is used as command line output (e.g. -metric-stats).
     *
     * Seven significant digits (the previous output) do not identify a float32
     * value exactly (e.g. 1234567.25 printed as 1234567), while always using
     * nine digits (enough for any float32) shows representation noise for
     * values such as 0.1 (0.100000001).  So use the fewest significant digits
     * (7, 8, or 9) that read back as exactly the same float.
     *
     * Formatting and reading both use C++ streams so that the same locale is
     * used for both (the C library's strtof() uses the C locale, which Qt sets
     * from the system and may use a comma as the decimal separator).
     *
     * @param value
     *    The value.
     * @return
     *    Text representing the value.
     */
    inline std::string floatToShortestText(const float value)
    {
        std::string text;
        for (int precision = 7; precision <= 9; ++precision) {
            std::ostringstream outStream;
            outStream << std::setprecision(precision) << value;
            text = outStream.str();
            if ( ! std::isfinite(value)) {
                break; /* inf/nan: precision does not matter */
            }
            std::istringstream inStream(text);
            float readBack(0.0f);
            if ((inStream >> readBack)
                && (readBack == value)) {
                break;
            }
        }
        return text;
    }

} // namespace

#endif  //__FLOAT_OUTPUT_FORMAT_H__
