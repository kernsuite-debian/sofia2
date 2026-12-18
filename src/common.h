// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (common.h) - Source Finding Application                      //
// Copyright (C) 2026 The SoFiA 2 Authors                               //
// ____________________________________________________________________ //
//                                                                      //
// Address:  Tobias Westmeier                                           //
//           ICRAR M468                                                 //
//           The University of Western Australia                        //
//           35 Stirling Highway                                        //
//           Crawley WA 6009                                            //
//           Australia                                                  //
//                                                                      //
// E-mail:   tobias.westmeier [at] uwa.edu.au                           //
// ____________________________________________________________________ //
//                                                                      //
// This program is free software: you can redistribute it and/or modify //
// it under the terms of the GNU General Public License as published by //
// the Free Software Foundation, either version 3 of the License, or    //
// (at your option) any later version.                                  //
//                                                                      //
// This program is distributed in the hope that it will be useful,      //
// but WITHOUT ANY WARRANTY; without even the implied warranty of       //
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the         //
// GNU General Public License for more details.                         //
//                                                                      //
// You should have received a copy of the GNU General Public License    //
// along with this program. If not, see http://www.gnu.org/licenses/.   //
// ____________________________________________________________________ //
//                                                                      //

/// @file   common.h
/// @author Tobias Westmeier
/// @date   10/12/2021
/// @brief  Functionality commonly required by all classes (header).


#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdbool.h>

#define SOFIA_VERSION       "2.7.1"                 ///< SoFiA version number.
#define SOFIA_CREATION_DATE "2026-07-20"            ///< Date of current SoFiA version.
#define SOFIA_VERSION_FULL  "SoFiA " SOFIA_VERSION  ///< Full SoFiA version string.

#ifndef M_PI
#define M_PI 3.141592653589793  ///< Archimedes' constant (pi).
#endif

#ifndef RAD_TO_DEG
#define RAD_TO_DEG 57.29577951308232  ///< Conversion factor from radians to degrees
#endif

#ifndef DEG_TO_RAD
#define DEG_TO_RAD 0.017453292519943295  ///< Conversion factor from degrees to radians
#endif

#ifndef MAD_TO_STD
#define MAD_TO_STD 1.482602218505602  ///< Conversion factor between MAD and standard deviation of normal distribution.
#endif
// NOTE: Calculated as 1.0 / scipy.stats.norm.ppf(3.0 / 4.0)

#ifndef INV_SQRT_TWO_PI
#define INV_SQRT_TWO_PI 0.3989422804014327  ///< Value of 1 / sqrt(2 * pi).
#endif

#ifndef IS_NAN
#define IS_NAN(x) ((x) != (x))  ///< Returns `true` if `x` is Not a Number (NaN).
#endif
#ifndef IS_NOT_NAN
#define IS_NOT_NAN(x) ((x) == (x))  ///< Returns `false` if `x` is Not a Number (NaN).
#endif
#ifndef FILTER_NAN
#define FILTER_NAN(x) ((x) == (x) ? (x) : 0)  ///< Returns zero if `x` is Not a Number (NaN); otherwise returns `x`.
#endif

#ifndef IS_ODD
#define IS_ODD(x) ((x) & 1)  ///< Returns `true` if `x` is an odd number.
#endif
#ifndef IS_EVEN
#define IS_EVEN(x) (!((x) & 1))  ///< Returns `true` if `x` is an even number.
#endif

enum {MALLOC, CALLOC};  // Define memory allocation modes

#define NOISE_SAMPLE_SIZE 999983  ///< Define maximum RMS measurement sample size.
// NOTE: This is chosen to be a prime number to reduce the risk of
//       obtaining a stride that is a multiple of the x-axis size.
#define PEARSON_SAMPLE_SIZE 999983  ///< Define maximum sample size for Pearson correlation.

#define KILOBYTE       1024  ///< Size of a kilobyte (in bytes).
#define MEGABYTE    1048576  ///< Size of a megabyte (in bytes).
#define GIGABYTE 1073741824  ///< Size of a gigabyte (in bytes).

// Define object-oriented terminology
#define CLASS struct    ///< Define `CLASS` as alias of `struct` (in analogy to C++ '`class`').
#define PUBLIC extern   ///< Define `PUBLIC` as alias of `extern` (in analogy to C++ '`public`').
#define PRIVATE static  ///< Define `PRIVATE` as alias of `static` (in analogy to C++ '`private`').

// Define error codes
#define ERR_SUCCESS      0  ///< Return code on success.
#define ERR_FAILURE      1  ///< Return code on failure; indicating that an unspecified error occurred.
#define ERR_NULL_PTR     2  ///< Return code on failure; indicating an attempt to dereference `NULL` pointer.
#define ERR_MEM_ALLOC    3  ///< Return code on failure; indicating a memory allocation error.
#define ERR_INDEX_RANGE  4  ///< Return code on failure; indicating that an array index is out of range.
#define ERR_FILE_ACCESS  5  ///< Return code on failure; indicating a file access error.
#define ERR_INT_OVERFLOW 6  ///< Return code on failure; indicating an integer overflow error.
#define ERR_USER_INPUT   7  ///< Return code on failure; indicating invalid user input.
#define ERR_NO_SRC_FOUND 8  ///< Return code on failure; indicating that no sources were found by SoFiA.

// Colour look-up tables
#define LUT_RAINBOW      0  ///< Rainbow colour scheme
#define LUT_GOULDIAN     1  ///< Gouldian colour scheme
#define LUT_VIRIDIS      2  ///< Viridis colour scheme
#define LUT_INFERNO      3  ///< Inferno colour scheme
#define LUT_PLASMA       4  ///< Plasma colour scheme
#define LUT_RAINBOW2     5  ///< Rainbow 2 colour scheme

// Generic compile time check; should result in a compiler error if
// condition is false due to attempt to create array of negative size.
// NOTE: This does not actually create a physical array, but merely
//       defines a new type.
#define COMPILE_TIME_CHECK(condition, message) typedef char message[(condition) ? 1 : -1]  ///< Check `condition` at compile time and terminate compilation if `false`.

// Check condition and exit if not met
void check_condition(const bool condition, const int errorCode, const char *format, ...);
void check_null(const void *ptr);

// Graphical output
void show_progress_bar(const char *text, const size_t progress, const size_t maximum);
void show_horizontal_ruler(void);

// Get current time in specified format
void get_current_time(char *buffer, const size_t size, const char *format);

// Memory allocation
void *memory(const int mode, const size_t n_blocks, const size_t block_size);
void *memory_realloc(void *ptr, const size_t n_blocks, const size_t block_size);

// String functions
char *trim_string(char *str);
void int_to_str(char *str, const size_t size, const long int value);
bool str_n_cmp(const char *needle, const size_t needle_size, const char *haystack, const size_t haystack_size);

// Swap two values
void swap(double *val1, double *val2);

// Return minimum or maximum value
size_t min_uint(const size_t val1, const size_t val2);
size_t max_uint(const size_t val1, const size_t val2);

// Plotting and file writing aids
double auto_tick(const double range, const size_t n);
void write_eps_header(FILE *fp, const char *title, const char *creator, const char *bbox);
void write_eps_footer(FILE *fp);
void write_spectral_header(FILE *fp, const char *current_time_string);

// Byte-order functions
bool is_little_endian(void);
void swap_byte_order(char *word, const size_t size);

// Convert decimal degrees to deg, min, sec
void deg_to_dms(const double d, double *deg, double *min, double *sec);

// Tools for image generation
double interpolation(const double v11, const double v21, const double v12, const double v22, const double dx, const double dy);
void lookup_table(const unsigned int value, unsigned int *r, unsigned int *g, unsigned int *b, const int lut);

#endif
