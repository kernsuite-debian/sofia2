// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (Logger.h) - Source Finding Application                      //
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

/// @file   Logger.h
/// @author Tobias Westmeier
/// @date   29/04/2025
/// @brief  Class for handling of progress messages and logs (header).


#ifndef LOGGER_H
#define LOGGER_H

#include <time.h>
#include "common.h"

// No output.
#define LOG_VERB_NONE 0
// Output error messages only.
#define LOG_VERB_ERR  1
// Output warning and error messages.
#define LOG_VERB_WARN 2
// Output error messages, warning and informational messages.
#define LOG_VERB_INFO 3
// Full output (for high verbosity)
#define LOG_VERB_FULL 4

// Internal buffer size for converting formatted strings.
#define LOG_BUFFER_SIZE 2048


// Debugging options

// Enable constructor/destructor reference counter for debugging.
// To use, simple enable desired class below and recompile SoFiA.
// Then run with `pipeline.verbose=true` to display reference
// count at the end. To avoid race conditions in multi-threaded
// parts of the code, please ensure that SoFiA is compiled with
// OpenMP disabled!
//#define DEBUG_REFCOUNT_ARRAY      0
//#define DEBUG_REFCOUNT_CATALOG    1
//#define DEBUG_REFCOUNT_DATACUBE   2
//#define DEBUG_REFCOUNT_HEADER     3
//#define DEBUG_REFCOUNT_HELP       4
//#define DEBUG_REFCOUNT_LINKERPAR  5
//#define DEBUG_REFCOUNT_MAP        6
//#define DEBUG_REFCOUNT_MATRIX     7
//#define DEBUG_REFCOUNT_PARAMETER  8
//#define DEBUG_REFCOUNT_PATH       9
//#define DEBUG_REFCOUNT_SOURCE    10
//#define DEBUG_REFCOUNT_STACK     11
//#define DEBUG_REFCOUNT_STRING    12
//#define DEBUG_REFCOUNT_TABLE     13
//#define DEBUG_REFCOUNT_WCS       14
#define DEBUG_REFCOUNT_ITEMS     15  // Number of items (do not disable)

// Select if only constructor calls, only destructor calls, or both
// should be captured by the reference counter (if enabled). This
// can be useful for checking how many constructor calls there are
// in total.
#define DEBUG_REFCOUNT_CONSTRUCT     // Count constructor calls
#define DEBUG_REFCOUNT_DESTRUCT      // Count destructor calls


// ----------------------------------------------------------------- //
// Class 'Logger'                                                    //
// ----------------------------------------------------------------- //
// The purpose of this class is to handle any output messages from   //
// SoFiA by printing them on the screen and/or writing all output to //
// a log file. The class also takes care of sanity checks and termi- //
// nation of the pipeline in the case of their failure. The Logger   //
// class is required by all other classes.                           //
// ----------------------------------------------------------------- //

typedef CLASS Logger Logger;

// Constructor and destructor
PUBLIC Logger *Logger_new           (const unsigned int verbosity);
PUBLIC void    Logger_delete        (Logger *self);

// Public methods
PUBLIC void    Logger_show_status   (Logger *self, const char *format, ...);
PUBLIC void    Logger_message       (Logger *self, const bool important, const char *format, ...);
PUBLIC void    Logger_warning       (Logger *self, const bool important, const char *format, ...);
PUBLIC void    Logger_error         (Logger *self, const char *format, ...);
PUBLIC void    Logger_ensure        (const Logger *self, const bool condition, const int errorCode, const char *format, ...);
PUBLIC void    Logger_timestamp     (Logger *self, const time_t start, const clock_t start_clock);
PUBLIC void    Logger_set_verbosity (Logger *self, const unsigned int verbosity);
PUBLIC void    Logger_open_logfile  (Logger *self, const char *filename);
PUBLIC void    Logger_refcount      (Logger *self, const int item, const long int increment);

PRIVATE void   Logger_buffer_append (Logger *self, const char *string);

#endif
