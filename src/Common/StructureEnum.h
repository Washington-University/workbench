#ifndef __STRUCTURE_ENUM__H_
#define __STRUCTURE_ENUM__H_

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


#include <stdint.h>
#include <vector>
#include "AString.h"

namespace caret {

/**
 * \brief Enumerated type for a structure in a brain.
 *
 * Enumerated types for the individual structures in a brain.
 */
class StructureEnum {

public:
    /**
     * Enumerated values.
     */
    //TSC: WARNING: the order of these determines the standard order of the structures in some -cifti-create-* commands, DO NOT reorder any *existing* entries
    enum Enum {
        /** Left Cerebral Cortex */
        CORTEX_LEFT,
        /** Right Cerebral Cortex*/
        CORTEX_RIGHT,
        /** Cerebellum */
        CEREBELLUM,
        //matching accumbens to getAll order for consistency (getAll's effects were more visible in prior releases) - yes, it is a bit silly
        /** Left Nucleus Accumbens */
        ACCUMBENS_LEFT,
        /** Right Nucleus Accumbens */
        ACCUMBENS_RIGHT,
        /** All Strucures */
        ALL,
        /** All grey matter */
        ALL_GREY_MATTER,
        /** All white matter */
        ALL_WHITE_MATTER,
        /** Left Amygdala */
        AMYGDALA_LEFT,
        /** Right Amygdala */
        AMYGDALA_RIGHT,
        /** Brain Stem */
        BRAIN_STEM,
        /** Left Caudate */
        CAUDATE_LEFT,
        /** Right Caudate */
        CAUDATE_RIGHT,
        /** Cerebellar white matter left */
        CEREBELLAR_WHITE_MATTER_LEFT,
        /** Cerebellar white matter right */
        CEREBELLAR_WHITE_MATTER_RIGHT,
        /** Left Cerebellum */
        CEREBELLUM_LEFT,
        /** Right Cerebellum */
        CEREBELLUM_RIGHT,
        /** Cerebral white matter left */
        CEREBRAL_WHITE_MATTER_LEFT,
        /** Cerebral white matter right */
        CEREBRAL_WHITE_MATTER_RIGHT,
        /** Cortex not specified */
        CORTEX,
        /** Left Ventral Diencephalon */
        DIENCEPHALON_VENTRAL_LEFT,
        /** Right Ventral Diencephalon */
        DIENCEPHALON_VENTRAL_RIGHT,
        /** Left Hippocampus */
        HIPPOCAMPUS_LEFT,
        /** Right Hippocampus */
        HIPPOCAMPUS_RIGHT,
        /** Left Dentate Hippocampus */
        HIPPOCAMPUS_DENTATE_LEFT,
        /** Right Dentate Hippocampus */
        HIPPOCAMPUS_DENTATE_RIGHT,
        /** Left Pallidum */
        PALLIDUM_LEFT,
        /** Right Pallidum */
        PALLIDUM_RIGHT,
        /** Invalid */
        INVALID,
        /** Other structure not specified */
        OTHER,
        /** Other grey matter */
        OTHER_GREY_MATTER,
        /** Other white matter */
        OTHER_WHITE_MATTER,
        /** Left Putamen */
        PUTAMEN_LEFT,
        /** Right Putamen */
        PUTAMEN_RIGHT,
        /** Left Thalamus */
        THALAMUS_LEFT,
        /** Right Thalamus */
        THALAMUS_RIGHT,
        /** Generic 1 */
        GENERIC_1,
        /** Generic 2 */
        GENERIC_2,
        /** Generic 3 */
        GENERIC_3,
        /** Generic 4 */
        GENERIC_4,
        /** Generic 5 */
        GENERIC_5,
        /** Generic 6 */
        GENERIC_6,
        /** Generic 7 */
        GENERIC_7,
        /** Generic 8 */
        GENERIC_8,
        /** Generic 9 */
        GENERIC_9,
        /** Generic 10 */
        GENERIC_10,
        /** Generic 11 */
        GENERIC_11,
        /** Generic 12 */
        GENERIC_12,
        /** Generic 13 */
        GENERIC_13,
        /** Generic 14 */
        GENERIC_14,
        /** Generic 15 */
        GENERIC_15,
        /** Generic 16 */
        GENERIC_16,
        /** Generic 17 */
        GENERIC_17,
        /** Generic 18 */
        GENERIC_18,
        /** Generic 19 */
        GENERIC_19,
        /** Generic 20 */
        GENERIC_20,
        /** Generic 21 */
        GENERIC_21,
        /** Generic 22 */
        GENERIC_22,
        /** Generic 23 */
        GENERIC_23,
        /** Generic 24 */
        GENERIC_24,
        /** Generic 25 */
        GENERIC_25,
        /** Generic 26 */
        GENERIC_26,
        /** Generic 27 */
        GENERIC_27,
        /** Generic 28 */
        GENERIC_28,
        /** Generic 29 */
        GENERIC_29,
        /** Generic 30 */
        GENERIC_30,
        /** Generic 31 */
        GENERIC_31,
        /** Generic 32 */
        GENERIC_32,
        /** Generic 33 */
        GENERIC_33,
        /** Generic 34 */
        GENERIC_34,
        /** Generic 35 */
        GENERIC_35,
        /** Generic 36 */
        GENERIC_36,
        /** Generic 37 */
        GENERIC_37,
        /** Generic 38 */
        GENERIC_38,
        /** Generic 39 */
        GENERIC_39,
        /** Generic 40 */
        GENERIC_40,
        /** Generic 41 */
        GENERIC_41,
        /** Generic 42 */
        GENERIC_42,
        /** Generic 43 */
        GENERIC_43,
        /** Generic 44 */
        GENERIC_44,
        /** Generic 45 */
        GENERIC_45,
        /** Generic 46 */
        GENERIC_46,
        /** Generic 47 */
        GENERIC_47,
        /** Generic 48 */
        GENERIC_48,
        /** Generic 49 */
        GENERIC_49,
        /** Generic 50 */
        GENERIC_50,
        /** Generic 51 */
        GENERIC_51,
        /** Generic 52 */
        GENERIC_52,
        /** Generic 53 */
        GENERIC_53,
        /** Generic 54 */
        GENERIC_54,
        /** Generic 55 */
        GENERIC_55,
        /** Generic 56 */
        GENERIC_56,
        /** Generic 57 */
        GENERIC_57,
        /** Generic 58 */
        GENERIC_58,
        /** Generic 59 */
        GENERIC_59,
        /** Generic 60 */
        GENERIC_60,
        /** Generic 61 */
        GENERIC_61,
        /** Generic 62 */
        GENERIC_62,
        /** Generic 63 */
        GENERIC_63,
        /** Generic 64 */
        GENERIC_64,
        /** Generic 65 */
        GENERIC_65,
        /** Generic 66 */
        GENERIC_66,
        /** Generic 67 */
        GENERIC_67,
        /** Generic 68 */
        GENERIC_68,
        /** Generic 69 */
        GENERIC_69,
        /** Generic 70 */
        GENERIC_70,
        /** Generic 71 */
        GENERIC_71,
        /** Generic 72 */
        GENERIC_72,
        /** Generic 73 */
        GENERIC_73,
        /** Generic 74 */
        GENERIC_74,
        /** Generic 75 */
        GENERIC_75,
        /** Generic 76 */
        GENERIC_76,
        /** Generic 77 */
        GENERIC_77,
        /** Generic 78 */
        GENERIC_78,
        /** Generic 79 */
        GENERIC_79,
        /** Generic 80 */
        GENERIC_80,
        /** Generic 81 */
        GENERIC_81,
        /** Generic 82 */
        GENERIC_82,
        /** Generic 83 */
        GENERIC_83,
        /** Generic 84 */
        GENERIC_84,
        /** Generic 85 */
        GENERIC_85,
        /** Generic 86 */
        GENERIC_86,
        /** Generic 87 */
        GENERIC_87,
        /** Generic 88 */
        GENERIC_88,
        /** Generic 89 */
        GENERIC_89,
        /** Generic 90 */
        GENERIC_90,
        /** Generic 91 */
        GENERIC_91,
        /** Generic 92 */
        GENERIC_92,
        /** Generic 93 */
        GENERIC_93,
        /** Generic 94 */
        GENERIC_94,
        /** Generic 95 */
        GENERIC_95,
        /** Generic 96 */
        GENERIC_96,
        /** Generic 97 */
        GENERIC_97,
        /** Generic 98 */
        GENERIC_98,
        /** Generic 99 */
        GENERIC_99,
        /** Generic 100 */
        GENERIC_100,
        /** Generic 101 */
        GENERIC_101,
        /** Generic 102 */
        GENERIC_102,
        /** Generic 103 */
        GENERIC_103,
        /** Generic 104 */
        GENERIC_104,
        /** Generic 105 */
        GENERIC_105,
        /** Generic 106 */
        GENERIC_106,
        /** Generic 107 */
        GENERIC_107,
        /** Generic 108 */
        GENERIC_108,
        /** Generic 109 */
        GENERIC_109,
        /** Generic 110 */
        GENERIC_110,
        /** Generic 111 */
        GENERIC_111,
        /** Generic 112 */
        GENERIC_112,
        /** Generic 113 */
        GENERIC_113,
        /** Generic 114 */
        GENERIC_114,
        /** Generic 115 */
        GENERIC_115,
        /** Generic 116 */
        GENERIC_116,
        /** Generic 117 */
        GENERIC_117,
        /** Generic 118 */
        GENERIC_118,
        /** Generic 119 */
        GENERIC_119,
        /** Generic 120 */
        GENERIC_120,
        /** Generic 121 */
        GENERIC_121,
        /** Generic 122 */
        GENERIC_122,
        /** Generic 123 */
        GENERIC_123,
        /** Generic 124 */
        GENERIC_124,
        /** Generic 125 */
        GENERIC_125,
        /** Generic 126 */
        GENERIC_126,
        /** Generic 127 */
        GENERIC_127,
        /** Generic 128 */
        GENERIC_128,
        /** Generic 129 */
        GENERIC_129,
        /** Generic 130 */
        GENERIC_130,
        /** Generic 131 */
        GENERIC_131,
        /** Generic 132 */
        GENERIC_132,
        /** Generic 133 */
        GENERIC_133,
        /** Generic 134 */
        GENERIC_134,
        /** Generic 135 */
        GENERIC_135,
        /** Generic 136 */
        GENERIC_136,
        /** Generic 137 */
        GENERIC_137,
        /** Generic 138 */
        GENERIC_138,
        /** Generic 139 */
        GENERIC_139,
        /** Generic 140 */
        GENERIC_140,
        /** Generic 141 */
        GENERIC_141,
        /** Generic 142 */
        GENERIC_142,
        /** Generic 143 */
        GENERIC_143,
        /** Generic 144 */
        GENERIC_144,
        /** Generic 145 */
        GENERIC_145,
        /** Generic 146 */
        GENERIC_146,
        /** Generic 147 */
        GENERIC_147,
        /** Generic 148 */
        GENERIC_148,
        /** Generic 149 */
        GENERIC_149,
        /** Generic 150 */
        GENERIC_150,
        /** Generic 151 */
        GENERIC_151,
        /** Generic 152 */
        GENERIC_152,
        /** Generic 153 */
        GENERIC_153,
        /** Generic 154 */
        GENERIC_154,
        /** Generic 155 */
        GENERIC_155,
        /** Generic 156 */
        GENERIC_156,
        /** Generic 157 */
        GENERIC_157,
        /** Generic 158 */
        GENERIC_158,
        /** Generic 159 */
        GENERIC_159,
        /** Generic 160 */
        GENERIC_160,
        /** Generic 161 */
        GENERIC_161,
        /** Generic 162 */
        GENERIC_162,
        /** Generic 163 */
        GENERIC_163,
        /** Generic 164 */
        GENERIC_164,
        /** Generic 165 */
        GENERIC_165,
        /** Generic 166 */
        GENERIC_166,
        /** Generic 167 */
        GENERIC_167,
        /** Generic 168 */
        GENERIC_168,
        /** Generic 169 */
        GENERIC_169,
        /** Generic 170 */
        GENERIC_170,
        /** Generic 171 */
        GENERIC_171,
        /** Generic 172 */
        GENERIC_172,
        /** Generic 173 */
        GENERIC_173,
        /** Generic 174 */
        GENERIC_174,
        /** Generic 175 */
        GENERIC_175,
        /** Generic 176 */
        GENERIC_176,
        /** Generic 177 */
        GENERIC_177,
        /** Generic 178 */
        GENERIC_178,
        /** Generic 179 */
        GENERIC_179,
        /** Generic 180 */
        GENERIC_180,
        /** Generic 181 */
        GENERIC_181,
        /** Generic 182 */
        GENERIC_182,
        /** Generic 183 */
        GENERIC_183,
        /** Generic 184 */
        GENERIC_184,
        /** Generic 185 */
        GENERIC_185,
        /** Generic 186 */
        GENERIC_186,
        /** Generic 187 */
        GENERIC_187,
        /** Generic 188 */
        GENERIC_188,
        /** Generic 189 */
        GENERIC_189,
        /** Generic 190 */
        GENERIC_190,
        /** Generic 191 */
        GENERIC_191,
        /** Generic 192 */
        GENERIC_192,
        /** Generic 193 */
        GENERIC_193,
        /** Generic 194 */
        GENERIC_194,
        /** Generic 195 */
        GENERIC_195,
        /** Generic 196 */
        GENERIC_196,
        /** Generic 197 */
        GENERIC_197,
        /** Generic 198 */
        GENERIC_198,
        /** Generic 199 */
        GENERIC_199,
        /** Generic 200 */
        GENERIC_200,
        /** Generic 201 */
        GENERIC_201,
        /** Generic 202 */
        GENERIC_202,
        /** Generic 203 */
        GENERIC_203,
        /** Generic 204 */
        GENERIC_204,
        /** Generic 205 */
        GENERIC_205,
        /** Generic 206 */
        GENERIC_206,
        /** Generic 207 */
        GENERIC_207,
        /** Generic 208 */
        GENERIC_208,
        /** Generic 209 */
        GENERIC_209,
        /** Generic 210 */
        GENERIC_210,
        /** Generic 211 */
        GENERIC_211,
        /** Generic 212 */
        GENERIC_212,
        /** Generic 213 */
        GENERIC_213,
        /** Generic 214 */
        GENERIC_214,
        /** Generic 215 */
        GENERIC_215,
        /** Generic 216 */
        GENERIC_216,
        /** Generic 217 */
        GENERIC_217,
        /** Generic 218 */
        GENERIC_218,
        /** Generic 219 */
        GENERIC_219,
        /** Generic 220 */
        GENERIC_220,
        /** Generic 221 */
        GENERIC_221,
        /** Generic 222 */
        GENERIC_222,
        /** Generic 223 */
        GENERIC_223,
        /** Generic 224 */
        GENERIC_224,
        /** Generic 225 */
        GENERIC_225,
        /** Generic 226 */
        GENERIC_226,
        /** Generic 227 */
        GENERIC_227,
        /** Generic 228 */
        GENERIC_228,
        /** Generic 229 */
        GENERIC_229,
        /** Generic 230 */
        GENERIC_230,
        /** Generic 231 */
        GENERIC_231,
        /** Generic 232 */
        GENERIC_232,
        /** Generic 233 */
        GENERIC_233,
        /** Generic 234 */
        GENERIC_234,
        /** Generic 235 */
        GENERIC_235,
        /** Generic 236 */
        GENERIC_236,
        /** Generic 237 */
        GENERIC_237,
        /** Generic 238 */
        GENERIC_238,
        /** Generic 239 */
        GENERIC_239,
        /** Generic 240 */
        GENERIC_240,
        /** Generic 241 */
        GENERIC_241,
        /** Generic 242 */
        GENERIC_242,
        /** Generic 243 */
        GENERIC_243,
        /** Generic 244 */
        GENERIC_244,
        /** Generic 245 */
        GENERIC_245,
        /** Generic 246 */
        GENERIC_246,
        /** Generic 247 */
        GENERIC_247,
        /** Generic 248 */
        GENERIC_248,
        /** Generic 249 */
        GENERIC_249,
        /** Generic 250 */
        GENERIC_250,
        /** Generic 251 */
        GENERIC_251,
        /** Generic 252 */
        GENERIC_252,
        /** Generic 253 */
        GENERIC_253,
        /** Generic 254 */
        GENERIC_254,
        /** Generic 255 */
        GENERIC_255,
        /** Generic 256 */
        GENERIC_256,
        /** Generic 257 */
        GENERIC_257,
        /** Generic 258 */
        GENERIC_258,
        /** Generic 259 */
        GENERIC_259,
        /** Generic 260 */
        GENERIC_260,
        /** Generic 261 */
        GENERIC_261,
        /** Generic 262 */
        GENERIC_262,
        /** Generic 263 */
        GENERIC_263,
        /** Generic 264 */
        GENERIC_264,
        /** Generic 265 */
        GENERIC_265,
        /** Generic 266 */
        GENERIC_266,
        /** Generic 267 */
        GENERIC_267,
        /** Generic 268 */
        GENERIC_268,
        /** Generic 269 */
        GENERIC_269,
        /** Generic 270 */
        GENERIC_270,
        /** Generic 271 */
        GENERIC_271,
        /** Generic 272 */
        GENERIC_272,
        /** Generic 273 */
        GENERIC_273,
        /** Generic 274 */
        GENERIC_274,
        /** Generic 275 */
        GENERIC_275,
        /** Generic 276 */
        GENERIC_276,
        /** Generic 277 */
        GENERIC_277,
        /** Generic 278 */
        GENERIC_278,
        /** Generic 279 */
        GENERIC_279,
        /** Generic 280 */
        GENERIC_280,
        /** Generic 281 */
        GENERIC_281,
        /** Generic 282 */
        GENERIC_282,
        /** Generic 283 */
        GENERIC_283,
        /** Generic 284 */
        GENERIC_284,
        /** Generic 285 */
        GENERIC_285,
        /** Generic 286 */
        GENERIC_286,
        /** Generic 287 */
        GENERIC_287,
        /** Generic 288 */
        GENERIC_288,
        /** Generic 289 */
        GENERIC_289,
        /** Generic 290 */
        GENERIC_290,
        /** Generic 291 */
        GENERIC_291,
        /** Generic 292 */
        GENERIC_292,
        /** Generic 293 */
        GENERIC_293,
        /** Generic 294 */
        GENERIC_294,
        /** Generic 295 */
        GENERIC_295,
        /** Generic 296 */
        GENERIC_296,
        /** Generic 297 */
        GENERIC_297,
        /** Generic 298 */
        GENERIC_298,
        /** Generic 299 */
        GENERIC_299,
        /** Generic 300 */
        GENERIC_300,
        /** Generic 301 */
        GENERIC_301,
        /** Generic 302 */
        GENERIC_302,
        /** Generic 303 */
        GENERIC_303,
        /** Generic 304 */
        GENERIC_304,
        /** Generic 305 */
        GENERIC_305,
        /** Generic 306 */
        GENERIC_306,
        /** Generic 307 */
        GENERIC_307,
        /** Generic 308 */
        GENERIC_308,
        /** Generic 309 */
        GENERIC_309,
        /** Generic 310 */
        GENERIC_310,
        /** Generic 311 */
        GENERIC_311,
        /** Generic 312 */
        GENERIC_312,
        /** Generic 313 */
        GENERIC_313,
        /** Generic 314 */
        GENERIC_314,
        /** Generic 315 */
        GENERIC_315,
        /** Generic 316 */
        GENERIC_316,
        /** Generic 317 */
        GENERIC_317,
        /** Generic 318 */
        GENERIC_318,
        /** Generic 319 */
        GENERIC_319,
        /** Generic 320 */
        GENERIC_320,
        /** Generic 321 */
        GENERIC_321,
        /** Generic 322 */
        GENERIC_322,
        /** Generic 323 */
        GENERIC_323,
        /** Generic 324 */
        GENERIC_324,
        /** Generic 325 */
        GENERIC_325,
        /** Generic 326 */
        GENERIC_326,
        /** Generic 327 */
        GENERIC_327,
        /** Generic 328 */
        GENERIC_328,
        /** Generic 329 */
        GENERIC_329,
        /** Generic 330 */
        GENERIC_330,
        /** Generic 331 */
        GENERIC_331,
        /** Generic 332 */
        GENERIC_332,
        /** Generic 333 */
        GENERIC_333,
        /** Generic 334 */
        GENERIC_334,
        /** Generic 335 */
        GENERIC_335,
        /** Generic 336 */
        GENERIC_336,
        /** Generic 337 */
        GENERIC_337,
        /** Generic 338 */
        GENERIC_338,
        /** Generic 339 */
        GENERIC_339,
        /** Generic 340 */
        GENERIC_340,
        /** Generic 341 */
        GENERIC_341,
        /** Generic 342 */
        GENERIC_342,
        /** Generic 343 */
        GENERIC_343,
        /** Generic 344 */
        GENERIC_344,
        /** Generic 345 */
        GENERIC_345,
        /** Generic 346 */
        GENERIC_346,
        /** Generic 347 */
        GENERIC_347,
        /** Generic 348 */
        GENERIC_348,
        /** Generic 349 */
        GENERIC_349,
        /** Generic 350 */
        GENERIC_350,
        /** Generic 351 */
        GENERIC_351,
        /** Generic 352 */
        GENERIC_352,
        /** Generic 353 */
        GENERIC_353,
        /** Generic 354 */
        GENERIC_354,
        /** Generic 355 */
        GENERIC_355,
        /** Generic 356 */
        GENERIC_356,
        /** Generic 357 */
        GENERIC_357,
        /** Generic 358 */
        GENERIC_358,
        /** Generic 359 */
        GENERIC_359,
        /** Generic 360 */
        GENERIC_360,
        /** Generic 361 */
        GENERIC_361,
        /** Generic 362 */
        GENERIC_362,
        /** Generic 363 */
        GENERIC_363,
        /** Generic 364 */
        GENERIC_364,
        /** Generic 365 */
        GENERIC_365,
        /** Generic 366 */
        GENERIC_366,
        /** Generic 367 */
        GENERIC_367,
        /** Generic 368 */
        GENERIC_368,
        /** Generic 369 */
        GENERIC_369,
        /** Generic 370 */
        GENERIC_370,
        /** Generic 371 */
        GENERIC_371,
        /** Generic 372 */
        GENERIC_372,
        /** Generic 373 */
        GENERIC_373,
        /** Generic 374 */
        GENERIC_374,
        /** Generic 375 */
        GENERIC_375,
        /** Generic 376 */
        GENERIC_376,
        /** Generic 377 */
        GENERIC_377,
        /** Generic 378 */
        GENERIC_378,
        /** Generic 379 */
        GENERIC_379,
        /** Generic 380 */
        GENERIC_380,
        /** Generic 381 */
        GENERIC_381,
        /** Generic 382 */
        GENERIC_382,
        /** Generic 383 */
        GENERIC_383,
        /** Generic 384 */
        GENERIC_384,
        /** Generic 385 */
        GENERIC_385,
        /** Generic 386 */
        GENERIC_386,
        /** Generic 387 */
        GENERIC_387,
        /** Generic 388 */
        GENERIC_388,
        /** Generic 389 */
        GENERIC_389,
        /** Generic 390 */
        GENERIC_390,
        /** Generic 391 */
        GENERIC_391,
        /** Generic 392 */
        GENERIC_392,
        /** Generic 393 */
        GENERIC_393,
        /** Generic 394 */
        GENERIC_394,
        /** Generic 395 */
        GENERIC_395,
        /** Generic 396 */
        GENERIC_396,
        /** Generic 397 */
        GENERIC_397,
        /** Generic 398 */
        GENERIC_398,
        /** Generic 399 */
        GENERIC_399,
        /** Generic 400 */
        GENERIC_400,
        /** Generic 401 */
        GENERIC_401,
        /** Generic 402 */
        GENERIC_402,
        /** Generic 403 */
        GENERIC_403,
        /** Generic 404 */
        GENERIC_404,
        /** Generic 405 */
        GENERIC_405,
        /** Generic 406 */
        GENERIC_406,
        /** Generic 407 */
        GENERIC_407,
        /** Generic 408 */
        GENERIC_408,
        /** Generic 409 */
        GENERIC_409,
        /** Generic 410 */
        GENERIC_410,
        /** Generic 411 */
        GENERIC_411,
        /** Generic 412 */
        GENERIC_412,
        /** Generic 413 */
        GENERIC_413,
        /** Generic 414 */
        GENERIC_414,
        /** Generic 415 */
        GENERIC_415,
        /** Generic 416 */
        GENERIC_416,
        /** Generic 417 */
        GENERIC_417,
        /** Generic 418 */
        GENERIC_418,
        /** Generic 419 */
        GENERIC_419,
        /** Generic 420 */
        GENERIC_420,
        /** Generic 421 */
        GENERIC_421,
        /** Generic 422 */
        GENERIC_422,
        /** Generic 423 */
        GENERIC_423,
        /** Generic 424 */
        GENERIC_424,
        /** Generic 425 */
        GENERIC_425,
        /** Generic 426 */
        GENERIC_426,
        /** Generic 427 */
        GENERIC_427,
        /** Generic 428 */
        GENERIC_428,
        /** Generic 429 */
        GENERIC_429,
        /** Generic 430 */
        GENERIC_430,
        /** Generic 431 */
        GENERIC_431,
        /** Generic 432 */
        GENERIC_432,
        /** Generic 433 */
        GENERIC_433,
        /** Generic 434 */
        GENERIC_434,
        /** Generic 435 */
        GENERIC_435,
        /** Generic 436 */
        GENERIC_436,
        /** Generic 437 */
        GENERIC_437,
        /** Generic 438 */
        GENERIC_438,
        /** Generic 439 */
        GENERIC_439,
        /** Generic 440 */
        GENERIC_440,
        /** Generic 441 */
        GENERIC_441,
        /** Generic 442 */
        GENERIC_442,
        /** Generic 443 */
        GENERIC_443,
        /** Generic 444 */
        GENERIC_444,
        /** Generic 445 */
        GENERIC_445,
        /** Generic 446 */
        GENERIC_446,
        /** Generic 447 */
        GENERIC_447,
        /** Generic 448 */
        GENERIC_448,
        /** Generic 449 */
        GENERIC_449,
        /** Generic 450 */
        GENERIC_450,
        /** Generic 451 */
        GENERIC_451,
        /** Generic 452 */
        GENERIC_452,
        /** Generic 453 */
        GENERIC_453,
        /** Generic 454 */
        GENERIC_454,
        /** Generic 455 */
        GENERIC_455,
        /** Generic 456 */
        GENERIC_456,
        /** Generic 457 */
        GENERIC_457,
        /** Generic 458 */
        GENERIC_458,
        /** Generic 459 */
        GENERIC_459,
        /** Generic 460 */
        GENERIC_460,
        /** Generic 461 */
        GENERIC_461,
        /** Generic 462 */
        GENERIC_462,
        /** Generic 463 */
        GENERIC_463,
        /** Generic 464 */
        GENERIC_464,
        /** Generic 465 */
        GENERIC_465,
        /** Generic 466 */
        GENERIC_466,
        /** Generic 467 */
        GENERIC_467,
        /** Generic 468 */
        GENERIC_468,
        /** Generic 469 */
        GENERIC_469,
        /** Generic 470 */
        GENERIC_470,
        /** Generic 471 */
        GENERIC_471,
        /** Generic 472 */
        GENERIC_472,
        /** Generic 473 */
        GENERIC_473,
        /** Generic 474 */
        GENERIC_474,
        /** Generic 475 */
        GENERIC_475,
        /** Generic 476 */
        GENERIC_476,
        /** Generic 477 */
        GENERIC_477,
        /** Generic 478 */
        GENERIC_478,
        /** Generic 479 */
        GENERIC_479,
        /** Generic 480 */
        GENERIC_480,
        /** Generic 481 */
        GENERIC_481,
        /** Generic 482 */
        GENERIC_482,
        /** Generic 483 */
        GENERIC_483,
        /** Generic 484 */
        GENERIC_484,
        /** Generic 485 */
        GENERIC_485,
        /** Generic 486 */
        GENERIC_486,
        /** Generic 487 */
        GENERIC_487,
        /** Generic 488 */
        GENERIC_488,
        /** Generic 489 */
        GENERIC_489,
        /** Generic 490 */
        GENERIC_490,
        /** Generic 491 */
        GENERIC_491,
        /** Generic 492 */
        GENERIC_492,
        /** Generic 493 */
        GENERIC_493,
        /** Generic 494 */
        GENERIC_494,
        /** Generic 495 */
        GENERIC_495,
        /** Generic 496 */
        GENERIC_496,
        /** Generic 497 */
        GENERIC_497,
        /** Generic 498 */
        GENERIC_498,
        /** Generic 499 */
        GENERIC_499,
        /** Generic 500 */
        GENERIC_500
    };


    ~StructureEnum();

    static AString toName(Enum enumValue);
    
    static Enum fromName(const AString& name, bool* isValidOut);
    
    static AString toGuiName(Enum enumValue);
    
    static Enum fromGuiName(const AString& guiName, bool* isValidOut);
    
    static AString toCiftiName(Enum enumValue);

    static Enum fromCiftiName(const AString& ciftiName, bool* isValidOut);

    static int32_t toIntegerCode(Enum enumValue);
    
    static Enum fromIntegerCode(const int32_t integerCode, bool* isValidOut);

    static void getAllEnums(std::vector<Enum>& allEnums);

    static bool isRight(const Enum enumValue);
    
    static bool isLeft(const Enum enumValue);
    
    static bool isGeneric(const Enum enumValue);
    
    static bool isSingleStructure(const Enum enumValue);
    
    static bool isCortexContralateral(const Enum enumValueA,
                                      const Enum enumValueB);
    
    static Enum getContralateralStructure(const Enum enumValue);
    
    static AString getEnumNamesForCommandLineHelp();
    
private:
    StructureEnum(const Enum enumValue, 
                 const AString& name,
                 const AString& guiName);

    static const StructureEnum* findData(const Enum enumValue);

    /** Holds all instance of enum values and associated metadata */
    static std::vector<StructureEnum> enumData;

    /** Initialize instances that contain the enum values and metadata */
    static void initialize();

    /** Indicates instance of enum values and metadata have been initialized */
    static bool initializedFlag;
    
    static int32_t integerCodeGenerator;
    
    /** The enumerated type value for an instance */
    Enum enumValue;

    /** The integer code associated with an enumerated value */
    int32_t integerCode;

    /** The name, a text string that is identical to the enumerated value */
    AString name;
    
    /** A user-friendly name that is displayed in the GUI */
    AString guiName;
};

#ifdef __STRUCTURE_ENUM_DECLARE__
std::vector<StructureEnum> StructureEnum::enumData;
bool StructureEnum::initializedFlag = false;
    int32_t StructureEnum::integerCodeGenerator = 0;
#endif // __STRUCTURE_ENUM_DECLARE__

} // namespace
#endif  //__STRUCTURE_ENUM__H_
