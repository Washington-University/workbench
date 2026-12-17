
/*LICENSE_START*/
/*
 *  Copyright (C) 2014  Washington University School of Medicine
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

#define __STRUCTURE_ENUM_DECLARE__
#include "StructureEnum.h"

#include <algorithm>
#undef __STRUCTURE_ENUM_DECLARE__

#include "CaretAssert.h"

using namespace caret;

/**
 * Constructor.
 *
 * @param enumValue
 *    An enumerated value.
 * @param integerCode
 *    Integer code for this enumerated value.
 *
 * @param name
 *    Name of enumerated value.
 *
 * @param guiName
 *    User-friendly name for use in user-interface.
 */
StructureEnum::StructureEnum(const Enum enumValue,
                           const AString& name,
                           const AString& guiName)
{
    this->enumValue = enumValue;
    this->integerCode = StructureEnum::integerCodeGenerator++;
    this->name = name;
    this->guiName = guiName;
}

/**
 * Destructor.
 */
StructureEnum::~StructureEnum()
{
}

/**
 * Initialize the enumerated metadata.
 */
void
StructureEnum::initialize()
{
    if (initializedFlag) {
        return;
    }
    initializedFlag = true;
    
    //TSC: WARNING: the order of these determines the standard order of the structures in some -cifti-create-* commands, DO NOT reorder any *existing* entries

    enumData.push_back(StructureEnum(CORTEX_LEFT,
                                     "CORTEX_LEFT",
                                     "CortexLeft"));
    
    enumData.push_back(StructureEnum(CORTEX_RIGHT,
                                     "CORTEX_RIGHT",
                                     "CortexRight"));
    
    enumData.push_back(StructureEnum(CEREBELLUM,
                                     "CEREBELLUM",
                                     "Cerebellum"));
    
    enumData.push_back(StructureEnum(ACCUMBENS_LEFT,
                                     "ACCUMBENS_LEFT",
                                     "AccumbensLeft"));
    
    enumData.push_back(StructureEnum(ACCUMBENS_RIGHT,
                                     "ACCUMBENS_RIGHT",
                                     "AccumbensRight"));
    
    enumData.push_back(StructureEnum(ALL,
                                     "ALL",
                                     "All"));
    
    enumData.push_back(StructureEnum(ALL_GREY_MATTER,
                                     "ALL_GREY_MATTER",
                                     "AllGreyMatter"));
    
    enumData.push_back(StructureEnum(ALL_WHITE_MATTER,
                                     "ALL_WHITE_MATTER",
                                     "AllWhiteMatter"));
    
    enumData.push_back(StructureEnum(AMYGDALA_LEFT,
                                     "AMYGDALA_LEFT",
                                     "AmygdalaLeft"));
    
    enumData.push_back(StructureEnum(AMYGDALA_RIGHT,
                                     "AMYGDALA_RIGHT",
                                     "AmygdalaRight"));
    
    enumData.push_back(StructureEnum(BRAIN_STEM,
                                     "BRAIN_STEM",
                                     "BrainStem"));
    
    enumData.push_back(StructureEnum(CAUDATE_LEFT,
                                     "CAUDATE_LEFT",
                                     "CaudateLeft"));
    
    enumData.push_back(StructureEnum(CAUDATE_RIGHT,
                                     "CAUDATE_RIGHT",
                                     "CaudateRight"));
    
    enumData.push_back(StructureEnum(CEREBELLAR_WHITE_MATTER_LEFT,
                                     "CEREBELLAR_WHITE_MATTER_LEFT",
                                     "CerebellarWhiteMatterLeft"));
    
    enumData.push_back(StructureEnum(CEREBELLAR_WHITE_MATTER_RIGHT,
                                     "CEREBELLAR_WHITE_MATTER_RIGHT",
                                     "CerebellarWhiteMatterRight"));
    
    enumData.push_back(StructureEnum(CEREBELLUM_LEFT,
                                     "CEREBELLUM_LEFT", 
                                     "CerebellumLeft"));
    
    enumData.push_back(StructureEnum(CEREBELLUM_RIGHT, 
                                     "CEREBELLUM_RIGHT", 
                                     "CerebellumRight"));
    
    enumData.push_back(StructureEnum(CEREBRAL_WHITE_MATTER_LEFT,
                                     "CEREBRAL_WHITE_MATTER_LEFT",
                                     "CerebralWhiteMatterLeft"));
    
    enumData.push_back(StructureEnum(CEREBRAL_WHITE_MATTER_RIGHT,
                                     "CEREBRAL_WHITE_MATTER_RIGHT",
                                     "CerebralWhiteMatterRight"));
    
    enumData.push_back(StructureEnum(CORTEX,
                                     "CORTEX",
                                     "Cortex"));
    
    enumData.push_back(StructureEnum(DIENCEPHALON_VENTRAL_LEFT, 
                                     "DIENCEPHALON_VENTRAL_LEFT", 
                                     "DiencephalonVentralLeft"));
    
    enumData.push_back(StructureEnum(DIENCEPHALON_VENTRAL_RIGHT, 
                                     "DIENCEPHALON_VENTRAL_RIGHT", 
                                     "DiencephalonVentralRight"));
    
    enumData.push_back(StructureEnum(HIPPOCAMPUS_LEFT,
                                     "HIPPOCAMPUS_LEFT", 
                                     "HippocampusLeft"));
    
    enumData.push_back(StructureEnum(HIPPOCAMPUS_RIGHT, 
                                     "HIPPOCAMPUS_RIGHT", 
                                     "HippocampusRight"));
    
    enumData.push_back(StructureEnum(HIPPOCAMPUS_DENTATE_LEFT,
                                     "HIPPOCAMPUS_DENTATE_LEFT",
                                     "HippocampusDentateLeft"));
    
    enumData.push_back(StructureEnum(HIPPOCAMPUS_DENTATE_RIGHT,
                                     "HIPPOCAMPUS_DENTATE_RIGHT",
                                     "HippocampusDentateRight"));
    
    enumData.push_back(StructureEnum(INVALID,
                                     "INVALID",
                                     "Invalid"));
    
    enumData.push_back(StructureEnum(OTHER,
                                     "OTHER",
                                     "Other"));
    
    enumData.push_back(StructureEnum(OTHER_GREY_MATTER,
                                     "OTHER_GREY_MATTER",
                                     "OtherGreyMatter"));
    
    enumData.push_back(StructureEnum(OTHER_WHITE_MATTER,
                                     "OTHER_WHITE_MATTER",
                                     "OtherWhiteMatter"));
    
    enumData.push_back(StructureEnum(PALLIDUM_LEFT,
                                     "PALLIDUM_LEFT", 
                                     "PallidumLeft"));
    
    enumData.push_back(StructureEnum(PALLIDUM_RIGHT, 
                                     "PALLIDUM_RIGHT", 
                                     "PallidumRight"));
    
    enumData.push_back(StructureEnum(PUTAMEN_LEFT, 
                                     "PUTAMEN_LEFT", 
                                     "PutamenLeft"));
    
    enumData.push_back(StructureEnum(PUTAMEN_RIGHT, 
                                     "PUTAMEN_RIGHT", 
                                     "PutamenRight"));
    
    enumData.push_back(StructureEnum(THALAMUS_LEFT, 
                                     "THALAMUS_LEFT", 
                                     "ThalamusLeft"));
    
    enumData.push_back(StructureEnum(THALAMUS_RIGHT, 
                                     "THALAMUS_RIGHT", 
                                     "ThalamusRight"));
    
    enumData.push_back(StructureEnum(GENERIC_1,
                                     "GENERIC_1",
                                     "Generic 1"));
    
    enumData.push_back(StructureEnum(GENERIC_2,
                                     "GENERIC_2",
                                     "Generic 2"));
    
    enumData.push_back(StructureEnum(GENERIC_3,
                                     "GENERIC_3",
                                     "Generic 3"));
    
    enumData.push_back(StructureEnum(GENERIC_4,
                                     "GENERIC_4",
                                     "Generic 4"));
    
    enumData.push_back(StructureEnum(GENERIC_5,
                                     "GENERIC_5",
                                     "Generic 5"));
    
    enumData.push_back(StructureEnum(GENERIC_6,
                                     "GENERIC_6",
                                     "Generic 6"));
    
    enumData.push_back(StructureEnum(GENERIC_7,
                                     "GENERIC_7",
                                     "Generic 7"));
    
    enumData.push_back(StructureEnum(GENERIC_8,
                                     "GENERIC_8",
                                     "Generic 8"));
    
    enumData.push_back(StructureEnum(GENERIC_9,
                                     "GENERIC_9",
                                     "Generic 9"));
    
    enumData.push_back(StructureEnum(GENERIC_10,
                                     "GENERIC_10",
                                     "Generic 10"));
    
    enumData.push_back(StructureEnum(GENERIC_11,
                                     "GENERIC_11",
                                     "Generic 11"));
    
    enumData.push_back(StructureEnum(GENERIC_12,
                                     "GENERIC_12",
                                     "Generic 12"));
    
    enumData.push_back(StructureEnum(GENERIC_13,
                                     "GENERIC_13",
                                     "Generic 13"));
    
    enumData.push_back(StructureEnum(GENERIC_14,
                                     "GENERIC_14",
                                     "Generic 14"));
    
    enumData.push_back(StructureEnum(GENERIC_15,
                                     "GENERIC_15",
                                     "Generic 15"));
    
    enumData.push_back(StructureEnum(GENERIC_16,
                                     "GENERIC_16",
                                     "Generic 16"));
    
    enumData.push_back(StructureEnum(GENERIC_17,
                                     "GENERIC_17",
                                     "Generic 17"));
    
    enumData.push_back(StructureEnum(GENERIC_18,
                                     "GENERIC_18",
                                     "Generic 18"));
    
    enumData.push_back(StructureEnum(GENERIC_19,
                                     "GENERIC_19",
                                     "Generic 19"));
    
    enumData.push_back(StructureEnum(GENERIC_20,
                                     "GENERIC_20",
                                     "Generic 20"));
    
    enumData.push_back(StructureEnum(GENERIC_21,
                                     "GENERIC_21",
                                     "Generic 21"));
    
    enumData.push_back(StructureEnum(GENERIC_22,
                                     "GENERIC_22",
                                     "Generic 22"));
    
    enumData.push_back(StructureEnum(GENERIC_23,
                                     "GENERIC_23",
                                     "Generic 23"));
    
    enumData.push_back(StructureEnum(GENERIC_24,
                                     "GENERIC_24",
                                     "Generic 24"));
    
    enumData.push_back(StructureEnum(GENERIC_25,
                                     "GENERIC_25",
                                     "Generic 25"));
    
    enumData.push_back(StructureEnum(GENERIC_26,
                                     "GENERIC_26",
                                     "Generic 26"));
    
    enumData.push_back(StructureEnum(GENERIC_27,
                                     "GENERIC_27",
                                     "Generic 27"));
    
    enumData.push_back(StructureEnum(GENERIC_28,
                                     "GENERIC_28",
                                     "Generic 28"));
    
    enumData.push_back(StructureEnum(GENERIC_29,
                                     "GENERIC_29",
                                     "Generic 29"));
    
    enumData.push_back(StructureEnum(GENERIC_30,
                                     "GENERIC_30",
                                     "Generic 30"));
    
    enumData.push_back(StructureEnum(GENERIC_31,
                                     "GENERIC_31",
                                     "Generic 31"));
    
    enumData.push_back(StructureEnum(GENERIC_32,
                                     "GENERIC_32",
                                     "Generic 32"));
    
    enumData.push_back(StructureEnum(GENERIC_33,
                                     "GENERIC_33",
                                     "Generic 33"));
    
    enumData.push_back(StructureEnum(GENERIC_34,
                                     "GENERIC_34",
                                     "Generic 34"));
    
    enumData.push_back(StructureEnum(GENERIC_35,
                                     "GENERIC_35",
                                     "Generic 35"));
    
    enumData.push_back(StructureEnum(GENERIC_36,
                                     "GENERIC_36",
                                     "Generic 36"));
    
    enumData.push_back(StructureEnum(GENERIC_37,
                                     "GENERIC_37",
                                     "Generic 37"));
    
    enumData.push_back(StructureEnum(GENERIC_38,
                                     "GENERIC_38",
                                     "Generic 38"));
    
    enumData.push_back(StructureEnum(GENERIC_39,
                                     "GENERIC_39",
                                     "Generic 39"));
    
    enumData.push_back(StructureEnum(GENERIC_40,
                                     "GENERIC_40",
                                     "Generic 40"));
    
    enumData.push_back(StructureEnum(GENERIC_41,
                                     "GENERIC_41",
                                     "Generic 41"));
    
    enumData.push_back(StructureEnum(GENERIC_42,
                                     "GENERIC_42",
                                     "Generic 42"));
    
    enumData.push_back(StructureEnum(GENERIC_43,
                                     "GENERIC_43",
                                     "Generic 43"));
    
    enumData.push_back(StructureEnum(GENERIC_44,
                                     "GENERIC_44",
                                     "Generic 44"));
    
    enumData.push_back(StructureEnum(GENERIC_45,
                                     "GENERIC_45",
                                     "Generic 45"));
    
    enumData.push_back(StructureEnum(GENERIC_46,
                                     "GENERIC_46",
                                     "Generic 46"));
    
    enumData.push_back(StructureEnum(GENERIC_47,
                                     "GENERIC_47",
                                     "Generic 47"));
    
    enumData.push_back(StructureEnum(GENERIC_48,
                                     "GENERIC_48",
                                     "Generic 48"));
    
    enumData.push_back(StructureEnum(GENERIC_49,
                                     "GENERIC_49",
                                     "Generic 49"));
    
    enumData.push_back(StructureEnum(GENERIC_50,
                                     "GENERIC_50",
                                     "Generic 50"));
    
    enumData.push_back(StructureEnum(GENERIC_51,
                                     "GENERIC_51",
                                     "Generic 51"));
    
    enumData.push_back(StructureEnum(GENERIC_52,
                                     "GENERIC_52",
                                     "Generic 52"));
    
    enumData.push_back(StructureEnum(GENERIC_53,
                                     "GENERIC_53",
                                     "Generic 53"));
    
    enumData.push_back(StructureEnum(GENERIC_54,
                                     "GENERIC_54",
                                     "Generic 54"));
    
    enumData.push_back(StructureEnum(GENERIC_55,
                                     "GENERIC_55",
                                     "Generic 55"));
    
    enumData.push_back(StructureEnum(GENERIC_56,
                                     "GENERIC_56",
                                     "Generic 56"));
    
    enumData.push_back(StructureEnum(GENERIC_57,
                                     "GENERIC_57",
                                     "Generic 57"));
    
    enumData.push_back(StructureEnum(GENERIC_58,
                                     "GENERIC_58",
                                     "Generic 58"));
    
    enumData.push_back(StructureEnum(GENERIC_59,
                                     "GENERIC_59",
                                     "Generic 59"));
    
    enumData.push_back(StructureEnum(GENERIC_60,
                                     "GENERIC_60",
                                     "Generic 60"));
    
    enumData.push_back(StructureEnum(GENERIC_61,
                                     "GENERIC_61",
                                     "Generic 61"));
    
    enumData.push_back(StructureEnum(GENERIC_62,
                                     "GENERIC_62",
                                     "Generic 62"));
    
    enumData.push_back(StructureEnum(GENERIC_63,
                                     "GENERIC_63",
                                     "Generic 63"));
    
    enumData.push_back(StructureEnum(GENERIC_64,
                                     "GENERIC_64",
                                     "Generic 64"));
    
    enumData.push_back(StructureEnum(GENERIC_65,
                                     "GENERIC_65",
                                     "Generic 65"));
    
    enumData.push_back(StructureEnum(GENERIC_66,
                                     "GENERIC_66",
                                     "Generic 66"));
    
    enumData.push_back(StructureEnum(GENERIC_67,
                                     "GENERIC_67",
                                     "Generic 67"));
    
    enumData.push_back(StructureEnum(GENERIC_68,
                                     "GENERIC_68",
                                     "Generic 68"));
    
    enumData.push_back(StructureEnum(GENERIC_69,
                                     "GENERIC_69",
                                     "Generic 69"));
    
    enumData.push_back(StructureEnum(GENERIC_70,
                                     "GENERIC_70",
                                     "Generic 70"));
    
    enumData.push_back(StructureEnum(GENERIC_71,
                                     "GENERIC_71",
                                     "Generic 71"));
    
    enumData.push_back(StructureEnum(GENERIC_72,
                                     "GENERIC_72",
                                     "Generic 72"));
    
    enumData.push_back(StructureEnum(GENERIC_73,
                                     "GENERIC_73",
                                     "Generic 73"));
    
    enumData.push_back(StructureEnum(GENERIC_74,
                                     "GENERIC_74",
                                     "Generic 74"));
    
    enumData.push_back(StructureEnum(GENERIC_75,
                                     "GENERIC_75",
                                     "Generic 75"));
    
    enumData.push_back(StructureEnum(GENERIC_76,
                                     "GENERIC_76",
                                     "Generic 76"));
    
    enumData.push_back(StructureEnum(GENERIC_77,
                                     "GENERIC_77",
                                     "Generic 77"));
    
    enumData.push_back(StructureEnum(GENERIC_78,
                                     "GENERIC_78",
                                     "Generic 78"));
    
    enumData.push_back(StructureEnum(GENERIC_79,
                                     "GENERIC_79",
                                     "Generic 79"));
    
    enumData.push_back(StructureEnum(GENERIC_80,
                                     "GENERIC_80",
                                     "Generic 80"));
    
    enumData.push_back(StructureEnum(GENERIC_81,
                                     "GENERIC_81",
                                     "Generic 81"));
    
    enumData.push_back(StructureEnum(GENERIC_82,
                                     "GENERIC_82",
                                     "Generic 82"));
    
    enumData.push_back(StructureEnum(GENERIC_83,
                                     "GENERIC_83",
                                     "Generic 83"));
    
    enumData.push_back(StructureEnum(GENERIC_84,
                                     "GENERIC_84",
                                     "Generic 84"));
    
    enumData.push_back(StructureEnum(GENERIC_85,
                                     "GENERIC_85",
                                     "Generic 85"));
    
    enumData.push_back(StructureEnum(GENERIC_86,
                                     "GENERIC_86",
                                     "Generic 86"));
    
    enumData.push_back(StructureEnum(GENERIC_87,
                                     "GENERIC_87",
                                     "Generic 87"));
    
    enumData.push_back(StructureEnum(GENERIC_88,
                                     "GENERIC_88",
                                     "Generic 88"));
    
    enumData.push_back(StructureEnum(GENERIC_89,
                                     "GENERIC_89",
                                     "Generic 89"));
    
    enumData.push_back(StructureEnum(GENERIC_90,
                                     "GENERIC_90",
                                     "Generic 90"));
    
    enumData.push_back(StructureEnum(GENERIC_91,
                                     "GENERIC_91",
                                     "Generic 91"));
    
    enumData.push_back(StructureEnum(GENERIC_92,
                                     "GENERIC_92",
                                     "Generic 92"));
    
    enumData.push_back(StructureEnum(GENERIC_93,
                                     "GENERIC_93",
                                     "Generic 93"));
    
    enumData.push_back(StructureEnum(GENERIC_94,
                                     "GENERIC_94",
                                     "Generic 94"));
    
    enumData.push_back(StructureEnum(GENERIC_95,
                                     "GENERIC_95",
                                     "Generic 95"));
    
    enumData.push_back(StructureEnum(GENERIC_96,
                                     "GENERIC_96",
                                     "Generic 96"));
    
    enumData.push_back(StructureEnum(GENERIC_97,
                                     "GENERIC_97",
                                     "Generic 97"));
    
    enumData.push_back(StructureEnum(GENERIC_98,
                                     "GENERIC_98",
                                     "Generic 98"));
    
    enumData.push_back(StructureEnum(GENERIC_99,
                                     "GENERIC_99",
                                     "Generic 99"));
    
    enumData.push_back(StructureEnum(GENERIC_100,
                                     "GENERIC_100",
                                     "Generic 100"));
    
    enumData.push_back(StructureEnum(GENERIC_101,
                                     "GENERIC_101",
                                     "Generic 101"));
    
    enumData.push_back(StructureEnum(GENERIC_102,
                                     "GENERIC_102",
                                     "Generic 102"));
    
    enumData.push_back(StructureEnum(GENERIC_103,
                                     "GENERIC_103",
                                     "Generic 103"));
    
    enumData.push_back(StructureEnum(GENERIC_104,
                                     "GENERIC_104",
                                     "Generic 104"));
    
    enumData.push_back(StructureEnum(GENERIC_105,
                                     "GENERIC_105",
                                     "Generic 105"));
    
    enumData.push_back(StructureEnum(GENERIC_106,
                                     "GENERIC_106",
                                     "Generic 106"));
    
    enumData.push_back(StructureEnum(GENERIC_107,
                                     "GENERIC_107",
                                     "Generic 107"));
    
    enumData.push_back(StructureEnum(GENERIC_108,
                                     "GENERIC_108",
                                     "Generic 108"));
    
    enumData.push_back(StructureEnum(GENERIC_109,
                                     "GENERIC_109",
                                     "Generic 109"));
    
    enumData.push_back(StructureEnum(GENERIC_110,
                                     "GENERIC_110",
                                     "Generic 110"));
    
    enumData.push_back(StructureEnum(GENERIC_111,
                                     "GENERIC_111",
                                     "Generic 111"));
    
    enumData.push_back(StructureEnum(GENERIC_112,
                                     "GENERIC_112",
                                     "Generic 112"));
    
    enumData.push_back(StructureEnum(GENERIC_113,
                                     "GENERIC_113",
                                     "Generic 113"));
    
    enumData.push_back(StructureEnum(GENERIC_114,
                                     "GENERIC_114",
                                     "Generic 114"));
    
    enumData.push_back(StructureEnum(GENERIC_115,
                                     "GENERIC_115",
                                     "Generic 115"));
    
    enumData.push_back(StructureEnum(GENERIC_116,
                                     "GENERIC_116",
                                     "Generic 116"));
    
    enumData.push_back(StructureEnum(GENERIC_117,
                                     "GENERIC_117",
                                     "Generic 117"));
    
    enumData.push_back(StructureEnum(GENERIC_118,
                                     "GENERIC_118",
                                     "Generic 118"));
    
    enumData.push_back(StructureEnum(GENERIC_119,
                                     "GENERIC_119",
                                     "Generic 119"));
    
    enumData.push_back(StructureEnum(GENERIC_120,
                                     "GENERIC_120",
                                     "Generic 120"));
    
    enumData.push_back(StructureEnum(GENERIC_121,
                                     "GENERIC_121",
                                     "Generic 121"));
    
    enumData.push_back(StructureEnum(GENERIC_122,
                                     "GENERIC_122",
                                     "Generic 122"));
    
    enumData.push_back(StructureEnum(GENERIC_123,
                                     "GENERIC_123",
                                     "Generic 123"));
    
    enumData.push_back(StructureEnum(GENERIC_124,
                                     "GENERIC_124",
                                     "Generic 124"));
    
    enumData.push_back(StructureEnum(GENERIC_125,
                                     "GENERIC_125",
                                     "Generic 125"));
    
    enumData.push_back(StructureEnum(GENERIC_126,
                                     "GENERIC_126",
                                     "Generic 126"));
    
    enumData.push_back(StructureEnum(GENERIC_127,
                                     "GENERIC_127",
                                     "Generic 127"));
    
    enumData.push_back(StructureEnum(GENERIC_128,
                                     "GENERIC_128",
                                     "Generic 128"));
    
    enumData.push_back(StructureEnum(GENERIC_129,
                                     "GENERIC_129",
                                     "Generic 129"));
    
    enumData.push_back(StructureEnum(GENERIC_130,
                                     "GENERIC_130",
                                     "Generic 130"));
    
    enumData.push_back(StructureEnum(GENERIC_131,
                                     "GENERIC_131",
                                     "Generic 131"));
    
    enumData.push_back(StructureEnum(GENERIC_132,
                                     "GENERIC_132",
                                     "Generic 132"));
    
    enumData.push_back(StructureEnum(GENERIC_133,
                                     "GENERIC_133",
                                     "Generic 133"));
    
    enumData.push_back(StructureEnum(GENERIC_134,
                                     "GENERIC_134",
                                     "Generic 134"));
    
    enumData.push_back(StructureEnum(GENERIC_135,
                                     "GENERIC_135",
                                     "Generic 135"));
    
    enumData.push_back(StructureEnum(GENERIC_136,
                                     "GENERIC_136",
                                     "Generic 136"));
    
    enumData.push_back(StructureEnum(GENERIC_137,
                                     "GENERIC_137",
                                     "Generic 137"));
    
    enumData.push_back(StructureEnum(GENERIC_138,
                                     "GENERIC_138",
                                     "Generic 138"));
    
    enumData.push_back(StructureEnum(GENERIC_139,
                                     "GENERIC_139",
                                     "Generic 139"));
    
    enumData.push_back(StructureEnum(GENERIC_140,
                                     "GENERIC_140",
                                     "Generic 140"));
    
    enumData.push_back(StructureEnum(GENERIC_141,
                                     "GENERIC_141",
                                     "Generic 141"));
    
    enumData.push_back(StructureEnum(GENERIC_142,
                                     "GENERIC_142",
                                     "Generic 142"));
    
    enumData.push_back(StructureEnum(GENERIC_143,
                                     "GENERIC_143",
                                     "Generic 143"));
    
    enumData.push_back(StructureEnum(GENERIC_144,
                                     "GENERIC_144",
                                     "Generic 144"));
    
    enumData.push_back(StructureEnum(GENERIC_145,
                                     "GENERIC_145",
                                     "Generic 145"));
    
    enumData.push_back(StructureEnum(GENERIC_146,
                                     "GENERIC_146",
                                     "Generic 146"));
    
    enumData.push_back(StructureEnum(GENERIC_147,
                                     "GENERIC_147",
                                     "Generic 147"));
    
    enumData.push_back(StructureEnum(GENERIC_148,
                                     "GENERIC_148",
                                     "Generic 148"));
    
    enumData.push_back(StructureEnum(GENERIC_149,
                                     "GENERIC_149",
                                     "Generic 149"));
    
    enumData.push_back(StructureEnum(GENERIC_150,
                                     "GENERIC_150",
                                     "Generic 150"));
    
    enumData.push_back(StructureEnum(GENERIC_151,
                                     "GENERIC_151",
                                     "Generic 151"));
    
    enumData.push_back(StructureEnum(GENERIC_152,
                                     "GENERIC_152",
                                     "Generic 152"));
    
    enumData.push_back(StructureEnum(GENERIC_153,
                                     "GENERIC_153",
                                     "Generic 153"));
    
    enumData.push_back(StructureEnum(GENERIC_154,
                                     "GENERIC_154",
                                     "Generic 154"));
    
    enumData.push_back(StructureEnum(GENERIC_155,
                                     "GENERIC_155",
                                     "Generic 155"));
    
    enumData.push_back(StructureEnum(GENERIC_156,
                                     "GENERIC_156",
                                     "Generic 156"));
    
    enumData.push_back(StructureEnum(GENERIC_157,
                                     "GENERIC_157",
                                     "Generic 157"));
    
    enumData.push_back(StructureEnum(GENERIC_158,
                                     "GENERIC_158",
                                     "Generic 158"));
    
    enumData.push_back(StructureEnum(GENERIC_159,
                                     "GENERIC_159",
                                     "Generic 159"));
    
    enumData.push_back(StructureEnum(GENERIC_160,
                                     "GENERIC_160",
                                     "Generic 160"));
    
    enumData.push_back(StructureEnum(GENERIC_161,
                                     "GENERIC_161",
                                     "Generic 161"));
    
    enumData.push_back(StructureEnum(GENERIC_162,
                                     "GENERIC_162",
                                     "Generic 162"));
    
    enumData.push_back(StructureEnum(GENERIC_163,
                                     "GENERIC_163",
                                     "Generic 163"));
    
    enumData.push_back(StructureEnum(GENERIC_164,
                                     "GENERIC_164",
                                     "Generic 164"));
    
    enumData.push_back(StructureEnum(GENERIC_165,
                                     "GENERIC_165",
                                     "Generic 165"));
    
    enumData.push_back(StructureEnum(GENERIC_166,
                                     "GENERIC_166",
                                     "Generic 166"));
    
    enumData.push_back(StructureEnum(GENERIC_167,
                                     "GENERIC_167",
                                     "Generic 167"));
    
    enumData.push_back(StructureEnum(GENERIC_168,
                                     "GENERIC_168",
                                     "Generic 168"));
    
    enumData.push_back(StructureEnum(GENERIC_169,
                                     "GENERIC_169",
                                     "Generic 169"));
    
    enumData.push_back(StructureEnum(GENERIC_170,
                                     "GENERIC_170",
                                     "Generic 170"));
    
    enumData.push_back(StructureEnum(GENERIC_171,
                                     "GENERIC_171",
                                     "Generic 171"));
    
    enumData.push_back(StructureEnum(GENERIC_172,
                                     "GENERIC_172",
                                     "Generic 172"));
    
    enumData.push_back(StructureEnum(GENERIC_173,
                                     "GENERIC_173",
                                     "Generic 173"));
    
    enumData.push_back(StructureEnum(GENERIC_174,
                                     "GENERIC_174",
                                     "Generic 174"));
    
    enumData.push_back(StructureEnum(GENERIC_175,
                                     "GENERIC_175",
                                     "Generic 175"));
    
    enumData.push_back(StructureEnum(GENERIC_176,
                                     "GENERIC_176",
                                     "Generic 176"));
    
    enumData.push_back(StructureEnum(GENERIC_177,
                                     "GENERIC_177",
                                     "Generic 177"));
    
    enumData.push_back(StructureEnum(GENERIC_178,
                                     "GENERIC_178",
                                     "Generic 178"));
    
    enumData.push_back(StructureEnum(GENERIC_179,
                                     "GENERIC_179",
                                     "Generic 179"));
    
    enumData.push_back(StructureEnum(GENERIC_180,
                                     "GENERIC_180",
                                     "Generic 180"));
    
    enumData.push_back(StructureEnum(GENERIC_181,
                                     "GENERIC_181",
                                     "Generic 181"));
    
    enumData.push_back(StructureEnum(GENERIC_182,
                                     "GENERIC_182",
                                     "Generic 182"));
    
    enumData.push_back(StructureEnum(GENERIC_183,
                                     "GENERIC_183",
                                     "Generic 183"));
    
    enumData.push_back(StructureEnum(GENERIC_184,
                                     "GENERIC_184",
                                     "Generic 184"));
    
    enumData.push_back(StructureEnum(GENERIC_185,
                                     "GENERIC_185",
                                     "Generic 185"));
    
    enumData.push_back(StructureEnum(GENERIC_186,
                                     "GENERIC_186",
                                     "Generic 186"));
    
    enumData.push_back(StructureEnum(GENERIC_187,
                                     "GENERIC_187",
                                     "Generic 187"));
    
    enumData.push_back(StructureEnum(GENERIC_188,
                                     "GENERIC_188",
                                     "Generic 188"));
    
    enumData.push_back(StructureEnum(GENERIC_189,
                                     "GENERIC_189",
                                     "Generic 189"));
    
    enumData.push_back(StructureEnum(GENERIC_190,
                                     "GENERIC_190",
                                     "Generic 190"));
    
    enumData.push_back(StructureEnum(GENERIC_191,
                                     "GENERIC_191",
                                     "Generic 191"));
    
    enumData.push_back(StructureEnum(GENERIC_192,
                                     "GENERIC_192",
                                     "Generic 192"));
    
    enumData.push_back(StructureEnum(GENERIC_193,
                                     "GENERIC_193",
                                     "Generic 193"));
    
    enumData.push_back(StructureEnum(GENERIC_194,
                                     "GENERIC_194",
                                     "Generic 194"));
    
    enumData.push_back(StructureEnum(GENERIC_195,
                                     "GENERIC_195",
                                     "Generic 195"));
    
    enumData.push_back(StructureEnum(GENERIC_196,
                                     "GENERIC_196",
                                     "Generic 196"));
    
    enumData.push_back(StructureEnum(GENERIC_197,
                                     "GENERIC_197",
                                     "Generic 197"));
    
    enumData.push_back(StructureEnum(GENERIC_198,
                                     "GENERIC_198",
                                     "Generic 198"));
    
    enumData.push_back(StructureEnum(GENERIC_199,
                                     "GENERIC_199",
                                     "Generic 199"));
    
    enumData.push_back(StructureEnum(GENERIC_200,
                                     "GENERIC_200",
                                     "Generic 200"));
    
    enumData.push_back(StructureEnum(GENERIC_201,
                                     "GENERIC_201",
                                     "Generic 201"));
    
    enumData.push_back(StructureEnum(GENERIC_202,
                                     "GENERIC_202",
                                     "Generic 202"));
    
    enumData.push_back(StructureEnum(GENERIC_203,
                                     "GENERIC_203",
                                     "Generic 203"));
    
    enumData.push_back(StructureEnum(GENERIC_204,
                                     "GENERIC_204",
                                     "Generic 204"));
    
    enumData.push_back(StructureEnum(GENERIC_205,
                                     "GENERIC_205",
                                     "Generic 205"));
    
    enumData.push_back(StructureEnum(GENERIC_206,
                                     "GENERIC_206",
                                     "Generic 206"));
    
    enumData.push_back(StructureEnum(GENERIC_207,
                                     "GENERIC_207",
                                     "Generic 207"));
    
    enumData.push_back(StructureEnum(GENERIC_208,
                                     "GENERIC_208",
                                     "Generic 208"));
    
    enumData.push_back(StructureEnum(GENERIC_209,
                                     "GENERIC_209",
                                     "Generic 209"));
    
    enumData.push_back(StructureEnum(GENERIC_210,
                                     "GENERIC_210",
                                     "Generic 210"));
    
    enumData.push_back(StructureEnum(GENERIC_211,
                                     "GENERIC_211",
                                     "Generic 211"));
    
    enumData.push_back(StructureEnum(GENERIC_212,
                                     "GENERIC_212",
                                     "Generic 212"));
    
    enumData.push_back(StructureEnum(GENERIC_213,
                                     "GENERIC_213",
                                     "Generic 213"));
    
    enumData.push_back(StructureEnum(GENERIC_214,
                                     "GENERIC_214",
                                     "Generic 214"));
    
    enumData.push_back(StructureEnum(GENERIC_215,
                                     "GENERIC_215",
                                     "Generic 215"));
    
    enumData.push_back(StructureEnum(GENERIC_216,
                                     "GENERIC_216",
                                     "Generic 216"));
    
    enumData.push_back(StructureEnum(GENERIC_217,
                                     "GENERIC_217",
                                     "Generic 217"));
    
    enumData.push_back(StructureEnum(GENERIC_218,
                                     "GENERIC_218",
                                     "Generic 218"));
    
    enumData.push_back(StructureEnum(GENERIC_219,
                                     "GENERIC_219",
                                     "Generic 219"));
    
    enumData.push_back(StructureEnum(GENERIC_220,
                                     "GENERIC_220",
                                     "Generic 220"));
    
    enumData.push_back(StructureEnum(GENERIC_221,
                                     "GENERIC_221",
                                     "Generic 221"));
    
    enumData.push_back(StructureEnum(GENERIC_222,
                                     "GENERIC_222",
                                     "Generic 222"));
    
    enumData.push_back(StructureEnum(GENERIC_223,
                                     "GENERIC_223",
                                     "Generic 223"));
    
    enumData.push_back(StructureEnum(GENERIC_224,
                                     "GENERIC_224",
                                     "Generic 224"));
    
    enumData.push_back(StructureEnum(GENERIC_225,
                                     "GENERIC_225",
                                     "Generic 225"));
    
    enumData.push_back(StructureEnum(GENERIC_226,
                                     "GENERIC_226",
                                     "Generic 226"));
    
    enumData.push_back(StructureEnum(GENERIC_227,
                                     "GENERIC_227",
                                     "Generic 227"));
    
    enumData.push_back(StructureEnum(GENERIC_228,
                                     "GENERIC_228",
                                     "Generic 228"));
    
    enumData.push_back(StructureEnum(GENERIC_229,
                                     "GENERIC_229",
                                     "Generic 229"));
    
    enumData.push_back(StructureEnum(GENERIC_230,
                                     "GENERIC_230",
                                     "Generic 230"));
    
    enumData.push_back(StructureEnum(GENERIC_231,
                                     "GENERIC_231",
                                     "Generic 231"));
    
    enumData.push_back(StructureEnum(GENERIC_232,
                                     "GENERIC_232",
                                     "Generic 232"));
    
    enumData.push_back(StructureEnum(GENERIC_233,
                                     "GENERIC_233",
                                     "Generic 233"));
    
    enumData.push_back(StructureEnum(GENERIC_234,
                                     "GENERIC_234",
                                     "Generic 234"));
    
    enumData.push_back(StructureEnum(GENERIC_235,
                                     "GENERIC_235",
                                     "Generic 235"));
    
    enumData.push_back(StructureEnum(GENERIC_236,
                                     "GENERIC_236",
                                     "Generic 236"));
    
    enumData.push_back(StructureEnum(GENERIC_237,
                                     "GENERIC_237",
                                     "Generic 237"));
    
    enumData.push_back(StructureEnum(GENERIC_238,
                                     "GENERIC_238",
                                     "Generic 238"));
    
    enumData.push_back(StructureEnum(GENERIC_239,
                                     "GENERIC_239",
                                     "Generic 239"));
    
    enumData.push_back(StructureEnum(GENERIC_240,
                                     "GENERIC_240",
                                     "Generic 240"));
    
    enumData.push_back(StructureEnum(GENERIC_241,
                                     "GENERIC_241",
                                     "Generic 241"));
    
    enumData.push_back(StructureEnum(GENERIC_242,
                                     "GENERIC_242",
                                     "Generic 242"));
    
    enumData.push_back(StructureEnum(GENERIC_243,
                                     "GENERIC_243",
                                     "Generic 243"));
    
    enumData.push_back(StructureEnum(GENERIC_244,
                                     "GENERIC_244",
                                     "Generic 244"));
    
    enumData.push_back(StructureEnum(GENERIC_245,
                                     "GENERIC_245",
                                     "Generic 245"));
    
    enumData.push_back(StructureEnum(GENERIC_246,
                                     "GENERIC_246",
                                     "Generic 246"));
    
    enumData.push_back(StructureEnum(GENERIC_247,
                                     "GENERIC_247",
                                     "Generic 247"));
    
    enumData.push_back(StructureEnum(GENERIC_248,
                                     "GENERIC_248",
                                     "Generic 248"));
    
    enumData.push_back(StructureEnum(GENERIC_249,
                                     "GENERIC_249",
                                     "Generic 249"));
    
    enumData.push_back(StructureEnum(GENERIC_250,
                                     "GENERIC_250",
                                     "Generic 250"));
    
    enumData.push_back(StructureEnum(GENERIC_251,
                                     "GENERIC_251",
                                     "Generic 251"));
    
    enumData.push_back(StructureEnum(GENERIC_252,
                                     "GENERIC_252",
                                     "Generic 252"));
    
    enumData.push_back(StructureEnum(GENERIC_253,
                                     "GENERIC_253",
                                     "Generic 253"));
    
    enumData.push_back(StructureEnum(GENERIC_254,
                                     "GENERIC_254",
                                     "Generic 254"));
    
    enumData.push_back(StructureEnum(GENERIC_255,
                                     "GENERIC_255",
                                     "Generic 255"));
    
    enumData.push_back(StructureEnum(GENERIC_256,
                                     "GENERIC_256",
                                     "Generic 256"));
    
    enumData.push_back(StructureEnum(GENERIC_257,
                                     "GENERIC_257",
                                     "Generic 257"));
    
    enumData.push_back(StructureEnum(GENERIC_258,
                                     "GENERIC_258",
                                     "Generic 258"));
    
    enumData.push_back(StructureEnum(GENERIC_259,
                                     "GENERIC_259",
                                     "Generic 259"));
    
    enumData.push_back(StructureEnum(GENERIC_260,
                                     "GENERIC_260",
                                     "Generic 260"));
    
    enumData.push_back(StructureEnum(GENERIC_261,
                                     "GENERIC_261",
                                     "Generic 261"));
    
    enumData.push_back(StructureEnum(GENERIC_262,
                                     "GENERIC_262",
                                     "Generic 262"));
    
    enumData.push_back(StructureEnum(GENERIC_263,
                                     "GENERIC_263",
                                     "Generic 263"));
    
    enumData.push_back(StructureEnum(GENERIC_264,
                                     "GENERIC_264",
                                     "Generic 264"));
    
    enumData.push_back(StructureEnum(GENERIC_265,
                                     "GENERIC_265",
                                     "Generic 265"));
    
    enumData.push_back(StructureEnum(GENERIC_266,
                                     "GENERIC_266",
                                     "Generic 266"));
    
    enumData.push_back(StructureEnum(GENERIC_267,
                                     "GENERIC_267",
                                     "Generic 267"));
    
    enumData.push_back(StructureEnum(GENERIC_268,
                                     "GENERIC_268",
                                     "Generic 268"));
    
    enumData.push_back(StructureEnum(GENERIC_269,
                                     "GENERIC_269",
                                     "Generic 269"));
    
    enumData.push_back(StructureEnum(GENERIC_270,
                                     "GENERIC_270",
                                     "Generic 270"));
    
    enumData.push_back(StructureEnum(GENERIC_271,
                                     "GENERIC_271",
                                     "Generic 271"));
    
    enumData.push_back(StructureEnum(GENERIC_272,
                                     "GENERIC_272",
                                     "Generic 272"));
    
    enumData.push_back(StructureEnum(GENERIC_273,
                                     "GENERIC_273",
                                     "Generic 273"));
    
    enumData.push_back(StructureEnum(GENERIC_274,
                                     "GENERIC_274",
                                     "Generic 274"));
    
    enumData.push_back(StructureEnum(GENERIC_275,
                                     "GENERIC_275",
                                     "Generic 275"));
    
    enumData.push_back(StructureEnum(GENERIC_276,
                                     "GENERIC_276",
                                     "Generic 276"));
    
    enumData.push_back(StructureEnum(GENERIC_277,
                                     "GENERIC_277",
                                     "Generic 277"));
    
    enumData.push_back(StructureEnum(GENERIC_278,
                                     "GENERIC_278",
                                     "Generic 278"));
    
    enumData.push_back(StructureEnum(GENERIC_279,
                                     "GENERIC_279",
                                     "Generic 279"));
    
    enumData.push_back(StructureEnum(GENERIC_280,
                                     "GENERIC_280",
                                     "Generic 280"));
    
    enumData.push_back(StructureEnum(GENERIC_281,
                                     "GENERIC_281",
                                     "Generic 281"));
    
    enumData.push_back(StructureEnum(GENERIC_282,
                                     "GENERIC_282",
                                     "Generic 282"));
    
    enumData.push_back(StructureEnum(GENERIC_283,
                                     "GENERIC_283",
                                     "Generic 283"));
    
    enumData.push_back(StructureEnum(GENERIC_284,
                                     "GENERIC_284",
                                     "Generic 284"));
    
    enumData.push_back(StructureEnum(GENERIC_285,
                                     "GENERIC_285",
                                     "Generic 285"));
    
    enumData.push_back(StructureEnum(GENERIC_286,
                                     "GENERIC_286",
                                     "Generic 286"));
    
    enumData.push_back(StructureEnum(GENERIC_287,
                                     "GENERIC_287",
                                     "Generic 287"));
    
    enumData.push_back(StructureEnum(GENERIC_288,
                                     "GENERIC_288",
                                     "Generic 288"));
    
    enumData.push_back(StructureEnum(GENERIC_289,
                                     "GENERIC_289",
                                     "Generic 289"));
    
    enumData.push_back(StructureEnum(GENERIC_290,
                                     "GENERIC_290",
                                     "Generic 290"));
    
    enumData.push_back(StructureEnum(GENERIC_291,
                                     "GENERIC_291",
                                     "Generic 291"));
    
    enumData.push_back(StructureEnum(GENERIC_292,
                                     "GENERIC_292",
                                     "Generic 292"));
    
    enumData.push_back(StructureEnum(GENERIC_293,
                                     "GENERIC_293",
                                     "Generic 293"));
    
    enumData.push_back(StructureEnum(GENERIC_294,
                                     "GENERIC_294",
                                     "Generic 294"));
    
    enumData.push_back(StructureEnum(GENERIC_295,
                                     "GENERIC_295",
                                     "Generic 295"));
    
    enumData.push_back(StructureEnum(GENERIC_296,
                                     "GENERIC_296",
                                     "Generic 296"));
    
    enumData.push_back(StructureEnum(GENERIC_297,
                                     "GENERIC_297",
                                     "Generic 297"));
    
    enumData.push_back(StructureEnum(GENERIC_298,
                                     "GENERIC_298",
                                     "Generic 298"));
    
    enumData.push_back(StructureEnum(GENERIC_299,
                                     "GENERIC_299",
                                     "Generic 299"));
    
    enumData.push_back(StructureEnum(GENERIC_300,
                                     "GENERIC_300",
                                     "Generic 300"));
    
    enumData.push_back(StructureEnum(GENERIC_301,
                                     "GENERIC_301",
                                     "Generic 301"));
    
    enumData.push_back(StructureEnum(GENERIC_302,
                                     "GENERIC_302",
                                     "Generic 302"));
    
    enumData.push_back(StructureEnum(GENERIC_303,
                                     "GENERIC_303",
                                     "Generic 303"));
    
    enumData.push_back(StructureEnum(GENERIC_304,
                                     "GENERIC_304",
                                     "Generic 304"));
    
    enumData.push_back(StructureEnum(GENERIC_305,
                                     "GENERIC_305",
                                     "Generic 305"));
    
    enumData.push_back(StructureEnum(GENERIC_306,
                                     "GENERIC_306",
                                     "Generic 306"));
    
    enumData.push_back(StructureEnum(GENERIC_307,
                                     "GENERIC_307",
                                     "Generic 307"));
    
    enumData.push_back(StructureEnum(GENERIC_308,
                                     "GENERIC_308",
                                     "Generic 308"));
    
    enumData.push_back(StructureEnum(GENERIC_309,
                                     "GENERIC_309",
                                     "Generic 309"));
    
    enumData.push_back(StructureEnum(GENERIC_310,
                                     "GENERIC_310",
                                     "Generic 310"));
    
    enumData.push_back(StructureEnum(GENERIC_311,
                                     "GENERIC_311",
                                     "Generic 311"));
    
    enumData.push_back(StructureEnum(GENERIC_312,
                                     "GENERIC_312",
                                     "Generic 312"));
    
    enumData.push_back(StructureEnum(GENERIC_313,
                                     "GENERIC_313",
                                     "Generic 313"));
    
    enumData.push_back(StructureEnum(GENERIC_314,
                                     "GENERIC_314",
                                     "Generic 314"));
    
    enumData.push_back(StructureEnum(GENERIC_315,
                                     "GENERIC_315",
                                     "Generic 315"));
    
    enumData.push_back(StructureEnum(GENERIC_316,
                                     "GENERIC_316",
                                     "Generic 316"));
    
    enumData.push_back(StructureEnum(GENERIC_317,
                                     "GENERIC_317",
                                     "Generic 317"));
    
    enumData.push_back(StructureEnum(GENERIC_318,
                                     "GENERIC_318",
                                     "Generic 318"));
    
    enumData.push_back(StructureEnum(GENERIC_319,
                                     "GENERIC_319",
                                     "Generic 319"));
    
    enumData.push_back(StructureEnum(GENERIC_320,
                                     "GENERIC_320",
                                     "Generic 320"));
    
    enumData.push_back(StructureEnum(GENERIC_321,
                                     "GENERIC_321",
                                     "Generic 321"));
    
    enumData.push_back(StructureEnum(GENERIC_322,
                                     "GENERIC_322",
                                     "Generic 322"));
    
    enumData.push_back(StructureEnum(GENERIC_323,
                                     "GENERIC_323",
                                     "Generic 323"));
    
    enumData.push_back(StructureEnum(GENERIC_324,
                                     "GENERIC_324",
                                     "Generic 324"));
    
    enumData.push_back(StructureEnum(GENERIC_325,
                                     "GENERIC_325",
                                     "Generic 325"));
    
    enumData.push_back(StructureEnum(GENERIC_326,
                                     "GENERIC_326",
                                     "Generic 326"));
    
    enumData.push_back(StructureEnum(GENERIC_327,
                                     "GENERIC_327",
                                     "Generic 327"));
    
    enumData.push_back(StructureEnum(GENERIC_328,
                                     "GENERIC_328",
                                     "Generic 328"));
    
    enumData.push_back(StructureEnum(GENERIC_329,
                                     "GENERIC_329",
                                     "Generic 329"));
    
    enumData.push_back(StructureEnum(GENERIC_330,
                                     "GENERIC_330",
                                     "Generic 330"));
    
    enumData.push_back(StructureEnum(GENERIC_331,
                                     "GENERIC_331",
                                     "Generic 331"));
    
    enumData.push_back(StructureEnum(GENERIC_332,
                                     "GENERIC_332",
                                     "Generic 332"));
    
    enumData.push_back(StructureEnum(GENERIC_333,
                                     "GENERIC_333",
                                     "Generic 333"));
    
    enumData.push_back(StructureEnum(GENERIC_334,
                                     "GENERIC_334",
                                     "Generic 334"));
    
    enumData.push_back(StructureEnum(GENERIC_335,
                                     "GENERIC_335",
                                     "Generic 335"));
    
    enumData.push_back(StructureEnum(GENERIC_336,
                                     "GENERIC_336",
                                     "Generic 336"));
    
    enumData.push_back(StructureEnum(GENERIC_337,
                                     "GENERIC_337",
                                     "Generic 337"));
    
    enumData.push_back(StructureEnum(GENERIC_338,
                                     "GENERIC_338",
                                     "Generic 338"));
    
    enumData.push_back(StructureEnum(GENERIC_339,
                                     "GENERIC_339",
                                     "Generic 339"));
    
    enumData.push_back(StructureEnum(GENERIC_340,
                                     "GENERIC_340",
                                     "Generic 340"));
    
    enumData.push_back(StructureEnum(GENERIC_341,
                                     "GENERIC_341",
                                     "Generic 341"));
    
    enumData.push_back(StructureEnum(GENERIC_342,
                                     "GENERIC_342",
                                     "Generic 342"));
    
    enumData.push_back(StructureEnum(GENERIC_343,
                                     "GENERIC_343",
                                     "Generic 343"));
    
    enumData.push_back(StructureEnum(GENERIC_344,
                                     "GENERIC_344",
                                     "Generic 344"));
    
    enumData.push_back(StructureEnum(GENERIC_345,
                                     "GENERIC_345",
                                     "Generic 345"));
    
    enumData.push_back(StructureEnum(GENERIC_346,
                                     "GENERIC_346",
                                     "Generic 346"));
    
    enumData.push_back(StructureEnum(GENERIC_347,
                                     "GENERIC_347",
                                     "Generic 347"));
    
    enumData.push_back(StructureEnum(GENERIC_348,
                                     "GENERIC_348",
                                     "Generic 348"));
    
    enumData.push_back(StructureEnum(GENERIC_349,
                                     "GENERIC_349",
                                     "Generic 349"));
    
    enumData.push_back(StructureEnum(GENERIC_350,
                                     "GENERIC_350",
                                     "Generic 350"));
    
    enumData.push_back(StructureEnum(GENERIC_351,
                                     "GENERIC_351",
                                     "Generic 351"));
    
    enumData.push_back(StructureEnum(GENERIC_352,
                                     "GENERIC_352",
                                     "Generic 352"));
    
    enumData.push_back(StructureEnum(GENERIC_353,
                                     "GENERIC_353",
                                     "Generic 353"));
    
    enumData.push_back(StructureEnum(GENERIC_354,
                                     "GENERIC_354",
                                     "Generic 354"));
    
    enumData.push_back(StructureEnum(GENERIC_355,
                                     "GENERIC_355",
                                     "Generic 355"));
    
    enumData.push_back(StructureEnum(GENERIC_356,
                                     "GENERIC_356",
                                     "Generic 356"));
    
    enumData.push_back(StructureEnum(GENERIC_357,
                                     "GENERIC_357",
                                     "Generic 357"));
    
    enumData.push_back(StructureEnum(GENERIC_358,
                                     "GENERIC_358",
                                     "Generic 358"));
    
    enumData.push_back(StructureEnum(GENERIC_359,
                                     "GENERIC_359",
                                     "Generic 359"));
    
    enumData.push_back(StructureEnum(GENERIC_360,
                                     "GENERIC_360",
                                     "Generic 360"));
    
    enumData.push_back(StructureEnum(GENERIC_361,
                                     "GENERIC_361",
                                     "Generic 361"));
    
    enumData.push_back(StructureEnum(GENERIC_362,
                                     "GENERIC_362",
                                     "Generic 362"));
    
    enumData.push_back(StructureEnum(GENERIC_363,
                                     "GENERIC_363",
                                     "Generic 363"));
    
    enumData.push_back(StructureEnum(GENERIC_364,
                                     "GENERIC_364",
                                     "Generic 364"));
    
    enumData.push_back(StructureEnum(GENERIC_365,
                                     "GENERIC_365",
                                     "Generic 365"));
    
    enumData.push_back(StructureEnum(GENERIC_366,
                                     "GENERIC_366",
                                     "Generic 366"));
    
    enumData.push_back(StructureEnum(GENERIC_367,
                                     "GENERIC_367",
                                     "Generic 367"));
    
    enumData.push_back(StructureEnum(GENERIC_368,
                                     "GENERIC_368",
                                     "Generic 368"));
    
    enumData.push_back(StructureEnum(GENERIC_369,
                                     "GENERIC_369",
                                     "Generic 369"));
    
    enumData.push_back(StructureEnum(GENERIC_370,
                                     "GENERIC_370",
                                     "Generic 370"));
    
    enumData.push_back(StructureEnum(GENERIC_371,
                                     "GENERIC_371",
                                     "Generic 371"));
    
    enumData.push_back(StructureEnum(GENERIC_372,
                                     "GENERIC_372",
                                     "Generic 372"));
    
    enumData.push_back(StructureEnum(GENERIC_373,
                                     "GENERIC_373",
                                     "Generic 373"));
    
    enumData.push_back(StructureEnum(GENERIC_374,
                                     "GENERIC_374",
                                     "Generic 374"));
    
    enumData.push_back(StructureEnum(GENERIC_375,
                                     "GENERIC_375",
                                     "Generic 375"));
    
    enumData.push_back(StructureEnum(GENERIC_376,
                                     "GENERIC_376",
                                     "Generic 376"));
    
    enumData.push_back(StructureEnum(GENERIC_377,
                                     "GENERIC_377",
                                     "Generic 377"));
    
    enumData.push_back(StructureEnum(GENERIC_378,
                                     "GENERIC_378",
                                     "Generic 378"));
    
    enumData.push_back(StructureEnum(GENERIC_379,
                                     "GENERIC_379",
                                     "Generic 379"));
    
    enumData.push_back(StructureEnum(GENERIC_380,
                                     "GENERIC_380",
                                     "Generic 380"));
    
    enumData.push_back(StructureEnum(GENERIC_381,
                                     "GENERIC_381",
                                     "Generic 381"));
    
    enumData.push_back(StructureEnum(GENERIC_382,
                                     "GENERIC_382",
                                     "Generic 382"));
    
    enumData.push_back(StructureEnum(GENERIC_383,
                                     "GENERIC_383",
                                     "Generic 383"));
    
    enumData.push_back(StructureEnum(GENERIC_384,
                                     "GENERIC_384",
                                     "Generic 384"));
    
    enumData.push_back(StructureEnum(GENERIC_385,
                                     "GENERIC_385",
                                     "Generic 385"));
    
    enumData.push_back(StructureEnum(GENERIC_386,
                                     "GENERIC_386",
                                     "Generic 386"));
    
    enumData.push_back(StructureEnum(GENERIC_387,
                                     "GENERIC_387",
                                     "Generic 387"));
    
    enumData.push_back(StructureEnum(GENERIC_388,
                                     "GENERIC_388",
                                     "Generic 388"));
    
    enumData.push_back(StructureEnum(GENERIC_389,
                                     "GENERIC_389",
                                     "Generic 389"));
    
    enumData.push_back(StructureEnum(GENERIC_390,
                                     "GENERIC_390",
                                     "Generic 390"));
    
    enumData.push_back(StructureEnum(GENERIC_391,
                                     "GENERIC_391",
                                     "Generic 391"));
    
    enumData.push_back(StructureEnum(GENERIC_392,
                                     "GENERIC_392",
                                     "Generic 392"));
    
    enumData.push_back(StructureEnum(GENERIC_393,
                                     "GENERIC_393",
                                     "Generic 393"));
    
    enumData.push_back(StructureEnum(GENERIC_394,
                                     "GENERIC_394",
                                     "Generic 394"));
    
    enumData.push_back(StructureEnum(GENERIC_395,
                                     "GENERIC_395",
                                     "Generic 395"));
    
    enumData.push_back(StructureEnum(GENERIC_396,
                                     "GENERIC_396",
                                     "Generic 396"));
    
    enumData.push_back(StructureEnum(GENERIC_397,
                                     "GENERIC_397",
                                     "Generic 397"));
    
    enumData.push_back(StructureEnum(GENERIC_398,
                                     "GENERIC_398",
                                     "Generic 398"));
    
    enumData.push_back(StructureEnum(GENERIC_399,
                                     "GENERIC_399",
                                     "Generic 399"));
    
    enumData.push_back(StructureEnum(GENERIC_400,
                                     "GENERIC_400",
                                     "Generic 400"));
    
    enumData.push_back(StructureEnum(GENERIC_401,
                                     "GENERIC_401",
                                     "Generic 401"));
    
    enumData.push_back(StructureEnum(GENERIC_402,
                                     "GENERIC_402",
                                     "Generic 402"));
    
    enumData.push_back(StructureEnum(GENERIC_403,
                                     "GENERIC_403",
                                     "Generic 403"));
    
    enumData.push_back(StructureEnum(GENERIC_404,
                                     "GENERIC_404",
                                     "Generic 404"));
    
    enumData.push_back(StructureEnum(GENERIC_405,
                                     "GENERIC_405",
                                     "Generic 405"));
    
    enumData.push_back(StructureEnum(GENERIC_406,
                                     "GENERIC_406",
                                     "Generic 406"));
    
    enumData.push_back(StructureEnum(GENERIC_407,
                                     "GENERIC_407",
                                     "Generic 407"));
    
    enumData.push_back(StructureEnum(GENERIC_408,
                                     "GENERIC_408",
                                     "Generic 408"));
    
    enumData.push_back(StructureEnum(GENERIC_409,
                                     "GENERIC_409",
                                     "Generic 409"));
    
    enumData.push_back(StructureEnum(GENERIC_410,
                                     "GENERIC_410",
                                     "Generic 410"));
    
    enumData.push_back(StructureEnum(GENERIC_411,
                                     "GENERIC_411",
                                     "Generic 411"));
    
    enumData.push_back(StructureEnum(GENERIC_412,
                                     "GENERIC_412",
                                     "Generic 412"));
    
    enumData.push_back(StructureEnum(GENERIC_413,
                                     "GENERIC_413",
                                     "Generic 413"));
    
    enumData.push_back(StructureEnum(GENERIC_414,
                                     "GENERIC_414",
                                     "Generic 414"));
    
    enumData.push_back(StructureEnum(GENERIC_415,
                                     "GENERIC_415",
                                     "Generic 415"));
    
    enumData.push_back(StructureEnum(GENERIC_416,
                                     "GENERIC_416",
                                     "Generic 416"));
    
    enumData.push_back(StructureEnum(GENERIC_417,
                                     "GENERIC_417",
                                     "Generic 417"));
    
    enumData.push_back(StructureEnum(GENERIC_418,
                                     "GENERIC_418",
                                     "Generic 418"));
    
    enumData.push_back(StructureEnum(GENERIC_419,
                                     "GENERIC_419",
                                     "Generic 419"));
    
    enumData.push_back(StructureEnum(GENERIC_420,
                                     "GENERIC_420",
                                     "Generic 420"));
    
    enumData.push_back(StructureEnum(GENERIC_421,
                                     "GENERIC_421",
                                     "Generic 421"));
    
    enumData.push_back(StructureEnum(GENERIC_422,
                                     "GENERIC_422",
                                     "Generic 422"));
    
    enumData.push_back(StructureEnum(GENERIC_423,
                                     "GENERIC_423",
                                     "Generic 423"));
    
    enumData.push_back(StructureEnum(GENERIC_424,
                                     "GENERIC_424",
                                     "Generic 424"));
    
    enumData.push_back(StructureEnum(GENERIC_425,
                                     "GENERIC_425",
                                     "Generic 425"));
    
    enumData.push_back(StructureEnum(GENERIC_426,
                                     "GENERIC_426",
                                     "Generic 426"));
    
    enumData.push_back(StructureEnum(GENERIC_427,
                                     "GENERIC_427",
                                     "Generic 427"));
    
    enumData.push_back(StructureEnum(GENERIC_428,
                                     "GENERIC_428",
                                     "Generic 428"));
    
    enumData.push_back(StructureEnum(GENERIC_429,
                                     "GENERIC_429",
                                     "Generic 429"));
    
    enumData.push_back(StructureEnum(GENERIC_430,
                                     "GENERIC_430",
                                     "Generic 430"));
    
    enumData.push_back(StructureEnum(GENERIC_431,
                                     "GENERIC_431",
                                     "Generic 431"));
    
    enumData.push_back(StructureEnum(GENERIC_432,
                                     "GENERIC_432",
                                     "Generic 432"));
    
    enumData.push_back(StructureEnum(GENERIC_433,
                                     "GENERIC_433",
                                     "Generic 433"));
    
    enumData.push_back(StructureEnum(GENERIC_434,
                                     "GENERIC_434",
                                     "Generic 434"));
    
    enumData.push_back(StructureEnum(GENERIC_435,
                                     "GENERIC_435",
                                     "Generic 435"));
    
    enumData.push_back(StructureEnum(GENERIC_436,
                                     "GENERIC_436",
                                     "Generic 436"));
    
    enumData.push_back(StructureEnum(GENERIC_437,
                                     "GENERIC_437",
                                     "Generic 437"));
    
    enumData.push_back(StructureEnum(GENERIC_438,
                                     "GENERIC_438",
                                     "Generic 438"));
    
    enumData.push_back(StructureEnum(GENERIC_439,
                                     "GENERIC_439",
                                     "Generic 439"));
    
    enumData.push_back(StructureEnum(GENERIC_440,
                                     "GENERIC_440",
                                     "Generic 440"));
    
    enumData.push_back(StructureEnum(GENERIC_441,
                                     "GENERIC_441",
                                     "Generic 441"));
    
    enumData.push_back(StructureEnum(GENERIC_442,
                                     "GENERIC_442",
                                     "Generic 442"));
    
    enumData.push_back(StructureEnum(GENERIC_443,
                                     "GENERIC_443",
                                     "Generic 443"));
    
    enumData.push_back(StructureEnum(GENERIC_444,
                                     "GENERIC_444",
                                     "Generic 444"));
    
    enumData.push_back(StructureEnum(GENERIC_445,
                                     "GENERIC_445",
                                     "Generic 445"));
    
    enumData.push_back(StructureEnum(GENERIC_446,
                                     "GENERIC_446",
                                     "Generic 446"));
    
    enumData.push_back(StructureEnum(GENERIC_447,
                                     "GENERIC_447",
                                     "Generic 447"));
    
    enumData.push_back(StructureEnum(GENERIC_448,
                                     "GENERIC_448",
                                     "Generic 448"));
    
    enumData.push_back(StructureEnum(GENERIC_449,
                                     "GENERIC_449",
                                     "Generic 449"));
    
    enumData.push_back(StructureEnum(GENERIC_450,
                                     "GENERIC_450",
                                     "Generic 450"));
    
    enumData.push_back(StructureEnum(GENERIC_451,
                                     "GENERIC_451",
                                     "Generic 451"));
    
    enumData.push_back(StructureEnum(GENERIC_452,
                                     "GENERIC_452",
                                     "Generic 452"));
    
    enumData.push_back(StructureEnum(GENERIC_453,
                                     "GENERIC_453",
                                     "Generic 453"));
    
    enumData.push_back(StructureEnum(GENERIC_454,
                                     "GENERIC_454",
                                     "Generic 454"));
    
    enumData.push_back(StructureEnum(GENERIC_455,
                                     "GENERIC_455",
                                     "Generic 455"));
    
    enumData.push_back(StructureEnum(GENERIC_456,
                                     "GENERIC_456",
                                     "Generic 456"));
    
    enumData.push_back(StructureEnum(GENERIC_457,
                                     "GENERIC_457",
                                     "Generic 457"));
    
    enumData.push_back(StructureEnum(GENERIC_458,
                                     "GENERIC_458",
                                     "Generic 458"));
    
    enumData.push_back(StructureEnum(GENERIC_459,
                                     "GENERIC_459",
                                     "Generic 459"));
    
    enumData.push_back(StructureEnum(GENERIC_460,
                                     "GENERIC_460",
                                     "Generic 460"));
    
    enumData.push_back(StructureEnum(GENERIC_461,
                                     "GENERIC_461",
                                     "Generic 461"));
    
    enumData.push_back(StructureEnum(GENERIC_462,
                                     "GENERIC_462",
                                     "Generic 462"));
    
    enumData.push_back(StructureEnum(GENERIC_463,
                                     "GENERIC_463",
                                     "Generic 463"));
    
    enumData.push_back(StructureEnum(GENERIC_464,
                                     "GENERIC_464",
                                     "Generic 464"));
    
    enumData.push_back(StructureEnum(GENERIC_465,
                                     "GENERIC_465",
                                     "Generic 465"));
    
    enumData.push_back(StructureEnum(GENERIC_466,
                                     "GENERIC_466",
                                     "Generic 466"));
    
    enumData.push_back(StructureEnum(GENERIC_467,
                                     "GENERIC_467",
                                     "Generic 467"));
    
    enumData.push_back(StructureEnum(GENERIC_468,
                                     "GENERIC_468",
                                     "Generic 468"));
    
    enumData.push_back(StructureEnum(GENERIC_469,
                                     "GENERIC_469",
                                     "Generic 469"));
    
    enumData.push_back(StructureEnum(GENERIC_470,
                                     "GENERIC_470",
                                     "Generic 470"));
    
    enumData.push_back(StructureEnum(GENERIC_471,
                                     "GENERIC_471",
                                     "Generic 471"));
    
    enumData.push_back(StructureEnum(GENERIC_472,
                                     "GENERIC_472",
                                     "Generic 472"));
    
    enumData.push_back(StructureEnum(GENERIC_473,
                                     "GENERIC_473",
                                     "Generic 473"));
    
    enumData.push_back(StructureEnum(GENERIC_474,
                                     "GENERIC_474",
                                     "Generic 474"));
    
    enumData.push_back(StructureEnum(GENERIC_475,
                                     "GENERIC_475",
                                     "Generic 475"));
    
    enumData.push_back(StructureEnum(GENERIC_476,
                                     "GENERIC_476",
                                     "Generic 476"));
    
    enumData.push_back(StructureEnum(GENERIC_477,
                                     "GENERIC_477",
                                     "Generic 477"));
    
    enumData.push_back(StructureEnum(GENERIC_478,
                                     "GENERIC_478",
                                     "Generic 478"));
    
    enumData.push_back(StructureEnum(GENERIC_479,
                                     "GENERIC_479",
                                     "Generic 479"));
    
    enumData.push_back(StructureEnum(GENERIC_480,
                                     "GENERIC_480",
                                     "Generic 480"));
    
    enumData.push_back(StructureEnum(GENERIC_481,
                                     "GENERIC_481",
                                     "Generic 481"));
    
    enumData.push_back(StructureEnum(GENERIC_482,
                                     "GENERIC_482",
                                     "Generic 482"));
    
    enumData.push_back(StructureEnum(GENERIC_483,
                                     "GENERIC_483",
                                     "Generic 483"));
    
    enumData.push_back(StructureEnum(GENERIC_484,
                                     "GENERIC_484",
                                     "Generic 484"));
    
    enumData.push_back(StructureEnum(GENERIC_485,
                                     "GENERIC_485",
                                     "Generic 485"));
    
    enumData.push_back(StructureEnum(GENERIC_486,
                                     "GENERIC_486",
                                     "Generic 486"));
    
    enumData.push_back(StructureEnum(GENERIC_487,
                                     "GENERIC_487",
                                     "Generic 487"));
    
    enumData.push_back(StructureEnum(GENERIC_488,
                                     "GENERIC_488",
                                     "Generic 488"));
    
    enumData.push_back(StructureEnum(GENERIC_489,
                                     "GENERIC_489",
                                     "Generic 489"));
    
    enumData.push_back(StructureEnum(GENERIC_490,
                                     "GENERIC_490",
                                     "Generic 490"));
    
    enumData.push_back(StructureEnum(GENERIC_491,
                                     "GENERIC_491",
                                     "Generic 491"));
    
    enumData.push_back(StructureEnum(GENERIC_492,
                                     "GENERIC_492",
                                     "Generic 492"));
    
    enumData.push_back(StructureEnum(GENERIC_493,
                                     "GENERIC_493",
                                     "Generic 493"));
    
    enumData.push_back(StructureEnum(GENERIC_494,
                                     "GENERIC_494",
                                     "Generic 494"));
    
    enumData.push_back(StructureEnum(GENERIC_495,
                                     "GENERIC_495",
                                     "Generic 495"));
    
    enumData.push_back(StructureEnum(GENERIC_496,
                                     "GENERIC_496",
                                     "Generic 496"));
    
    enumData.push_back(StructureEnum(GENERIC_497,
                                     "GENERIC_497",
                                     "Generic 497"));
    
    enumData.push_back(StructureEnum(GENERIC_498,
                                     "GENERIC_498",
                                     "Generic 498"));
    
    enumData.push_back(StructureEnum(GENERIC_499,
                                     "GENERIC_499",
                                     "Generic 499"));
    
    enumData.push_back(StructureEnum(GENERIC_500,
                                     "GENERIC_500",
                                     "Generic 500"));

}

/**
 * Find the data for and enumerated value.
 * @param enumValue
 *     The enumerated value.
 * @return Pointer to data for this enumerated type
 * or NULL if no data for type or if type is invalid.
 */
const StructureEnum*
StructureEnum::findData(const Enum enumValue)
{
    if (initializedFlag == false) initialize();

    /*
     * Use a table (built once) that maps an enum value to its index in
     * enumData instead of a linear search.  enumData is NOT in enum value
     * order (its order is used elsewhere and must not change).  The table
     * maps to the FIRST matching element, as did the linear search.
     * Note: a function-local static is initialized in a thread-safe manner.
     */
    static const std::vector<int32_t> enumValueToDataIndex = []() {
        int32_t maxValue(-1);
        for (const auto& d : enumData) {
            maxValue = std::max(maxValue, static_cast<int32_t>(d.enumValue));
        }
        std::vector<int32_t> table(maxValue + 1, -1);
        for (size_t i = 0; i < enumData.size(); i++) {
            const int32_t value(static_cast<int32_t>(enumData[i].enumValue));
            if ((value >= 0)
                && (table[value] < 0)) {
                table[value] = static_cast<int32_t>(i);
            }
        }
        return table;
    }();
    
    const int32_t value(static_cast<int32_t>(enumValue));
    if ((value >= 0)
        && (value < static_cast<int32_t>(enumValueToDataIndex.size()))) {
        const int32_t dataIndex(enumValueToDataIndex[value]);
        if (dataIndex >= 0) {
            return &enumData[dataIndex];
        }
    }

    return NULL;
}

/**
 * Get a string representation of the enumerated type.
 * @param enumValue 
 *     Enumerated value.
 * @return 
 *     String representing enumerated value.
 */
AString 
StructureEnum::toName(Enum enumValue) {
    if (initializedFlag == false) initialize();
    
    const StructureEnum* enumInstance = findData(enumValue);
    return enumInstance->name;
}

/**
 * Get an enumerated value corresponding to its name.
 * @param name 
 *     Name of enumerated value.
 * @param isValidOut 
 *     If not NULL, it is set indicating that a
 *     enum value exists for the input name.
 * @return 
 *     Enumerated value.
 */
StructureEnum::Enum 
StructureEnum::fromName(const AString& name, bool* isValidOut)
{
    if (initializedFlag == false) initialize();
    
    bool validFlag = false;
    Enum enumValue = INVALID;
    
    for (std::vector<StructureEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        const StructureEnum& d = *iter;
        if (d.name == name) {
            enumValue = d.enumValue;
            validFlag = true;
            break;
        }
    }
    
    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if (validFlag == false) {
        CaretAssertMessage(0, AString("Name " + name + " failed to match enumerated value for type StructureEnum"));
    }
    return enumValue;
}

/**
 * Get a GUI string representation of the enumerated type.
 * @param enumValue 
 *     Enumerated value.
 * @return 
 *     String representing enumerated value.
 */
AString 
StructureEnum::toGuiName(Enum enumValue) {
    if (initializedFlag == false) initialize();
    
    const StructureEnum* enumInstance = findData(enumValue);
    return enumInstance->guiName;
}

/**
 * Get an enumerated value corresponding to its GUI name.
 * @param s 
 *     Name of enumerated value.
 * @param isValidOut 
 *     If not NULL, it is set indicating that a
 *     enum value exists for the input name.
 * @return 
 *     Enumerated value.
 */
StructureEnum::Enum 
StructureEnum::fromGuiName(const AString& guiName, bool* isValidOut)
{
    if (initializedFlag == false) initialize();
    
    bool validFlag = false;
    Enum enumValue = INVALID;
    
    for (std::vector<StructureEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        const StructureEnum& d = *iter;
        if (d.guiName == guiName) {
            enumValue = d.enumValue;
            validFlag = true;
            break;
        }
    }
    
    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if (validFlag == false) {
        CaretAssertMessage(0, AString("guiName " + guiName + " failed to match enumerated value for type StructureEnum"));
    }
    return enumValue;
}

/**
 * Get a GUI string representation of the enumerated type.
 * @param enumValue
 *     Enumerated value.
 * @return
 *     String representing enumerated value.
 */
AString
StructureEnum::toCiftiName(Enum enumValue) {
    if (initializedFlag == false) initialize();

    const StructureEnum* enumInstance = findData(enumValue);
    return "CIFTI_STRUCTURE_" + enumInstance->name;
}

/**
 * Get an enumerated value corresponding to its GUI name.
 * @param s
 *     Name of enumerated value.
 * @param isValidOut
 *     If not NULL, it is set indicating that a
 *     enum value exists for the input name.
 * @return
 *     Enumerated value.
 */
StructureEnum::Enum
StructureEnum::fromCiftiName(const AString& ciftiName, bool* isValidOut)
{
    if (initializedFlag == false) initialize();

    bool validFlag = false;
    Enum enumValue = INVALID;
    if (ciftiName.startsWith("CIFTI_STRUCTURE_"))
    {
        QString toMatch = ciftiName.mid(16);
        for (std::vector<StructureEnum>::iterator iter = enumData.begin();
            iter != enumData.end();
            iter++) {
            const StructureEnum& d = *iter;
            if (toMatch == d.name) {
                enumValue = d.enumValue;
                validFlag = true;
                break;
            }
        }
    }

    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if (validFlag == false) {
        CaretAssertMessage(0, AString("ciftiName " + ciftiName + " failed to match enumerated value for type StructureEnum"));
    }
    return enumValue;
}

/**
 * Get the integer code for a data type.
 *
 * @return
 *    Integer code for data type.
 */
int32_t
StructureEnum::toIntegerCode(Enum enumValue)
{
    if (initializedFlag == false) initialize();
    const StructureEnum* enumInstance = findData(enumValue);
    return enumInstance->integerCode;
}

/**
 * Find the data type corresponding to an integer code.
 *
 * @param integerCode
 *     Integer code for enum.
 * @param isValidOut
 *     If not NULL, on exit isValidOut will indicate if
 *     integer code is valid.
 * @return
 *     Enum for integer code.
 */
StructureEnum::Enum
StructureEnum::fromIntegerCode(const int32_t integerCode, bool* isValidOut)
{
    if (initializedFlag == false) initialize();
    
    bool validFlag = false;
    Enum enumValue = INVALID;
    
    for (std::vector<StructureEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        const StructureEnum& enumInstance = *iter;
        if (enumInstance.integerCode == integerCode) {
            enumValue = enumInstance.enumValue;
            validFlag = true;
            break;
        }
    }
    
    if (isValidOut != 0) {
        *isValidOut = validFlag;
    }
    else if (validFlag == false) {
        CaretAssertMessage(0, AString("Integer code " + AString::number(integerCode) + " failed to match enumerated value for type StructureEnum"));
    }
    return enumValue;
}

/**
 * Get all of the enumerated type values.  The values can be used
 * as parameters to toXXX() methods to get associated metadata.
 *
 * @param allEnums
 *     A vector that is OUTPUT containing all of the enumerated values
 *     except ALL.
 */
void
StructureEnum::getAllEnums(std::vector<StructureEnum::Enum>& allEnums)
{
    if (initializedFlag == false) initialize();
    
    allEnums.clear();
    
    for (std::vector<StructureEnum>::iterator iter = enumData.begin();
         iter != enumData.end();
         iter++) {
        StructureEnum::Enum value =iter->enumValue;
        if (value == ALL) {
            // nothing
        }
        else {
            allEnums.push_back(iter->enumValue);
        }
    }
}

/**
 * Is this 'right' structure?
 * @param enumValue
 *   The enumerated type.
 * @return 
 *   true if the enumerated value represents a 'right' structure, else false.
 */
bool 
StructureEnum::isRight(const Enum enumValue)
{
    switch (enumValue)
    {
        case ACCUMBENS_RIGHT:
        case AMYGDALA_RIGHT:
        case CAUDATE_RIGHT:
        case CEREBELLAR_WHITE_MATTER_RIGHT:
        case CEREBELLUM_RIGHT:
        case CEREBRAL_WHITE_MATTER_RIGHT:
        case CORTEX_RIGHT:
        case DIENCEPHALON_VENTRAL_RIGHT:
        case HIPPOCAMPUS_DENTATE_RIGHT:
        case HIPPOCAMPUS_RIGHT:
        case PALLIDUM_RIGHT:
        case PUTAMEN_RIGHT:
        case THALAMUS_RIGHT:
            return true;
        case ALL://avoid default so smart compilers can warn when a new structure isn't added here
        case ALL_GREY_MATTER:
        case ALL_WHITE_MATTER:
        case BRAIN_STEM:
        case CEREBELLUM:
        case CORTEX:
        case INVALID:
        case OTHER:
        case OTHER_GREY_MATTER:
        case OTHER_WHITE_MATTER:
            return false;//visually separate none/both from opposite cases
        case ACCUMBENS_LEFT:
        case AMYGDALA_LEFT:
        case CAUDATE_LEFT:
        case CEREBELLAR_WHITE_MATTER_LEFT:
        case CEREBELLUM_LEFT:
        case CEREBRAL_WHITE_MATTER_LEFT:
        case CORTEX_LEFT:
        case DIENCEPHALON_VENTRAL_LEFT:
        case HIPPOCAMPUS_DENTATE_LEFT:
        case HIPPOCAMPUS_LEFT:
        case PALLIDUM_LEFT:
        case PUTAMEN_LEFT:
        case THALAMUS_LEFT:
            return false;
        case GENERIC_1:
        case GENERIC_2:
        case GENERIC_3:
        case GENERIC_4:
        case GENERIC_5:
        case GENERIC_6:
        case GENERIC_7:
        case GENERIC_8:
        case GENERIC_9:
        case GENERIC_10:
        case GENERIC_11:
        case GENERIC_12:
        case GENERIC_13:
        case GENERIC_14:
        case GENERIC_15:
        case GENERIC_16:
        case GENERIC_17:
        case GENERIC_18:
        case GENERIC_19:
        case GENERIC_20:
        case GENERIC_21:
        case GENERIC_22:
        case GENERIC_23:
        case GENERIC_24:
        case GENERIC_25:
        case GENERIC_26:
        case GENERIC_27:
        case GENERIC_28:
        case GENERIC_29:
        case GENERIC_30:
        case GENERIC_31:
        case GENERIC_32:
        case GENERIC_33:
        case GENERIC_34:
        case GENERIC_35:
        case GENERIC_36:
        case GENERIC_37:
        case GENERIC_38:
        case GENERIC_39:
        case GENERIC_40:
        case GENERIC_41:
        case GENERIC_42:
        case GENERIC_43:
        case GENERIC_44:
        case GENERIC_45:
        case GENERIC_46:
        case GENERIC_47:
        case GENERIC_48:
        case GENERIC_49:
        case GENERIC_50:
        case GENERIC_51:
        case GENERIC_52:
        case GENERIC_53:
        case GENERIC_54:
        case GENERIC_55:
        case GENERIC_56:
        case GENERIC_57:
        case GENERIC_58:
        case GENERIC_59:
        case GENERIC_60:
        case GENERIC_61:
        case GENERIC_62:
        case GENERIC_63:
        case GENERIC_64:
        case GENERIC_65:
        case GENERIC_66:
        case GENERIC_67:
        case GENERIC_68:
        case GENERIC_69:
        case GENERIC_70:
        case GENERIC_71:
        case GENERIC_72:
        case GENERIC_73:
        case GENERIC_74:
        case GENERIC_75:
        case GENERIC_76:
        case GENERIC_77:
        case GENERIC_78:
        case GENERIC_79:
        case GENERIC_80:
        case GENERIC_81:
        case GENERIC_82:
        case GENERIC_83:
        case GENERIC_84:
        case GENERIC_85:
        case GENERIC_86:
        case GENERIC_87:
        case GENERIC_88:
        case GENERIC_89:
        case GENERIC_90:
        case GENERIC_91:
        case GENERIC_92:
        case GENERIC_93:
        case GENERIC_94:
        case GENERIC_95:
        case GENERIC_96:
        case GENERIC_97:
        case GENERIC_98:
        case GENERIC_99:
        case GENERIC_100:
        case GENERIC_101:
        case GENERIC_102:
        case GENERIC_103:
        case GENERIC_104:
        case GENERIC_105:
        case GENERIC_106:
        case GENERIC_107:
        case GENERIC_108:
        case GENERIC_109:
        case GENERIC_110:
        case GENERIC_111:
        case GENERIC_112:
        case GENERIC_113:
        case GENERIC_114:
        case GENERIC_115:
        case GENERIC_116:
        case GENERIC_117:
        case GENERIC_118:
        case GENERIC_119:
        case GENERIC_120:
        case GENERIC_121:
        case GENERIC_122:
        case GENERIC_123:
        case GENERIC_124:
        case GENERIC_125:
        case GENERIC_126:
        case GENERIC_127:
        case GENERIC_128:
        case GENERIC_129:
        case GENERIC_130:
        case GENERIC_131:
        case GENERIC_132:
        case GENERIC_133:
        case GENERIC_134:
        case GENERIC_135:
        case GENERIC_136:
        case GENERIC_137:
        case GENERIC_138:
        case GENERIC_139:
        case GENERIC_140:
        case GENERIC_141:
        case GENERIC_142:
        case GENERIC_143:
        case GENERIC_144:
        case GENERIC_145:
        case GENERIC_146:
        case GENERIC_147:
        case GENERIC_148:
        case GENERIC_149:
        case GENERIC_150:
        case GENERIC_151:
        case GENERIC_152:
        case GENERIC_153:
        case GENERIC_154:
        case GENERIC_155:
        case GENERIC_156:
        case GENERIC_157:
        case GENERIC_158:
        case GENERIC_159:
        case GENERIC_160:
        case GENERIC_161:
        case GENERIC_162:
        case GENERIC_163:
        case GENERIC_164:
        case GENERIC_165:
        case GENERIC_166:
        case GENERIC_167:
        case GENERIC_168:
        case GENERIC_169:
        case GENERIC_170:
        case GENERIC_171:
        case GENERIC_172:
        case GENERIC_173:
        case GENERIC_174:
        case GENERIC_175:
        case GENERIC_176:
        case GENERIC_177:
        case GENERIC_178:
        case GENERIC_179:
        case GENERIC_180:
        case GENERIC_181:
        case GENERIC_182:
        case GENERIC_183:
        case GENERIC_184:
        case GENERIC_185:
        case GENERIC_186:
        case GENERIC_187:
        case GENERIC_188:
        case GENERIC_189:
        case GENERIC_190:
        case GENERIC_191:
        case GENERIC_192:
        case GENERIC_193:
        case GENERIC_194:
        case GENERIC_195:
        case GENERIC_196:
        case GENERIC_197:
        case GENERIC_198:
        case GENERIC_199:
        case GENERIC_200:
        case GENERIC_201:
        case GENERIC_202:
        case GENERIC_203:
        case GENERIC_204:
        case GENERIC_205:
        case GENERIC_206:
        case GENERIC_207:
        case GENERIC_208:
        case GENERIC_209:
        case GENERIC_210:
        case GENERIC_211:
        case GENERIC_212:
        case GENERIC_213:
        case GENERIC_214:
        case GENERIC_215:
        case GENERIC_216:
        case GENERIC_217:
        case GENERIC_218:
        case GENERIC_219:
        case GENERIC_220:
        case GENERIC_221:
        case GENERIC_222:
        case GENERIC_223:
        case GENERIC_224:
        case GENERIC_225:
        case GENERIC_226:
        case GENERIC_227:
        case GENERIC_228:
        case GENERIC_229:
        case GENERIC_230:
        case GENERIC_231:
        case GENERIC_232:
        case GENERIC_233:
        case GENERIC_234:
        case GENERIC_235:
        case GENERIC_236:
        case GENERIC_237:
        case GENERIC_238:
        case GENERIC_239:
        case GENERIC_240:
        case GENERIC_241:
        case GENERIC_242:
        case GENERIC_243:
        case GENERIC_244:
        case GENERIC_245:
        case GENERIC_246:
        case GENERIC_247:
        case GENERIC_248:
        case GENERIC_249:
        case GENERIC_250:
        case GENERIC_251:
        case GENERIC_252:
        case GENERIC_253:
        case GENERIC_254:
        case GENERIC_255:
        case GENERIC_256:
        case GENERIC_257:
        case GENERIC_258:
        case GENERIC_259:
        case GENERIC_260:
        case GENERIC_261:
        case GENERIC_262:
        case GENERIC_263:
        case GENERIC_264:
        case GENERIC_265:
        case GENERIC_266:
        case GENERIC_267:
        case GENERIC_268:
        case GENERIC_269:
        case GENERIC_270:
        case GENERIC_271:
        case GENERIC_272:
        case GENERIC_273:
        case GENERIC_274:
        case GENERIC_275:
        case GENERIC_276:
        case GENERIC_277:
        case GENERIC_278:
        case GENERIC_279:
        case GENERIC_280:
        case GENERIC_281:
        case GENERIC_282:
        case GENERIC_283:
        case GENERIC_284:
        case GENERIC_285:
        case GENERIC_286:
        case GENERIC_287:
        case GENERIC_288:
        case GENERIC_289:
        case GENERIC_290:
        case GENERIC_291:
        case GENERIC_292:
        case GENERIC_293:
        case GENERIC_294:
        case GENERIC_295:
        case GENERIC_296:
        case GENERIC_297:
        case GENERIC_298:
        case GENERIC_299:
        case GENERIC_300:
        case GENERIC_301:
        case GENERIC_302:
        case GENERIC_303:
        case GENERIC_304:
        case GENERIC_305:
        case GENERIC_306:
        case GENERIC_307:
        case GENERIC_308:
        case GENERIC_309:
        case GENERIC_310:
        case GENERIC_311:
        case GENERIC_312:
        case GENERIC_313:
        case GENERIC_314:
        case GENERIC_315:
        case GENERIC_316:
        case GENERIC_317:
        case GENERIC_318:
        case GENERIC_319:
        case GENERIC_320:
        case GENERIC_321:
        case GENERIC_322:
        case GENERIC_323:
        case GENERIC_324:
        case GENERIC_325:
        case GENERIC_326:
        case GENERIC_327:
        case GENERIC_328:
        case GENERIC_329:
        case GENERIC_330:
        case GENERIC_331:
        case GENERIC_332:
        case GENERIC_333:
        case GENERIC_334:
        case GENERIC_335:
        case GENERIC_336:
        case GENERIC_337:
        case GENERIC_338:
        case GENERIC_339:
        case GENERIC_340:
        case GENERIC_341:
        case GENERIC_342:
        case GENERIC_343:
        case GENERIC_344:
        case GENERIC_345:
        case GENERIC_346:
        case GENERIC_347:
        case GENERIC_348:
        case GENERIC_349:
        case GENERIC_350:
        case GENERIC_351:
        case GENERIC_352:
        case GENERIC_353:
        case GENERIC_354:
        case GENERIC_355:
        case GENERIC_356:
        case GENERIC_357:
        case GENERIC_358:
        case GENERIC_359:
        case GENERIC_360:
        case GENERIC_361:
        case GENERIC_362:
        case GENERIC_363:
        case GENERIC_364:
        case GENERIC_365:
        case GENERIC_366:
        case GENERIC_367:
        case GENERIC_368:
        case GENERIC_369:
        case GENERIC_370:
        case GENERIC_371:
        case GENERIC_372:
        case GENERIC_373:
        case GENERIC_374:
        case GENERIC_375:
        case GENERIC_376:
        case GENERIC_377:
        case GENERIC_378:
        case GENERIC_379:
        case GENERIC_380:
        case GENERIC_381:
        case GENERIC_382:
        case GENERIC_383:
        case GENERIC_384:
        case GENERIC_385:
        case GENERIC_386:
        case GENERIC_387:
        case GENERIC_388:
        case GENERIC_389:
        case GENERIC_390:
        case GENERIC_391:
        case GENERIC_392:
        case GENERIC_393:
        case GENERIC_394:
        case GENERIC_395:
        case GENERIC_396:
        case GENERIC_397:
        case GENERIC_398:
        case GENERIC_399:
        case GENERIC_400:
        case GENERIC_401:
        case GENERIC_402:
        case GENERIC_403:
        case GENERIC_404:
        case GENERIC_405:
        case GENERIC_406:
        case GENERIC_407:
        case GENERIC_408:
        case GENERIC_409:
        case GENERIC_410:
        case GENERIC_411:
        case GENERIC_412:
        case GENERIC_413:
        case GENERIC_414:
        case GENERIC_415:
        case GENERIC_416:
        case GENERIC_417:
        case GENERIC_418:
        case GENERIC_419:
        case GENERIC_420:
        case GENERIC_421:
        case GENERIC_422:
        case GENERIC_423:
        case GENERIC_424:
        case GENERIC_425:
        case GENERIC_426:
        case GENERIC_427:
        case GENERIC_428:
        case GENERIC_429:
        case GENERIC_430:
        case GENERIC_431:
        case GENERIC_432:
        case GENERIC_433:
        case GENERIC_434:
        case GENERIC_435:
        case GENERIC_436:
        case GENERIC_437:
        case GENERIC_438:
        case GENERIC_439:
        case GENERIC_440:
        case GENERIC_441:
        case GENERIC_442:
        case GENERIC_443:
        case GENERIC_444:
        case GENERIC_445:
        case GENERIC_446:
        case GENERIC_447:
        case GENERIC_448:
        case GENERIC_449:
        case GENERIC_450:
        case GENERIC_451:
        case GENERIC_452:
        case GENERIC_453:
        case GENERIC_454:
        case GENERIC_455:
        case GENERIC_456:
        case GENERIC_457:
        case GENERIC_458:
        case GENERIC_459:
        case GENERIC_460:
        case GENERIC_461:
        case GENERIC_462:
        case GENERIC_463:
        case GENERIC_464:
        case GENERIC_465:
        case GENERIC_466:
        case GENERIC_467:
        case GENERIC_468:
        case GENERIC_469:
        case GENERIC_470:
        case GENERIC_471:
        case GENERIC_472:
        case GENERIC_473:
        case GENERIC_474:
        case GENERIC_475:
        case GENERIC_476:
        case GENERIC_477:
        case GENERIC_478:
        case GENERIC_479:
        case GENERIC_480:
        case GENERIC_481:
        case GENERIC_482:
        case GENERIC_483:
        case GENERIC_484:
        case GENERIC_485:
        case GENERIC_486:
        case GENERIC_487:
        case GENERIC_488:
        case GENERIC_489:
        case GENERIC_490:
        case GENERIC_491:
        case GENERIC_492:
        case GENERIC_493:
        case GENERIC_494:
        case GENERIC_495:
        case GENERIC_496:
        case GENERIC_497:
        case GENERIC_498:
        case GENERIC_499:
        case GENERIC_500:
            return false;
    }
    CaretAssert(false);
    return false;
}

/**
 * Is this 'left' structure?
 * @param enumValue
 *   The enumerated type.
 * @return 
 *   true if the enumerated value represents a 'left' structure, else false.
 */
bool 
StructureEnum::isLeft(const Enum enumValue)
{
    switch (enumValue)
    {
        case ACCUMBENS_LEFT:
        case AMYGDALA_LEFT:
        case CAUDATE_LEFT:
        case CEREBELLAR_WHITE_MATTER_LEFT:
        case CEREBELLUM_LEFT:
        case CEREBRAL_WHITE_MATTER_LEFT:
        case CORTEX_LEFT:
        case DIENCEPHALON_VENTRAL_LEFT:
        case HIPPOCAMPUS_DENTATE_LEFT:
        case HIPPOCAMPUS_LEFT:
        case PALLIDUM_LEFT:
        case PUTAMEN_LEFT:
        case THALAMUS_LEFT:
            return true;
        case ALL://avoid default so smart compilers can warn when a new structure isn't added here
        case ALL_GREY_MATTER:
        case ALL_WHITE_MATTER:
        case BRAIN_STEM:
        case CEREBELLUM:
        case CORTEX:
        case INVALID:
        case OTHER:
        case OTHER_GREY_MATTER:
        case OTHER_WHITE_MATTER:
            return false;//visually separate none/both from opposite cases
        case ACCUMBENS_RIGHT:
        case AMYGDALA_RIGHT:
        case CAUDATE_RIGHT:
        case CEREBELLAR_WHITE_MATTER_RIGHT:
        case CEREBELLUM_RIGHT:
        case CEREBRAL_WHITE_MATTER_RIGHT:
        case CORTEX_RIGHT:
        case DIENCEPHALON_VENTRAL_RIGHT:
        case HIPPOCAMPUS_DENTATE_RIGHT:
        case HIPPOCAMPUS_RIGHT:
        case PALLIDUM_RIGHT:
        case PUTAMEN_RIGHT:
        case THALAMUS_RIGHT:
            return false;
        case GENERIC_1:
        case GENERIC_2:
        case GENERIC_3:
        case GENERIC_4:
        case GENERIC_5:
        case GENERIC_6:
        case GENERIC_7:
        case GENERIC_8:
        case GENERIC_9:
        case GENERIC_10:
        case GENERIC_11:
        case GENERIC_12:
        case GENERIC_13:
        case GENERIC_14:
        case GENERIC_15:
        case GENERIC_16:
        case GENERIC_17:
        case GENERIC_18:
        case GENERIC_19:
        case GENERIC_20:
        case GENERIC_21:
        case GENERIC_22:
        case GENERIC_23:
        case GENERIC_24:
        case GENERIC_25:
        case GENERIC_26:
        case GENERIC_27:
        case GENERIC_28:
        case GENERIC_29:
        case GENERIC_30:
        case GENERIC_31:
        case GENERIC_32:
        case GENERIC_33:
        case GENERIC_34:
        case GENERIC_35:
        case GENERIC_36:
        case GENERIC_37:
        case GENERIC_38:
        case GENERIC_39:
        case GENERIC_40:
        case GENERIC_41:
        case GENERIC_42:
        case GENERIC_43:
        case GENERIC_44:
        case GENERIC_45:
        case GENERIC_46:
        case GENERIC_47:
        case GENERIC_48:
        case GENERIC_49:
        case GENERIC_50:
        case GENERIC_51:
        case GENERIC_52:
        case GENERIC_53:
        case GENERIC_54:
        case GENERIC_55:
        case GENERIC_56:
        case GENERIC_57:
        case GENERIC_58:
        case GENERIC_59:
        case GENERIC_60:
        case GENERIC_61:
        case GENERIC_62:
        case GENERIC_63:
        case GENERIC_64:
        case GENERIC_65:
        case GENERIC_66:
        case GENERIC_67:
        case GENERIC_68:
        case GENERIC_69:
        case GENERIC_70:
        case GENERIC_71:
        case GENERIC_72:
        case GENERIC_73:
        case GENERIC_74:
        case GENERIC_75:
        case GENERIC_76:
        case GENERIC_77:
        case GENERIC_78:
        case GENERIC_79:
        case GENERIC_80:
        case GENERIC_81:
        case GENERIC_82:
        case GENERIC_83:
        case GENERIC_84:
        case GENERIC_85:
        case GENERIC_86:
        case GENERIC_87:
        case GENERIC_88:
        case GENERIC_89:
        case GENERIC_90:
        case GENERIC_91:
        case GENERIC_92:
        case GENERIC_93:
        case GENERIC_94:
        case GENERIC_95:
        case GENERIC_96:
        case GENERIC_97:
        case GENERIC_98:
        case GENERIC_99:
        case GENERIC_100:
        case GENERIC_101:
        case GENERIC_102:
        case GENERIC_103:
        case GENERIC_104:
        case GENERIC_105:
        case GENERIC_106:
        case GENERIC_107:
        case GENERIC_108:
        case GENERIC_109:
        case GENERIC_110:
        case GENERIC_111:
        case GENERIC_112:
        case GENERIC_113:
        case GENERIC_114:
        case GENERIC_115:
        case GENERIC_116:
        case GENERIC_117:
        case GENERIC_118:
        case GENERIC_119:
        case GENERIC_120:
        case GENERIC_121:
        case GENERIC_122:
        case GENERIC_123:
        case GENERIC_124:
        case GENERIC_125:
        case GENERIC_126:
        case GENERIC_127:
        case GENERIC_128:
        case GENERIC_129:
        case GENERIC_130:
        case GENERIC_131:
        case GENERIC_132:
        case GENERIC_133:
        case GENERIC_134:
        case GENERIC_135:
        case GENERIC_136:
        case GENERIC_137:
        case GENERIC_138:
        case GENERIC_139:
        case GENERIC_140:
        case GENERIC_141:
        case GENERIC_142:
        case GENERIC_143:
        case GENERIC_144:
        case GENERIC_145:
        case GENERIC_146:
        case GENERIC_147:
        case GENERIC_148:
        case GENERIC_149:
        case GENERIC_150:
        case GENERIC_151:
        case GENERIC_152:
        case GENERIC_153:
        case GENERIC_154:
        case GENERIC_155:
        case GENERIC_156:
        case GENERIC_157:
        case GENERIC_158:
        case GENERIC_159:
        case GENERIC_160:
        case GENERIC_161:
        case GENERIC_162:
        case GENERIC_163:
        case GENERIC_164:
        case GENERIC_165:
        case GENERIC_166:
        case GENERIC_167:
        case GENERIC_168:
        case GENERIC_169:
        case GENERIC_170:
        case GENERIC_171:
        case GENERIC_172:
        case GENERIC_173:
        case GENERIC_174:
        case GENERIC_175:
        case GENERIC_176:
        case GENERIC_177:
        case GENERIC_178:
        case GENERIC_179:
        case GENERIC_180:
        case GENERIC_181:
        case GENERIC_182:
        case GENERIC_183:
        case GENERIC_184:
        case GENERIC_185:
        case GENERIC_186:
        case GENERIC_187:
        case GENERIC_188:
        case GENERIC_189:
        case GENERIC_190:
        case GENERIC_191:
        case GENERIC_192:
        case GENERIC_193:
        case GENERIC_194:
        case GENERIC_195:
        case GENERIC_196:
        case GENERIC_197:
        case GENERIC_198:
        case GENERIC_199:
        case GENERIC_200:
        case GENERIC_201:
        case GENERIC_202:
        case GENERIC_203:
        case GENERIC_204:
        case GENERIC_205:
        case GENERIC_206:
        case GENERIC_207:
        case GENERIC_208:
        case GENERIC_209:
        case GENERIC_210:
        case GENERIC_211:
        case GENERIC_212:
        case GENERIC_213:
        case GENERIC_214:
        case GENERIC_215:
        case GENERIC_216:
        case GENERIC_217:
        case GENERIC_218:
        case GENERIC_219:
        case GENERIC_220:
        case GENERIC_221:
        case GENERIC_222:
        case GENERIC_223:
        case GENERIC_224:
        case GENERIC_225:
        case GENERIC_226:
        case GENERIC_227:
        case GENERIC_228:
        case GENERIC_229:
        case GENERIC_230:
        case GENERIC_231:
        case GENERIC_232:
        case GENERIC_233:
        case GENERIC_234:
        case GENERIC_235:
        case GENERIC_236:
        case GENERIC_237:
        case GENERIC_238:
        case GENERIC_239:
        case GENERIC_240:
        case GENERIC_241:
        case GENERIC_242:
        case GENERIC_243:
        case GENERIC_244:
        case GENERIC_245:
        case GENERIC_246:
        case GENERIC_247:
        case GENERIC_248:
        case GENERIC_249:
        case GENERIC_250:
        case GENERIC_251:
        case GENERIC_252:
        case GENERIC_253:
        case GENERIC_254:
        case GENERIC_255:
        case GENERIC_256:
        case GENERIC_257:
        case GENERIC_258:
        case GENERIC_259:
        case GENERIC_260:
        case GENERIC_261:
        case GENERIC_262:
        case GENERIC_263:
        case GENERIC_264:
        case GENERIC_265:
        case GENERIC_266:
        case GENERIC_267:
        case GENERIC_268:
        case GENERIC_269:
        case GENERIC_270:
        case GENERIC_271:
        case GENERIC_272:
        case GENERIC_273:
        case GENERIC_274:
        case GENERIC_275:
        case GENERIC_276:
        case GENERIC_277:
        case GENERIC_278:
        case GENERIC_279:
        case GENERIC_280:
        case GENERIC_281:
        case GENERIC_282:
        case GENERIC_283:
        case GENERIC_284:
        case GENERIC_285:
        case GENERIC_286:
        case GENERIC_287:
        case GENERIC_288:
        case GENERIC_289:
        case GENERIC_290:
        case GENERIC_291:
        case GENERIC_292:
        case GENERIC_293:
        case GENERIC_294:
        case GENERIC_295:
        case GENERIC_296:
        case GENERIC_297:
        case GENERIC_298:
        case GENERIC_299:
        case GENERIC_300:
        case GENERIC_301:
        case GENERIC_302:
        case GENERIC_303:
        case GENERIC_304:
        case GENERIC_305:
        case GENERIC_306:
        case GENERIC_307:
        case GENERIC_308:
        case GENERIC_309:
        case GENERIC_310:
        case GENERIC_311:
        case GENERIC_312:
        case GENERIC_313:
        case GENERIC_314:
        case GENERIC_315:
        case GENERIC_316:
        case GENERIC_317:
        case GENERIC_318:
        case GENERIC_319:
        case GENERIC_320:
        case GENERIC_321:
        case GENERIC_322:
        case GENERIC_323:
        case GENERIC_324:
        case GENERIC_325:
        case GENERIC_326:
        case GENERIC_327:
        case GENERIC_328:
        case GENERIC_329:
        case GENERIC_330:
        case GENERIC_331:
        case GENERIC_332:
        case GENERIC_333:
        case GENERIC_334:
        case GENERIC_335:
        case GENERIC_336:
        case GENERIC_337:
        case GENERIC_338:
        case GENERIC_339:
        case GENERIC_340:
        case GENERIC_341:
        case GENERIC_342:
        case GENERIC_343:
        case GENERIC_344:
        case GENERIC_345:
        case GENERIC_346:
        case GENERIC_347:
        case GENERIC_348:
        case GENERIC_349:
        case GENERIC_350:
        case GENERIC_351:
        case GENERIC_352:
        case GENERIC_353:
        case GENERIC_354:
        case GENERIC_355:
        case GENERIC_356:
        case GENERIC_357:
        case GENERIC_358:
        case GENERIC_359:
        case GENERIC_360:
        case GENERIC_361:
        case GENERIC_362:
        case GENERIC_363:
        case GENERIC_364:
        case GENERIC_365:
        case GENERIC_366:
        case GENERIC_367:
        case GENERIC_368:
        case GENERIC_369:
        case GENERIC_370:
        case GENERIC_371:
        case GENERIC_372:
        case GENERIC_373:
        case GENERIC_374:
        case GENERIC_375:
        case GENERIC_376:
        case GENERIC_377:
        case GENERIC_378:
        case GENERIC_379:
        case GENERIC_380:
        case GENERIC_381:
        case GENERIC_382:
        case GENERIC_383:
        case GENERIC_384:
        case GENERIC_385:
        case GENERIC_386:
        case GENERIC_387:
        case GENERIC_388:
        case GENERIC_389:
        case GENERIC_390:
        case GENERIC_391:
        case GENERIC_392:
        case GENERIC_393:
        case GENERIC_394:
        case GENERIC_395:
        case GENERIC_396:
        case GENERIC_397:
        case GENERIC_398:
        case GENERIC_399:
        case GENERIC_400:
        case GENERIC_401:
        case GENERIC_402:
        case GENERIC_403:
        case GENERIC_404:
        case GENERIC_405:
        case GENERIC_406:
        case GENERIC_407:
        case GENERIC_408:
        case GENERIC_409:
        case GENERIC_410:
        case GENERIC_411:
        case GENERIC_412:
        case GENERIC_413:
        case GENERIC_414:
        case GENERIC_415:
        case GENERIC_416:
        case GENERIC_417:
        case GENERIC_418:
        case GENERIC_419:
        case GENERIC_420:
        case GENERIC_421:
        case GENERIC_422:
        case GENERIC_423:
        case GENERIC_424:
        case GENERIC_425:
        case GENERIC_426:
        case GENERIC_427:
        case GENERIC_428:
        case GENERIC_429:
        case GENERIC_430:
        case GENERIC_431:
        case GENERIC_432:
        case GENERIC_433:
        case GENERIC_434:
        case GENERIC_435:
        case GENERIC_436:
        case GENERIC_437:
        case GENERIC_438:
        case GENERIC_439:
        case GENERIC_440:
        case GENERIC_441:
        case GENERIC_442:
        case GENERIC_443:
        case GENERIC_444:
        case GENERIC_445:
        case GENERIC_446:
        case GENERIC_447:
        case GENERIC_448:
        case GENERIC_449:
        case GENERIC_450:
        case GENERIC_451:
        case GENERIC_452:
        case GENERIC_453:
        case GENERIC_454:
        case GENERIC_455:
        case GENERIC_456:
        case GENERIC_457:
        case GENERIC_458:
        case GENERIC_459:
        case GENERIC_460:
        case GENERIC_461:
        case GENERIC_462:
        case GENERIC_463:
        case GENERIC_464:
        case GENERIC_465:
        case GENERIC_466:
        case GENERIC_467:
        case GENERIC_468:
        case GENERIC_469:
        case GENERIC_470:
        case GENERIC_471:
        case GENERIC_472:
        case GENERIC_473:
        case GENERIC_474:
        case GENERIC_475:
        case GENERIC_476:
        case GENERIC_477:
        case GENERIC_478:
        case GENERIC_479:
        case GENERIC_480:
        case GENERIC_481:
        case GENERIC_482:
        case GENERIC_483:
        case GENERIC_484:
        case GENERIC_485:
        case GENERIC_486:
        case GENERIC_487:
        case GENERIC_488:
        case GENERIC_489:
        case GENERIC_490:
        case GENERIC_491:
        case GENERIC_492:
        case GENERIC_493:
        case GENERIC_494:
        case GENERIC_495:
        case GENERIC_496:
        case GENERIC_497:
        case GENERIC_498:
        case GENERIC_499:
        case GENERIC_500:
            return false;
    }
    CaretAssert(false);
    return false;
}

/**
 * @return True if the enumValue is any of the generic enum values.
 * @param enumValue
 *    The enumerated value
 */
bool
StructureEnum::isGeneric(const Enum enumValue)
{
    /*
     * Previously this did a linear search for the name and compared strings.
     * It is called for each surface each time the ALL view is drawn and for
     * each structure when creating the whole brain overlays.
     * The generic structures were added in order at the end of the enum.
     */
    static_assert((GENERIC_500 - GENERIC_1) == 499,
                  "GENERIC_1 to GENERIC_500 must be contiguous for isGeneric()");
    return ((enumValue >= GENERIC_1)
            && (enumValue <= GENERIC_500));
}


/**
 * Is this a 'single' structure?  The structure must be a valid type.
 *
 * @param enumValue
 *   The enumerated type.
 * @return
 *   true if the enumerated value represents a 'single' structure, else false.
 */
bool
StructureEnum::isSingleStructure(const Enum enumValue)
{
    bool singleStructureFlag = true;
    
    switch (enumValue) {
        case ACCUMBENS_LEFT:
            break;
        case ACCUMBENS_RIGHT:
            break;
        case ALL:
            singleStructureFlag = false;
            break;
        case ALL_GREY_MATTER:
            singleStructureFlag = false;
            break;
        case ALL_WHITE_MATTER:
            singleStructureFlag = false;
            break;
        case AMYGDALA_LEFT:
            break;
        case AMYGDALA_RIGHT:
            break;
        case BRAIN_STEM:
            break;
        case CAUDATE_LEFT:
            break;
        case CAUDATE_RIGHT:
            break;
        case CEREBELLAR_WHITE_MATTER_LEFT:
            break;
        case CEREBELLAR_WHITE_MATTER_RIGHT:
            break;
        case CEREBELLUM:
            break;
        case CEREBELLUM_LEFT:
            break;
        case CEREBELLUM_RIGHT:
            break;
        case CEREBRAL_WHITE_MATTER_LEFT:
            break;
        case CEREBRAL_WHITE_MATTER_RIGHT:
            break;
        case CORTEX:
            break;
        case CORTEX_LEFT:
            break;
        case CORTEX_RIGHT:
            break;
        case DIENCEPHALON_VENTRAL_LEFT:
            break;
        case DIENCEPHALON_VENTRAL_RIGHT:
            break;
        case HIPPOCAMPUS_DENTATE_LEFT:
            break;
        case HIPPOCAMPUS_DENTATE_RIGHT:
            break;
        case HIPPOCAMPUS_LEFT:
            break;
        case HIPPOCAMPUS_RIGHT:
            break;
        case INVALID:
            singleStructureFlag = false;
            break;
        case PALLIDUM_LEFT:
            break;
        case PALLIDUM_RIGHT:
            break;
        case OTHER:
            singleStructureFlag = false;
            break;
        case OTHER_GREY_MATTER:
            singleStructureFlag = false;
            break;
        case OTHER_WHITE_MATTER:
            singleStructureFlag = false;
            break;
        case PUTAMEN_LEFT:
            break;
        case PUTAMEN_RIGHT:
            break;
        case THALAMUS_LEFT:
            break;
        case THALAMUS_RIGHT:
            break;
        case GENERIC_1:
            break;
        case GENERIC_2:
            break;
        case GENERIC_3:
            break;
        case GENERIC_4:
            break;
        case GENERIC_5:
            break;
        case GENERIC_6:
            break;
        case GENERIC_7:
            break;
        case GENERIC_8:
            break;
        case GENERIC_9:
            break;
        case GENERIC_10:
            break;
        case GENERIC_11:
            break;
        case GENERIC_12:
            break;
        case GENERIC_13:
            break;
        case GENERIC_14:
            break;
        case GENERIC_15:
            break;
        case GENERIC_16:
            break;
        case GENERIC_17:
            break;
        case GENERIC_18:
            break;
        case GENERIC_19:
            break;
        case GENERIC_20:
            break;
        case GENERIC_21:
            break;
        case GENERIC_22:
            break;
        case GENERIC_23:
            break;
        case GENERIC_24:
            break;
        case GENERIC_25:
            break;
        case GENERIC_26:
            break;
        case GENERIC_27:
            break;
        case GENERIC_28:
            break;
        case GENERIC_29:
            break;
        case GENERIC_30:
            break;
        case GENERIC_31:
            break;
        case GENERIC_32:
            break;
        case GENERIC_33:
            break;
        case GENERIC_34:
            break;
        case GENERIC_35:
            break;
        case GENERIC_36:
            break;
        case GENERIC_37:
            break;
        case GENERIC_38:
            break;
        case GENERIC_39:
            break;
        case GENERIC_40:
            break;
        case GENERIC_41:
            break;
        case GENERIC_42:
            break;
        case GENERIC_43:
            break;
        case GENERIC_44:
            break;
        case GENERIC_45:
            break;
        case GENERIC_46:
            break;
        case GENERIC_47:
            break;
        case GENERIC_48:
            break;
        case GENERIC_49:
            break;
        case GENERIC_50:
            break;
        case GENERIC_51:
            break;
        case GENERIC_52:
            break;
        case GENERIC_53:
            break;
        case GENERIC_54:
            break;
        case GENERIC_55:
            break;
        case GENERIC_56:
            break;
        case GENERIC_57:
            break;
        case GENERIC_58:
            break;
        case GENERIC_59:
            break;
        case GENERIC_60:
            break;
        case GENERIC_61:
            break;
        case GENERIC_62:
            break;
        case GENERIC_63:
            break;
        case GENERIC_64:
            break;
        case GENERIC_65:
            break;
        case GENERIC_66:
            break;
        case GENERIC_67:
            break;
        case GENERIC_68:
            break;
        case GENERIC_69:
            break;
        case GENERIC_70:
            break;
        case GENERIC_71:
            break;
        case GENERIC_72:
            break;
        case GENERIC_73:
            break;
        case GENERIC_74:
            break;
        case GENERIC_75:
            break;
        case GENERIC_76:
            break;
        case GENERIC_77:
            break;
        case GENERIC_78:
            break;
        case GENERIC_79:
            break;
        case GENERIC_80:
            break;
        case GENERIC_81:
            break;
        case GENERIC_82:
            break;
        case GENERIC_83:
            break;
        case GENERIC_84:
            break;
        case GENERIC_85:
            break;
        case GENERIC_86:
            break;
        case GENERIC_87:
            break;
        case GENERIC_88:
            break;
        case GENERIC_89:
            break;
        case GENERIC_90:
            break;
        case GENERIC_91:
            break;
        case GENERIC_92:
            break;
        case GENERIC_93:
            break;
        case GENERIC_94:
            break;
        case GENERIC_95:
            break;
        case GENERIC_96:
            break;
        case GENERIC_97:
            break;
        case GENERIC_98:
            break;
        case GENERIC_99:
            break;
        case GENERIC_100:
            break;
        case GENERIC_101:
            break;
        case GENERIC_102:
            break;
        case GENERIC_103:
            break;
        case GENERIC_104:
            break;
        case GENERIC_105:
            break;
        case GENERIC_106:
            break;
        case GENERIC_107:
            break;
        case GENERIC_108:
            break;
        case GENERIC_109:
            break;
        case GENERIC_110:
            break;
        case GENERIC_111:
            break;
        case GENERIC_112:
            break;
        case GENERIC_113:
            break;
        case GENERIC_114:
            break;
        case GENERIC_115:
            break;
        case GENERIC_116:
            break;
        case GENERIC_117:
            break;
        case GENERIC_118:
            break;
        case GENERIC_119:
            break;
        case GENERIC_120:
            break;
        case GENERIC_121:
            break;
        case GENERIC_122:
            break;
        case GENERIC_123:
            break;
        case GENERIC_124:
            break;
        case GENERIC_125:
            break;
        case GENERIC_126:
            break;
        case GENERIC_127:
            break;
        case GENERIC_128:
            break;
        case GENERIC_129:
            break;
        case GENERIC_130:
            break;
        case GENERIC_131:
            break;
        case GENERIC_132:
            break;
        case GENERIC_133:
            break;
        case GENERIC_134:
            break;
        case GENERIC_135:
            break;
        case GENERIC_136:
            break;
        case GENERIC_137:
            break;
        case GENERIC_138:
            break;
        case GENERIC_139:
            break;
        case GENERIC_140:
            break;
        case GENERIC_141:
            break;
        case GENERIC_142:
            break;
        case GENERIC_143:
            break;
        case GENERIC_144:
            break;
        case GENERIC_145:
            break;
        case GENERIC_146:
            break;
        case GENERIC_147:
            break;
        case GENERIC_148:
            break;
        case GENERIC_149:
            break;
        case GENERIC_150:
            break;
        case GENERIC_151:
            break;
        case GENERIC_152:
            break;
        case GENERIC_153:
            break;
        case GENERIC_154:
            break;
        case GENERIC_155:
            break;
        case GENERIC_156:
            break;
        case GENERIC_157:
            break;
        case GENERIC_158:
            break;
        case GENERIC_159:
            break;
        case GENERIC_160:
            break;
        case GENERIC_161:
            break;
        case GENERIC_162:
            break;
        case GENERIC_163:
            break;
        case GENERIC_164:
            break;
        case GENERIC_165:
            break;
        case GENERIC_166:
            break;
        case GENERIC_167:
            break;
        case GENERIC_168:
            break;
        case GENERIC_169:
            break;
        case GENERIC_170:
            break;
        case GENERIC_171:
            break;
        case GENERIC_172:
            break;
        case GENERIC_173:
            break;
        case GENERIC_174:
            break;
        case GENERIC_175:
            break;
        case GENERIC_176:
            break;
        case GENERIC_177:
            break;
        case GENERIC_178:
            break;
        case GENERIC_179:
            break;
        case GENERIC_180:
            break;
        case GENERIC_181:
            break;
        case GENERIC_182:
            break;
        case GENERIC_183:
            break;
        case GENERIC_184:
            break;
        case GENERIC_185:
            break;
        case GENERIC_186:
            break;
        case GENERIC_187:
            break;
        case GENERIC_188:
            break;
        case GENERIC_189:
            break;
        case GENERIC_190:
            break;
        case GENERIC_191:
            break;
        case GENERIC_192:
            break;
        case GENERIC_193:
            break;
        case GENERIC_194:
            break;
        case GENERIC_195:
            break;
        case GENERIC_196:
            break;
        case GENERIC_197:
            break;
        case GENERIC_198:
            break;
        case GENERIC_199:
            break;
        case GENERIC_200:
            break;
        case GENERIC_201:
            break;
        case GENERIC_202:
            break;
        case GENERIC_203:
            break;
        case GENERIC_204:
            break;
        case GENERIC_205:
            break;
        case GENERIC_206:
            break;
        case GENERIC_207:
            break;
        case GENERIC_208:
            break;
        case GENERIC_209:
            break;
        case GENERIC_210:
            break;
        case GENERIC_211:
            break;
        case GENERIC_212:
            break;
        case GENERIC_213:
            break;
        case GENERIC_214:
            break;
        case GENERIC_215:
            break;
        case GENERIC_216:
            break;
        case GENERIC_217:
            break;
        case GENERIC_218:
            break;
        case GENERIC_219:
            break;
        case GENERIC_220:
            break;
        case GENERIC_221:
            break;
        case GENERIC_222:
            break;
        case GENERIC_223:
            break;
        case GENERIC_224:
            break;
        case GENERIC_225:
            break;
        case GENERIC_226:
            break;
        case GENERIC_227:
            break;
        case GENERIC_228:
            break;
        case GENERIC_229:
            break;
        case GENERIC_230:
            break;
        case GENERIC_231:
            break;
        case GENERIC_232:
            break;
        case GENERIC_233:
            break;
        case GENERIC_234:
            break;
        case GENERIC_235:
            break;
        case GENERIC_236:
            break;
        case GENERIC_237:
            break;
        case GENERIC_238:
            break;
        case GENERIC_239:
            break;
        case GENERIC_240:
            break;
        case GENERIC_241:
            break;
        case GENERIC_242:
            break;
        case GENERIC_243:
            break;
        case GENERIC_244:
            break;
        case GENERIC_245:
            break;
        case GENERIC_246:
            break;
        case GENERIC_247:
            break;
        case GENERIC_248:
            break;
        case GENERIC_249:
            break;
        case GENERIC_250:
            break;
        case GENERIC_251:
            break;
        case GENERIC_252:
            break;
        case GENERIC_253:
            break;
        case GENERIC_254:
            break;
        case GENERIC_255:
            break;
        case GENERIC_256:
            break;
        case GENERIC_257:
            break;
        case GENERIC_258:
            break;
        case GENERIC_259:
            break;
        case GENERIC_260:
            break;
        case GENERIC_261:
            break;
        case GENERIC_262:
            break;
        case GENERIC_263:
            break;
        case GENERIC_264:
            break;
        case GENERIC_265:
            break;
        case GENERIC_266:
            break;
        case GENERIC_267:
            break;
        case GENERIC_268:
            break;
        case GENERIC_269:
            break;
        case GENERIC_270:
            break;
        case GENERIC_271:
            break;
        case GENERIC_272:
            break;
        case GENERIC_273:
            break;
        case GENERIC_274:
            break;
        case GENERIC_275:
            break;
        case GENERIC_276:
            break;
        case GENERIC_277:
            break;
        case GENERIC_278:
            break;
        case GENERIC_279:
            break;
        case GENERIC_280:
            break;
        case GENERIC_281:
            break;
        case GENERIC_282:
            break;
        case GENERIC_283:
            break;
        case GENERIC_284:
            break;
        case GENERIC_285:
            break;
        case GENERIC_286:
            break;
        case GENERIC_287:
            break;
        case GENERIC_288:
            break;
        case GENERIC_289:
            break;
        case GENERIC_290:
            break;
        case GENERIC_291:
            break;
        case GENERIC_292:
            break;
        case GENERIC_293:
            break;
        case GENERIC_294:
            break;
        case GENERIC_295:
            break;
        case GENERIC_296:
            break;
        case GENERIC_297:
            break;
        case GENERIC_298:
            break;
        case GENERIC_299:
            break;
        case GENERIC_300:
            break;
        case GENERIC_301:
            break;
        case GENERIC_302:
            break;
        case GENERIC_303:
            break;
        case GENERIC_304:
            break;
        case GENERIC_305:
            break;
        case GENERIC_306:
            break;
        case GENERIC_307:
            break;
        case GENERIC_308:
            break;
        case GENERIC_309:
            break;
        case GENERIC_310:
            break;
        case GENERIC_311:
            break;
        case GENERIC_312:
            break;
        case GENERIC_313:
            break;
        case GENERIC_314:
            break;
        case GENERIC_315:
            break;
        case GENERIC_316:
            break;
        case GENERIC_317:
            break;
        case GENERIC_318:
            break;
        case GENERIC_319:
            break;
        case GENERIC_320:
            break;
        case GENERIC_321:
            break;
        case GENERIC_322:
            break;
        case GENERIC_323:
            break;
        case GENERIC_324:
            break;
        case GENERIC_325:
            break;
        case GENERIC_326:
            break;
        case GENERIC_327:
            break;
        case GENERIC_328:
            break;
        case GENERIC_329:
            break;
        case GENERIC_330:
            break;
        case GENERIC_331:
            break;
        case GENERIC_332:
            break;
        case GENERIC_333:
            break;
        case GENERIC_334:
            break;
        case GENERIC_335:
            break;
        case GENERIC_336:
            break;
        case GENERIC_337:
            break;
        case GENERIC_338:
            break;
        case GENERIC_339:
            break;
        case GENERIC_340:
            break;
        case GENERIC_341:
            break;
        case GENERIC_342:
            break;
        case GENERIC_343:
            break;
        case GENERIC_344:
            break;
        case GENERIC_345:
            break;
        case GENERIC_346:
            break;
        case GENERIC_347:
            break;
        case GENERIC_348:
            break;
        case GENERIC_349:
            break;
        case GENERIC_350:
            break;
        case GENERIC_351:
            break;
        case GENERIC_352:
            break;
        case GENERIC_353:
            break;
        case GENERIC_354:
            break;
        case GENERIC_355:
            break;
        case GENERIC_356:
            break;
        case GENERIC_357:
            break;
        case GENERIC_358:
            break;
        case GENERIC_359:
            break;
        case GENERIC_360:
            break;
        case GENERIC_361:
            break;
        case GENERIC_362:
            break;
        case GENERIC_363:
            break;
        case GENERIC_364:
            break;
        case GENERIC_365:
            break;
        case GENERIC_366:
            break;
        case GENERIC_367:
            break;
        case GENERIC_368:
            break;
        case GENERIC_369:
            break;
        case GENERIC_370:
            break;
        case GENERIC_371:
            break;
        case GENERIC_372:
            break;
        case GENERIC_373:
            break;
        case GENERIC_374:
            break;
        case GENERIC_375:
            break;
        case GENERIC_376:
            break;
        case GENERIC_377:
            break;
        case GENERIC_378:
            break;
        case GENERIC_379:
            break;
        case GENERIC_380:
            break;
        case GENERIC_381:
            break;
        case GENERIC_382:
            break;
        case GENERIC_383:
            break;
        case GENERIC_384:
            break;
        case GENERIC_385:
            break;
        case GENERIC_386:
            break;
        case GENERIC_387:
            break;
        case GENERIC_388:
            break;
        case GENERIC_389:
            break;
        case GENERIC_390:
            break;
        case GENERIC_391:
            break;
        case GENERIC_392:
            break;
        case GENERIC_393:
            break;
        case GENERIC_394:
            break;
        case GENERIC_395:
            break;
        case GENERIC_396:
            break;
        case GENERIC_397:
            break;
        case GENERIC_398:
            break;
        case GENERIC_399:
            break;
        case GENERIC_400:
            break;
        case GENERIC_401:
            break;
        case GENERIC_402:
            break;
        case GENERIC_403:
            break;
        case GENERIC_404:
            break;
        case GENERIC_405:
            break;
        case GENERIC_406:
            break;
        case GENERIC_407:
            break;
        case GENERIC_408:
            break;
        case GENERIC_409:
            break;
        case GENERIC_410:
            break;
        case GENERIC_411:
            break;
        case GENERIC_412:
            break;
        case GENERIC_413:
            break;
        case GENERIC_414:
            break;
        case GENERIC_415:
            break;
        case GENERIC_416:
            break;
        case GENERIC_417:
            break;
        case GENERIC_418:
            break;
        case GENERIC_419:
            break;
        case GENERIC_420:
            break;
        case GENERIC_421:
            break;
        case GENERIC_422:
            break;
        case GENERIC_423:
            break;
        case GENERIC_424:
            break;
        case GENERIC_425:
            break;
        case GENERIC_426:
            break;
        case GENERIC_427:
            break;
        case GENERIC_428:
            break;
        case GENERIC_429:
            break;
        case GENERIC_430:
            break;
        case GENERIC_431:
            break;
        case GENERIC_432:
            break;
        case GENERIC_433:
            break;
        case GENERIC_434:
            break;
        case GENERIC_435:
            break;
        case GENERIC_436:
            break;
        case GENERIC_437:
            break;
        case GENERIC_438:
            break;
        case GENERIC_439:
            break;
        case GENERIC_440:
            break;
        case GENERIC_441:
            break;
        case GENERIC_442:
            break;
        case GENERIC_443:
            break;
        case GENERIC_444:
            break;
        case GENERIC_445:
            break;
        case GENERIC_446:
            break;
        case GENERIC_447:
            break;
        case GENERIC_448:
            break;
        case GENERIC_449:
            break;
        case GENERIC_450:
            break;
        case GENERIC_451:
            break;
        case GENERIC_452:
            break;
        case GENERIC_453:
            break;
        case GENERIC_454:
            break;
        case GENERIC_455:
            break;
        case GENERIC_456:
            break;
        case GENERIC_457:
            break;
        case GENERIC_458:
            break;
        case GENERIC_459:
            break;
        case GENERIC_460:
            break;
        case GENERIC_461:
            break;
        case GENERIC_462:
            break;
        case GENERIC_463:
            break;
        case GENERIC_464:
            break;
        case GENERIC_465:
            break;
        case GENERIC_466:
            break;
        case GENERIC_467:
            break;
        case GENERIC_468:
            break;
        case GENERIC_469:
            break;
        case GENERIC_470:
            break;
        case GENERIC_471:
            break;
        case GENERIC_472:
            break;
        case GENERIC_473:
            break;
        case GENERIC_474:
            break;
        case GENERIC_475:
            break;
        case GENERIC_476:
            break;
        case GENERIC_477:
            break;
        case GENERIC_478:
            break;
        case GENERIC_479:
            break;
        case GENERIC_480:
            break;
        case GENERIC_481:
            break;
        case GENERIC_482:
            break;
        case GENERIC_483:
            break;
        case GENERIC_484:
            break;
        case GENERIC_485:
            break;
        case GENERIC_486:
            break;
        case GENERIC_487:
            break;
        case GENERIC_488:
            break;
        case GENERIC_489:
            break;
        case GENERIC_490:
            break;
        case GENERIC_491:
            break;
        case GENERIC_492:
            break;
        case GENERIC_493:
            break;
        case GENERIC_494:
            break;
        case GENERIC_495:
            break;
        case GENERIC_496:
            break;
        case GENERIC_497:
            break;
        case GENERIC_498:
            break;
        case GENERIC_499:
            break;
        case GENERIC_500:
            break;
    }
    
    return singleStructureFlag;
}


/**
 * Are the two structure's cortices and contralateral (is one CortexLeft
 * and one CortexRight)?
 *
 * @param enumValueA
 *    First structure enumerated type.
 * @param enumValueB
 *    Second structure enumerated type.
 * @return
 *    True if one is CORTEX_LEFT and one is CORTEX_LEFT.
 */
bool 
StructureEnum::isCortexContralateral(const Enum enumValueA,
                               const Enum enumValueB)
{
    if ((enumValueA == CORTEX_LEFT)
        && (enumValueB == CORTEX_RIGHT)) {
        return true;
    }
    if ((enumValueA == CORTEX_RIGHT)
        && (enumValueB == CORTEX_LEFT)) {
        return true;
    }
    
    return false;
}

/**
 * For the given structure return its contralateral structure.
 * Thats is, if this is a left/right structure return its
 * corresponding structure from the other side.
 * 
 * @param enumValue
 *    Structure for which contralateral structure is desired.
 * @return The contralateral structure or NULL if it does
 *    not have a contralateral structure.
 */
StructureEnum::Enum 
StructureEnum::getContralateralStructure(const Enum enumValue)
{
    StructureEnum::Enum contralateralStructure = INVALID;

    switch (enumValue) {
        case ACCUMBENS_LEFT:
            contralateralStructure = ACCUMBENS_RIGHT;
            break;
        case ACCUMBENS_RIGHT:
            contralateralStructure = ACCUMBENS_LEFT;
            break;
        case ALL:
            contralateralStructure = INVALID;
            break;
        case ALL_GREY_MATTER:
            break;
        case ALL_WHITE_MATTER:
            break;
        case AMYGDALA_LEFT:
            contralateralStructure = AMYGDALA_RIGHT;
            break;
        case AMYGDALA_RIGHT:
            contralateralStructure = AMYGDALA_LEFT;
            break;
        case BRAIN_STEM:
            contralateralStructure = INVALID;
            break;
        case CAUDATE_LEFT:
            contralateralStructure = CAUDATE_RIGHT;
            break;
        case CAUDATE_RIGHT:
            contralateralStructure = CAUDATE_LEFT;
            break;
        case CEREBELLAR_WHITE_MATTER_LEFT:
            contralateralStructure= CEREBELLAR_WHITE_MATTER_RIGHT;
            break;
        case CEREBELLAR_WHITE_MATTER_RIGHT:
            contralateralStructure = CEREBELLAR_WHITE_MATTER_LEFT;
            break;
        case CEREBELLUM:
            contralateralStructure = INVALID;
            break;
        case CEREBELLUM_LEFT:
            contralateralStructure = CEREBELLUM_RIGHT;
            break;
        case CEREBELLUM_RIGHT:
            contralateralStructure = CEREBELLUM_LEFT;
            break;
        case CEREBRAL_WHITE_MATTER_LEFT:
            contralateralStructure = CEREBELLAR_WHITE_MATTER_RIGHT;
            break;
        case CEREBRAL_WHITE_MATTER_RIGHT:
            contralateralStructure = CEREBELLAR_WHITE_MATTER_LEFT;
            break;
        case CORTEX:
            break;
        case CORTEX_LEFT:
            contralateralStructure = CORTEX_RIGHT;
            break;
        case CORTEX_RIGHT:
            contralateralStructure = CORTEX_LEFT;
            break;
        case DIENCEPHALON_VENTRAL_LEFT:
            contralateralStructure = DIENCEPHALON_VENTRAL_RIGHT;
            break;
        case DIENCEPHALON_VENTRAL_RIGHT:
            contralateralStructure = DIENCEPHALON_VENTRAL_LEFT;
            break;
        case HIPPOCAMPUS_DENTATE_LEFT:
            contralateralStructure = HIPPOCAMPUS_DENTATE_RIGHT;
            break;
        case HIPPOCAMPUS_DENTATE_RIGHT:
            contralateralStructure = HIPPOCAMPUS_DENTATE_LEFT;
            break;
        case HIPPOCAMPUS_LEFT:
            contralateralStructure = HIPPOCAMPUS_RIGHT;
            break;
        case HIPPOCAMPUS_RIGHT:
            contralateralStructure = HIPPOCAMPUS_LEFT;
            break;
        case INVALID:
            contralateralStructure = INVALID;
            break;
        case PALLIDUM_LEFT:
            contralateralStructure = PALLIDUM_RIGHT;
            break;
        case PALLIDUM_RIGHT:
            contralateralStructure = PALLIDUM_LEFT;
            break;
        case OTHER:
            contralateralStructure = INVALID;
            break;
        case OTHER_GREY_MATTER:
            break;
        case OTHER_WHITE_MATTER:
            break;
        case PUTAMEN_LEFT:
            contralateralStructure = PUTAMEN_RIGHT;
            break;
        case PUTAMEN_RIGHT:
            contralateralStructure = PUTAMEN_LEFT;
            break;
        case THALAMUS_LEFT:
            contralateralStructure = THALAMUS_RIGHT;
            break;
        case THALAMUS_RIGHT:
            contralateralStructure = THALAMUS_LEFT;
            break;
        case GENERIC_1:
            break;
        case GENERIC_2:
            break;
        case GENERIC_3:
            break;
        case GENERIC_4:
            break;
        case GENERIC_5:
            break;
        case GENERIC_6:
            break;
        case GENERIC_7:
            break;
        case GENERIC_8:
            break;
        case GENERIC_9:
            break;
        case GENERIC_10:
            break;
        case GENERIC_11:
            break;
        case GENERIC_12:
            break;
        case GENERIC_13:
            break;
        case GENERIC_14:
            break;
        case GENERIC_15:
            break;
        case GENERIC_16:
            break;
        case GENERIC_17:
            break;
        case GENERIC_18:
            break;
        case GENERIC_19:
            break;
        case GENERIC_20:
            break;
        case GENERIC_21:
            break;
        case GENERIC_22:
            break;
        case GENERIC_23:
            break;
        case GENERIC_24:
            break;
        case GENERIC_25:
            break;
        case GENERIC_26:
            break;
        case GENERIC_27:
            break;
        case GENERIC_28:
            break;
        case GENERIC_29:
            break;
        case GENERIC_30:
            break;
        case GENERIC_31:
            break;
        case GENERIC_32:
            break;
        case GENERIC_33:
            break;
        case GENERIC_34:
            break;
        case GENERIC_35:
            break;
        case GENERIC_36:
            break;
        case GENERIC_37:
            break;
        case GENERIC_38:
            break;
        case GENERIC_39:
            break;
        case GENERIC_40:
            break;
        case GENERIC_41:
            break;
        case GENERIC_42:
            break;
        case GENERIC_43:
            break;
        case GENERIC_44:
            break;
        case GENERIC_45:
            break;
        case GENERIC_46:
            break;
        case GENERIC_47:
            break;
        case GENERIC_48:
            break;
        case GENERIC_49:
            break;
        case GENERIC_50:
            break;
        case GENERIC_51:
            break;
        case GENERIC_52:
            break;
        case GENERIC_53:
            break;
        case GENERIC_54:
            break;
        case GENERIC_55:
            break;
        case GENERIC_56:
            break;
        case GENERIC_57:
            break;
        case GENERIC_58:
            break;
        case GENERIC_59:
            break;
        case GENERIC_60:
            break;
        case GENERIC_61:
            break;
        case GENERIC_62:
            break;
        case GENERIC_63:
            break;
        case GENERIC_64:
            break;
        case GENERIC_65:
            break;
        case GENERIC_66:
            break;
        case GENERIC_67:
            break;
        case GENERIC_68:
            break;
        case GENERIC_69:
            break;
        case GENERIC_70:
            break;
        case GENERIC_71:
            break;
        case GENERIC_72:
            break;
        case GENERIC_73:
            break;
        case GENERIC_74:
            break;
        case GENERIC_75:
            break;
        case GENERIC_76:
            break;
        case GENERIC_77:
            break;
        case GENERIC_78:
            break;
        case GENERIC_79:
            break;
        case GENERIC_80:
            break;
        case GENERIC_81:
            break;
        case GENERIC_82:
            break;
        case GENERIC_83:
            break;
        case GENERIC_84:
            break;
        case GENERIC_85:
            break;
        case GENERIC_86:
            break;
        case GENERIC_87:
            break;
        case GENERIC_88:
            break;
        case GENERIC_89:
            break;
        case GENERIC_90:
            break;
        case GENERIC_91:
            break;
        case GENERIC_92:
            break;
        case GENERIC_93:
            break;
        case GENERIC_94:
            break;
        case GENERIC_95:
            break;
        case GENERIC_96:
            break;
        case GENERIC_97:
            break;
        case GENERIC_98:
            break;
        case GENERIC_99:
            break;
        case GENERIC_100:
            break;
        case GENERIC_101:
            break;
        case GENERIC_102:
            break;
        case GENERIC_103:
            break;
        case GENERIC_104:
            break;
        case GENERIC_105:
            break;
        case GENERIC_106:
            break;
        case GENERIC_107:
            break;
        case GENERIC_108:
            break;
        case GENERIC_109:
            break;
        case GENERIC_110:
            break;
        case GENERIC_111:
            break;
        case GENERIC_112:
            break;
        case GENERIC_113:
            break;
        case GENERIC_114:
            break;
        case GENERIC_115:
            break;
        case GENERIC_116:
            break;
        case GENERIC_117:
            break;
        case GENERIC_118:
            break;
        case GENERIC_119:
            break;
        case GENERIC_120:
            break;
        case GENERIC_121:
            break;
        case GENERIC_122:
            break;
        case GENERIC_123:
            break;
        case GENERIC_124:
            break;
        case GENERIC_125:
            break;
        case GENERIC_126:
            break;
        case GENERIC_127:
            break;
        case GENERIC_128:
            break;
        case GENERIC_129:
            break;
        case GENERIC_130:
            break;
        case GENERIC_131:
            break;
        case GENERIC_132:
            break;
        case GENERIC_133:
            break;
        case GENERIC_134:
            break;
        case GENERIC_135:
            break;
        case GENERIC_136:
            break;
        case GENERIC_137:
            break;
        case GENERIC_138:
            break;
        case GENERIC_139:
            break;
        case GENERIC_140:
            break;
        case GENERIC_141:
            break;
        case GENERIC_142:
            break;
        case GENERIC_143:
            break;
        case GENERIC_144:
            break;
        case GENERIC_145:
            break;
        case GENERIC_146:
            break;
        case GENERIC_147:
            break;
        case GENERIC_148:
            break;
        case GENERIC_149:
            break;
        case GENERIC_150:
            break;
        case GENERIC_151:
            break;
        case GENERIC_152:
            break;
        case GENERIC_153:
            break;
        case GENERIC_154:
            break;
        case GENERIC_155:
            break;
        case GENERIC_156:
            break;
        case GENERIC_157:
            break;
        case GENERIC_158:
            break;
        case GENERIC_159:
            break;
        case GENERIC_160:
            break;
        case GENERIC_161:
            break;
        case GENERIC_162:
            break;
        case GENERIC_163:
            break;
        case GENERIC_164:
            break;
        case GENERIC_165:
            break;
        case GENERIC_166:
            break;
        case GENERIC_167:
            break;
        case GENERIC_168:
            break;
        case GENERIC_169:
            break;
        case GENERIC_170:
            break;
        case GENERIC_171:
            break;
        case GENERIC_172:
            break;
        case GENERIC_173:
            break;
        case GENERIC_174:
            break;
        case GENERIC_175:
            break;
        case GENERIC_176:
            break;
        case GENERIC_177:
            break;
        case GENERIC_178:
            break;
        case GENERIC_179:
            break;
        case GENERIC_180:
            break;
        case GENERIC_181:
            break;
        case GENERIC_182:
            break;
        case GENERIC_183:
            break;
        case GENERIC_184:
            break;
        case GENERIC_185:
            break;
        case GENERIC_186:
            break;
        case GENERIC_187:
            break;
        case GENERIC_188:
            break;
        case GENERIC_189:
            break;
        case GENERIC_190:
            break;
        case GENERIC_191:
            break;
        case GENERIC_192:
            break;
        case GENERIC_193:
            break;
        case GENERIC_194:
            break;
        case GENERIC_195:
            break;
        case GENERIC_196:
            break;
        case GENERIC_197:
            break;
        case GENERIC_198:
            break;
        case GENERIC_199:
            break;
        case GENERIC_200:
            break;
        case GENERIC_201:
            break;
        case GENERIC_202:
            break;
        case GENERIC_203:
            break;
        case GENERIC_204:
            break;
        case GENERIC_205:
            break;
        case GENERIC_206:
            break;
        case GENERIC_207:
            break;
        case GENERIC_208:
            break;
        case GENERIC_209:
            break;
        case GENERIC_210:
            break;
        case GENERIC_211:
            break;
        case GENERIC_212:
            break;
        case GENERIC_213:
            break;
        case GENERIC_214:
            break;
        case GENERIC_215:
            break;
        case GENERIC_216:
            break;
        case GENERIC_217:
            break;
        case GENERIC_218:
            break;
        case GENERIC_219:
            break;
        case GENERIC_220:
            break;
        case GENERIC_221:
            break;
        case GENERIC_222:
            break;
        case GENERIC_223:
            break;
        case GENERIC_224:
            break;
        case GENERIC_225:
            break;
        case GENERIC_226:
            break;
        case GENERIC_227:
            break;
        case GENERIC_228:
            break;
        case GENERIC_229:
            break;
        case GENERIC_230:
            break;
        case GENERIC_231:
            break;
        case GENERIC_232:
            break;
        case GENERIC_233:
            break;
        case GENERIC_234:
            break;
        case GENERIC_235:
            break;
        case GENERIC_236:
            break;
        case GENERIC_237:
            break;
        case GENERIC_238:
            break;
        case GENERIC_239:
            break;
        case GENERIC_240:
            break;
        case GENERIC_241:
            break;
        case GENERIC_242:
            break;
        case GENERIC_243:
            break;
        case GENERIC_244:
            break;
        case GENERIC_245:
            break;
        case GENERIC_246:
            break;
        case GENERIC_247:
            break;
        case GENERIC_248:
            break;
        case GENERIC_249:
            break;
        case GENERIC_250:
            break;
        case GENERIC_251:
            break;
        case GENERIC_252:
            break;
        case GENERIC_253:
            break;
        case GENERIC_254:
            break;
        case GENERIC_255:
            break;
        case GENERIC_256:
            break;
        case GENERIC_257:
            break;
        case GENERIC_258:
            break;
        case GENERIC_259:
            break;
        case GENERIC_260:
            break;
        case GENERIC_261:
            break;
        case GENERIC_262:
            break;
        case GENERIC_263:
            break;
        case GENERIC_264:
            break;
        case GENERIC_265:
            break;
        case GENERIC_266:
            break;
        case GENERIC_267:
            break;
        case GENERIC_268:
            break;
        case GENERIC_269:
            break;
        case GENERIC_270:
            break;
        case GENERIC_271:
            break;
        case GENERIC_272:
            break;
        case GENERIC_273:
            break;
        case GENERIC_274:
            break;
        case GENERIC_275:
            break;
        case GENERIC_276:
            break;
        case GENERIC_277:
            break;
        case GENERIC_278:
            break;
        case GENERIC_279:
            break;
        case GENERIC_280:
            break;
        case GENERIC_281:
            break;
        case GENERIC_282:
            break;
        case GENERIC_283:
            break;
        case GENERIC_284:
            break;
        case GENERIC_285:
            break;
        case GENERIC_286:
            break;
        case GENERIC_287:
            break;
        case GENERIC_288:
            break;
        case GENERIC_289:
            break;
        case GENERIC_290:
            break;
        case GENERIC_291:
            break;
        case GENERIC_292:
            break;
        case GENERIC_293:
            break;
        case GENERIC_294:
            break;
        case GENERIC_295:
            break;
        case GENERIC_296:
            break;
        case GENERIC_297:
            break;
        case GENERIC_298:
            break;
        case GENERIC_299:
            break;
        case GENERIC_300:
            break;
        case GENERIC_301:
            break;
        case GENERIC_302:
            break;
        case GENERIC_303:
            break;
        case GENERIC_304:
            break;
        case GENERIC_305:
            break;
        case GENERIC_306:
            break;
        case GENERIC_307:
            break;
        case GENERIC_308:
            break;
        case GENERIC_309:
            break;
        case GENERIC_310:
            break;
        case GENERIC_311:
            break;
        case GENERIC_312:
            break;
        case GENERIC_313:
            break;
        case GENERIC_314:
            break;
        case GENERIC_315:
            break;
        case GENERIC_316:
            break;
        case GENERIC_317:
            break;
        case GENERIC_318:
            break;
        case GENERIC_319:
            break;
        case GENERIC_320:
            break;
        case GENERIC_321:
            break;
        case GENERIC_322:
            break;
        case GENERIC_323:
            break;
        case GENERIC_324:
            break;
        case GENERIC_325:
            break;
        case GENERIC_326:
            break;
        case GENERIC_327:
            break;
        case GENERIC_328:
            break;
        case GENERIC_329:
            break;
        case GENERIC_330:
            break;
        case GENERIC_331:
            break;
        case GENERIC_332:
            break;
        case GENERIC_333:
            break;
        case GENERIC_334:
            break;
        case GENERIC_335:
            break;
        case GENERIC_336:
            break;
        case GENERIC_337:
            break;
        case GENERIC_338:
            break;
        case GENERIC_339:
            break;
        case GENERIC_340:
            break;
        case GENERIC_341:
            break;
        case GENERIC_342:
            break;
        case GENERIC_343:
            break;
        case GENERIC_344:
            break;
        case GENERIC_345:
            break;
        case GENERIC_346:
            break;
        case GENERIC_347:
            break;
        case GENERIC_348:
            break;
        case GENERIC_349:
            break;
        case GENERIC_350:
            break;
        case GENERIC_351:
            break;
        case GENERIC_352:
            break;
        case GENERIC_353:
            break;
        case GENERIC_354:
            break;
        case GENERIC_355:
            break;
        case GENERIC_356:
            break;
        case GENERIC_357:
            break;
        case GENERIC_358:
            break;
        case GENERIC_359:
            break;
        case GENERIC_360:
            break;
        case GENERIC_361:
            break;
        case GENERIC_362:
            break;
        case GENERIC_363:
            break;
        case GENERIC_364:
            break;
        case GENERIC_365:
            break;
        case GENERIC_366:
            break;
        case GENERIC_367:
            break;
        case GENERIC_368:
            break;
        case GENERIC_369:
            break;
        case GENERIC_370:
            break;
        case GENERIC_371:
            break;
        case GENERIC_372:
            break;
        case GENERIC_373:
            break;
        case GENERIC_374:
            break;
        case GENERIC_375:
            break;
        case GENERIC_376:
            break;
        case GENERIC_377:
            break;
        case GENERIC_378:
            break;
        case GENERIC_379:
            break;
        case GENERIC_380:
            break;
        case GENERIC_381:
            break;
        case GENERIC_382:
            break;
        case GENERIC_383:
            break;
        case GENERIC_384:
            break;
        case GENERIC_385:
            break;
        case GENERIC_386:
            break;
        case GENERIC_387:
            break;
        case GENERIC_388:
            break;
        case GENERIC_389:
            break;
        case GENERIC_390:
            break;
        case GENERIC_391:
            break;
        case GENERIC_392:
            break;
        case GENERIC_393:
            break;
        case GENERIC_394:
            break;
        case GENERIC_395:
            break;
        case GENERIC_396:
            break;
        case GENERIC_397:
            break;
        case GENERIC_398:
            break;
        case GENERIC_399:
            break;
        case GENERIC_400:
            break;
        case GENERIC_401:
            break;
        case GENERIC_402:
            break;
        case GENERIC_403:
            break;
        case GENERIC_404:
            break;
        case GENERIC_405:
            break;
        case GENERIC_406:
            break;
        case GENERIC_407:
            break;
        case GENERIC_408:
            break;
        case GENERIC_409:
            break;
        case GENERIC_410:
            break;
        case GENERIC_411:
            break;
        case GENERIC_412:
            break;
        case GENERIC_413:
            break;
        case GENERIC_414:
            break;
        case GENERIC_415:
            break;
        case GENERIC_416:
            break;
        case GENERIC_417:
            break;
        case GENERIC_418:
            break;
        case GENERIC_419:
            break;
        case GENERIC_420:
            break;
        case GENERIC_421:
            break;
        case GENERIC_422:
            break;
        case GENERIC_423:
            break;
        case GENERIC_424:
            break;
        case GENERIC_425:
            break;
        case GENERIC_426:
            break;
        case GENERIC_427:
            break;
        case GENERIC_428:
            break;
        case GENERIC_429:
            break;
        case GENERIC_430:
            break;
        case GENERIC_431:
            break;
        case GENERIC_432:
            break;
        case GENERIC_433:
            break;
        case GENERIC_434:
            break;
        case GENERIC_435:
            break;
        case GENERIC_436:
            break;
        case GENERIC_437:
            break;
        case GENERIC_438:
            break;
        case GENERIC_439:
            break;
        case GENERIC_440:
            break;
        case GENERIC_441:
            break;
        case GENERIC_442:
            break;
        case GENERIC_443:
            break;
        case GENERIC_444:
            break;
        case GENERIC_445:
            break;
        case GENERIC_446:
            break;
        case GENERIC_447:
            break;
        case GENERIC_448:
            break;
        case GENERIC_449:
            break;
        case GENERIC_450:
            break;
        case GENERIC_451:
            break;
        case GENERIC_452:
            break;
        case GENERIC_453:
            break;
        case GENERIC_454:
            break;
        case GENERIC_455:
            break;
        case GENERIC_456:
            break;
        case GENERIC_457:
            break;
        case GENERIC_458:
            break;
        case GENERIC_459:
            break;
        case GENERIC_460:
            break;
        case GENERIC_461:
            break;
        case GENERIC_462:
            break;
        case GENERIC_463:
            break;
        case GENERIC_464:
            break;
        case GENERIC_465:
            break;
        case GENERIC_466:
            break;
        case GENERIC_467:
            break;
        case GENERIC_468:
            break;
        case GENERIC_469:
            break;
        case GENERIC_470:
            break;
        case GENERIC_471:
            break;
        case GENERIC_472:
            break;
        case GENERIC_473:
            break;
        case GENERIC_474:
            break;
        case GENERIC_475:
            break;
        case GENERIC_476:
            break;
        case GENERIC_477:
            break;
        case GENERIC_478:
            break;
        case GENERIC_479:
            break;
        case GENERIC_480:
            break;
        case GENERIC_481:
            break;
        case GENERIC_482:
            break;
        case GENERIC_483:
            break;
        case GENERIC_484:
            break;
        case GENERIC_485:
            break;
        case GENERIC_486:
            break;
        case GENERIC_487:
            break;
        case GENERIC_488:
            break;
        case GENERIC_489:
            break;
        case GENERIC_490:
            break;
        case GENERIC_491:
            break;
        case GENERIC_492:
            break;
        case GENERIC_493:
            break;
        case GENERIC_494:
            break;
        case GENERIC_495:
            break;
        case GENERIC_496:
            break;
        case GENERIC_497:
            break;
        case GENERIC_498:
            break;
        case GENERIC_499:
            break;
        case GENERIC_500:
            break;
    }
    
    return contralateralStructure;
}

/**
 * @return Names of all enums for command line help.
 * However GENERIC_3..GENERIC_499 are replaced with "..."
 * to keep help info from being too long.
 */
AString
StructureEnum::getEnumNamesForCommandLineHelp()
{
    AString enumNamesList;
    
    const int32_t intCodeGeneric3(toIntegerCode(GENERIC_3));
    const int32_t intCodeGeneric499(toIntegerCode(GENERIC_499));
    
    std::vector<Enum> allEnums;
    StructureEnum::getAllEnums(allEnums);
    for (const Enum e : allEnums)
    {
        const int32_t intCode(toIntegerCode(e));
        if ((intCode >= intCodeGeneric3)
            && (intCode <= intCodeGeneric499)) {
            if (intCode == intCodeGeneric3) {
                enumNamesList += "\n... (3 to 499)";
            }
            continue;
        }
        enumNamesList += "\n" + toName(e);
    }

    return enumNamesList;
}

