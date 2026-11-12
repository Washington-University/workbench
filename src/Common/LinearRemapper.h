#ifndef __LINEAR_REMAPPER_H__
#define __LINEAR_REMAPPER_H__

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



namespace caret {

    class LinearRemapper : public CaretObject {
        
    public:
        LinearRemapper(const float fromMinimum,
                       const float fromMaximum,
                       const float toMinimum,
                       const float toMaximum);
        
        virtual ~LinearRemapper();
        
        LinearRemapper(const LinearRemapper& obj);

        LinearRemapper& operator=(const LinearRemapper& obj);
        
        float remapValue(const float value) const;

        // ADD_NEW_METHODS_HERE

        virtual AString toString() const;
        
    private:
        void copyHelperLinearRemapper(const LinearRemapper& obj);

        float m_fromMinimum;
        
        float m_fromMaximum;
        
        float m_toMinimum;
        
        float m_toMaximum;
        
        float m_fromRange = 0.0;
        
        bool m_validInputFlag = false;
        
        // ADD_NEW_MEMBERS_HERE

    };
    
#ifdef __LINEAR_REMAPPER_DECLARE__
    // <PLACE DECLARATIONS OF STATIC MEMBERS HERE>
#endif // __LINEAR_REMAPPER_DECLARE__

} // namespace
#endif  //__LINEAR_REMAPPER_H__
