// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (Logger.c) - Source Finding Application                      //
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

/// @file   Logger.c
/// @author Tobias Westmeier
/// @date   29/04/2025
/// @brief  Class for handling of progress messages and logs.


#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Logger.h"



/// @brief Class for handling output messages and logging
///
/// The purpose of this class is to handle any output messages
/// from SoFiA by printing them on the screen and/or writing all
/// output to a log file. The class also takes care of sanity
/// checks and termination of the pipeline in the case of their
/// failure. The `Logger` class is required by all other classes.

CLASS Logger
{
	int       verbosity;                       ///< Verbosity level of logging.
	FILE     *fp;                              ///< File pointer for log file.
	char     *buffer;                          ///< Buffer for storing messages to be written to file.
	size_t    buffer_size;                     ///< Size of buffer including terminating null.
	long int  refcount[DEBUG_REFCOUNT_ITEMS];  ///< Reference counter for debugging purposes.
};



/// Standard constructor
///
/// Standard constructor. Will create a new, empty Logger object
/// and return a pointer to the newly created object. Note that the
/// destructor will need to be called explicitly once the object is
/// no longer required to release any memory allocated during the
/// lifetime of the object.
///
/// @param verbosity  Verbosity level of logging.
///
/// @return Pointer to newly created `Logger` object.

PUBLIC Logger *Logger_new(const unsigned int verbosity)
{
	Logger *self = (Logger *)memory(MALLOC, 1, sizeof(Logger));
	
	self->verbosity = verbosity;
	self->fp = NULL;
	self->buffer = (char *)memory(MALLOC, 1, sizeof(char));
	self->buffer[0] = '\0';
	self->buffer_size = 1;
	for(int i = 0; i < DEBUG_REFCOUNT_ITEMS; ++i) self->refcount[i] = 0;
	
	return self;
}



/// @brief Destructor
///
/// Destructor. Note that the destructor must be called explicitly
/// if the object is no longer required. This will release the
/// memory occupied by the object.
///
/// @param self  Object self-reference.

PUBLIC void Logger_delete(Logger *self)
{
	if(self != NULL)
	{
		#if defined(DEBUG_REFCOUNT_ARRAY) || defined(DEBUG_REFCOUNT_CATALOG) || defined(DEBUG_REFCOUNT_DATACUBE) || defined(DEBUG_REFCOUNT_HEADER) || defined(DEBUG_REFCOUNT_HELP) || defined(DEBUG_REFCOUNT_LINKERPAR) || defined(DEBUG_REFCOUNT_MAP) || defined(DEBUG_REFCOUNT_MATRIX) || defined(DEBUG_REFCOUNT_PARAMETER) || defined(DEBUG_REFCOUNT_PATH) || defined(DEBUG_REFCOUNT_SOURCE) || defined(DEBUG_REFCOUNT_STACK) || defined(DEBUG_REFCOUNT_STRING) || defined(DEBUG_REFCOUNT_TABLE) || defined(DEBUG_REFCOUNT_WCS)
		Logger_message(self, false, "Final reference counters:\n");
		for(int i = 0; i < DEBUG_REFCOUNT_ITEMS; ++i)
		{
			Logger_message(self, false, " - Class #%2d: %5ld", i, self->refcount[i]);
		}
		#endif
		
		if(self->fp != NULL) fclose(self->fp);
		free(self->buffer);
		free(self);
	}
	
	return;
}



/// @brief Issue status message
///
/// Issues an informational status message to standard output and log
/// file. The message will be highlighted in some way in the terminal
/// window to distinguish it from standard messages. The message can
/// contain optional format specifiers as used in the `printf()`
/// function, in which case additional arguments need to be supplied
/// that will be printed as part of the message.
///
/// @param self    Object self-reference.
/// @param format  Message to be printed. This can contain optional
///                format specifiers as in the `printf()` function.
/// @param ...     Optional parameters to be printed as defined by
///                the format specifies, if present.

PUBLIC void Logger_show_status(Logger *self, const char *format, ...)
{
	check_null(self);
	
	va_list args;
	va_start(args, format);
	
	va_list args2;
	va_copy(args2, args);
	
	if(self->fp != NULL)
	{
		fprintf(self->fp, "____________________________________________________________________________\n\n ");
		vfprintf(self->fp, format, args2);
		fprintf(self->fp, "\n____________________________________________________________________________\n\n");
	}
	else
	{
		// Create temporary buffer
		// WARNING: Hard-coded buffer size limit => truncation after LOG_BUFFER_SIZE - 1 characters!
		char buffer[LOG_BUFFER_SIZE];
		vsnprintf(buffer, LOG_BUFFER_SIZE, format, args2);
		Logger_buffer_append(self, "____________________________________________________________________________\n\n ");
		Logger_buffer_append(self, buffer);
		Logger_buffer_append(self, "\n____________________________________________________________________________\n\n");
	}
	
	va_end(args2);
	
	show_horizontal_ruler();
	fprintf(stdout, " \033[1m");
	vfprintf(stdout, format, args);
	fprintf(stdout, "\033[0m\n");
	show_horizontal_ruler();
	va_end(args);
	
	return;
}



/// @brief Issue informational message
///
/// Issues an informational message to standard output and log file
/// depending on the verbosity level. The message can contain optional
/// format specifiers as used in the `printf()` function, in which
/// case additional arguments need to be supplied that will be printed
/// as part of the message.
///
/// @param self       Object self-reference.
/// @param important  Important messages will be printed at verbosity
///                   level `LOG_VERB_INFO`; otherwise `LOG_VERB_FULL`
///                   is required for the message to be printed.
/// @param format     Message to be printed. This can contain optional
///                   format specifiers as in the `printf()` function.
/// @param ...        Optional parameters to be printed as defined by
///                   the format specifies, if present.

PUBLIC void Logger_message(Logger *self, const bool important, const char *format, ...)
{
	check_null(self);
	
	if(self->verbosity >= LOG_VERB_FULL || (self->verbosity >= LOG_VERB_INFO && important))
	{
		va_list args;
		va_start(args, format);
		
		va_list args2;
		va_copy(args2, args);
		
		if(self->fp != NULL)
		{
			fprintf(self->fp, "  ");
			vfprintf(self->fp, format, args2);
			fprintf(self->fp, "\n");
		}
		else
		{
			// Create temporary buffer
			// WARNING: Hard-coded buffer size limit => truncation after LOG_BUFFER_SIZE - 1 characters!
			char buffer[LOG_BUFFER_SIZE];
			vsnprintf(buffer, LOG_BUFFER_SIZE, format, args2);
			Logger_buffer_append(self, "  ");
			Logger_buffer_append(self, buffer);
			Logger_buffer_append(self, "\n");
		}
		
		va_end(args2);
		
		fprintf(stdout, "  ");
		vfprintf(stdout, format, args);
		fprintf(stdout, "\n");
		va_end(args);
		
		// Flush standard output
		fflush(stdout);
	}
	
	return;
}



/// @brief Issue warning message
///
/// Issues the word 'WARNING' followed by the specified message and
/// a final newline character to standard error and log file. The
/// message can contain format specifiers as used in the `printf()`
/// function, in which case additional arguments are expected that
/// will be printed as part of the message. Output will be suppressed
/// if the verbosity is too low.
///
/// @param self       Object self-reference.
/// @param important  Important warnings will be printed at verbosity
///                   level `LOG_VERB_WARN`; otherwise `LOG_VERB_FULL`
///                   is required for the warning to be printed.
/// @param format     Message to be printed. This can contain optional
///                   format specifiers as in the `printf()` function.
/// @param ...        Optional parameters to be printed as defined by
///                   the format specifies, if present.

PUBLIC void Logger_warning(Logger *self, const bool important, const char *format, ...)
{
	check_null(self);
	
	if(self->verbosity >= LOG_VERB_FULL || (self->verbosity >= LOG_VERB_WARN && important))
	{
		va_list args;
		va_start(args, format);
		
		va_list args2;
		va_copy(args2, args);
		
		if(self->fp != NULL)
		{
			fprintf(self->fp, "WARNING: ");
			vfprintf(self->fp, format, args2);
			fprintf(self->fp, "\n");
		}
		else
		{
			// Create temporary buffer
			// WARNING: Hard-coded buffer size limit => truncation after LOG_BUFFER_SIZE - 1 characters!
			char buffer[LOG_BUFFER_SIZE];
			vsnprintf(buffer, LOG_BUFFER_SIZE, format, args2);
			Logger_buffer_append(self, "WARNING: ");
			Logger_buffer_append(self, buffer);
			Logger_buffer_append(self, "\n");
		}
		
		va_end(args2);
		
		fprintf(stderr, "\033[33mWARNING: ");
		vfprintf(stderr, format, args);
		fprintf(stderr, "\033[0m\n");
		va_end(args);
	}
	
	return;
}



/// @brief Issue error message
///
/// Issues the word 'ERROR' followed by the specified message and
/// a final newline character to standard error and log file. The
/// message can contain format specifiers as used in the `printf()`
/// function, in which case additional arguments are expected that
/// will be printed as part of the message. Output will be suppressed
/// if the verbosity is too low.
///
/// @param self       Object self-reference.
/// @param format     Message to be printed. This can contain optional
///                   format specifiers as in the `printf()` function.
/// @param ...        Optional parameters to be printed as defined by
///                   the format specifies, if present.

PUBLIC void Logger_error(Logger *self, const char *format, ...)
{
	check_null(self);
	
	if(self->verbosity >= LOG_VERB_ERR)
	{
		va_list args;
		va_start(args, format);
		
		va_list args2;
		va_copy(args2, args);
		
		if(self->fp != NULL)
		{
			fprintf(self->fp, "ERROR: ");
			vfprintf(self->fp, format, args2);
			fprintf(self->fp, "\n");
		}
		else
		{
			// Create temporary buffer
			// WARNING: Hard-coded buffer size limit => truncation after LOG_BUFFER_SIZE - 1 characters!
			char buffer[LOG_BUFFER_SIZE];
			vsnprintf(buffer, LOG_BUFFER_SIZE, format, args2);
			Logger_buffer_append(self, "ERROR: ");
			Logger_buffer_append(self, buffer);
			Logger_buffer_append(self, "\n");
		}
		
		va_end(args2);
		
		fprintf(stderr, "\033[31mERROR: ");
		vfprintf(stderr, format, args);
		fprintf(stderr, "\033[0m\n");
		va_end(args);
	}
	
	return;
}



/// @brief Terminate programme execution if condition is `false`
///
/// If the specified condition is `false`, an error message will be
/// issued and execution of the programme will be terminated with
/// the signal specified by `errorCode`. The specified error message
/// can contain optional format specifiers as used in the `printf()`
/// function, in which case additional arguments need to be sup-
/// plied that will be printed as part of the message.
///
/// @param self       Object self-reference.
/// @param condition  Condition to be tested. If `false`, programme
///                   execution will be terminated with an error
///                   message.
/// @param errorCode  Integer value of the error code to be returned.
/// @param format     Message to be printed. This can contain optional
///                   format specifiers as used in the `printf()`
///                   function.
/// @param ...        Optional parameters to be printed as defined by
///                   the format specifiers, if present.

PUBLIC void Logger_ensure(const Logger *self, const bool condition, const int errorCode, const char *format, ...)
{
	check_null(self);
	
	if(!condition)
	{
		va_list args;
		va_start(args, format);
		
		if(self->fp != NULL)
		{
			va_list args2;
			va_copy(args2, args);
			fprintf(self->fp, "\nERROR: ");
			vfprintf(self->fp, format, args2);
			fprintf(self->fp, "\n       Terminating with error code %d.\n\n", errorCode);
			va_end(args2);
			
			fclose(self->fp);
		}
		
		// NOTE: No need to print error message to string buffer here,
		//       as process will get terminated anyway.
		
		fprintf(stderr, "\n\033[31mERROR: ");
		vfprintf(stderr, format, args);
		fprintf(stderr, "\n       Terminating with error code %d.\033[0m\n\n", errorCode);
		va_end(args);
		
		// Terminate
		exit(errorCode);
	}
	
	return;
}



/// @brief Print time stamp
///
/// Prints the elapsed clock time as well as the elapsed CPU time
/// as the difference between the current time and the specified
/// start time.
///
/// @param self         Object self-reference.
/// @param start        Start time relative to which the elapsed time
///                     is calculated.
/// @param start_clock  Start time in units of clock cycles relative
///                     to which the elapsed CPU time is calculated.

PUBLIC void Logger_timestamp(Logger *self, const time_t start, const clock_t start_clock)
{
	check_null(self);
	
	const unsigned long dt = difftime(time(NULL), start);
	const unsigned long h =  dt / 3600;
	const unsigned long m = (dt - 3600 * h) / 60;
	const unsigned long s =  dt - 3600 * h  - 60 * m;
	
	const unsigned long dt_clock = (unsigned long)((double)(clock() - start_clock) / CLOCKS_PER_SEC);
	const unsigned long h_clock =  dt_clock / 3600;
	const unsigned long m_clock = (dt_clock - 3600 * h_clock) / 60;
	const unsigned long s_clock =  dt_clock - 3600 * h_clock  - 60 * m_clock;
	
	fprintf(stdout, "\n\033[36m  Elapsed time: %02lu:%02lu:%02lu h\n  CPU time:     %02lu:%02lu:%02lu h\033[0m\n\n", h, m, s, h_clock, m_clock, s_clock);
	
	if(self->fp != NULL)
	{
		fprintf(self->fp, "\n  Elapsed time: %02lu:%02lu:%02lu h\n  CPU time:     %02lu:%02lu:%02lu h\n\n", h, m, s, h_clock, m_clock, s_clock);
	}
	else
	{
		// Create temporary buffer
		// WARNING: Hard-coded buffer size limit => truncation after LOG_BUFFER_SIZE - 1 characters!
		char buffer[LOG_BUFFER_SIZE];
		snprintf(buffer, LOG_BUFFER_SIZE, "\n  Elapsed time: %02lu:%02lu:%02lu h\n  CPU time:     %02lu:%02lu:%02lu h\n\n", h, m, s, h_clock, m_clock, s_clock);
		Logger_buffer_append(self, buffer);
	}
	
	return;
}



/// @brief Set verbosity level
///
/// Public method for setting the verbosity level of logging. Possible
/// values include `LOG_VERB_NONE`, `LOG_VERB_ERR`, `LOG_VERB_WARN`,
/// `LOG_VERB_INFO` and `LOG_VERB_FULL` (in the order of increasing
/// verbosity).
///
/// @param self       Object self-reference.
/// @param verbosity  Desired verbosity level.

PUBLIC void Logger_set_verbosity(Logger *self, const unsigned int verbosity)
{
	check_null(self);
	self->verbosity = verbosity;
	return;
}



/// @brief Open a new log file
///
/// Public method for opening a new log file to which all output will
/// be written in addition to the standard terminal output. If a log
/// file was previously set then that file will be closed and a new
/// file opened instead. The process will be terminated if opening of
/// the log file for writing fails.
///
/// @note Existing log files will not be overwritten, but new messages
///       will instead be appended at the end.
///
/// @param self      Object self-reference.
/// @param filename  File name or full path to new log file.

PUBLIC void Logger_open_logfile(Logger *self, const char *filename)
{
	check_null(self);
	check_null(filename);
	
	const bool previous_file = self->fp != NULL;
	
	if(previous_file)
	{
		Logger_warning(self, true, "Closing existing log file and opening new one.");
		fclose(self->fp);
	}
	
	self->fp = fopen(filename, "ab");
	Logger_ensure(self, self->fp != NULL, ERR_FILE_ACCESS, "Failed to create log file: %s\n       Please check path name and write access.", filename);
	
	if(!previous_file && strlen(self->buffer) > 0)
	{
		fprintf(self->fp, "%s", self->buffer);  // Dump non-empty buffer into new file.
	}
	
	return;
}



/// @brief Increment/decrement reference counter
///
/// Public method for incrementing or decrementing the internal
/// reference counter by `increment`. This can be used as a debugging
/// feature, e.g. to ensure that the destructor is called on all
/// objects created by the programmer.
///
/// @param self       Object self-reference.
/// @param item       Class for which to increment or decrement
///                   reference counter; see `Logger.h` for details.
/// @param increment  Amount by which the reference counter is
///                   incremented or decremented (ideally `1` or `-1`).

PUBLIC void Logger_refcount(Logger *self, const int item, const long int increment)
{
	check_null(self);
	Logger_ensure(self, item >= 0 && item < DEBUG_REFCOUNT_ITEMS, ERR_INDEX_RANGE, "Index %d out of range for reference counter item.", item);
	self->refcount[item] += increment;
	return;
}



/// @brief Append string to buffer
///
/// Private method for appending a string to the logger's internal
/// buffer.
///
/// @param self       Object self-reference.
/// @param string     String to be appended to buffer.

PRIVATE void Logger_buffer_append(Logger *self, const char *string)
{
	const size_t string_size = strlen(string);
	self->buffer = (char *)memory_realloc(self->buffer, self->buffer_size + string_size, sizeof(char));
	strcat(self->buffer, string);
	self->buffer_size += string_size;
	return;
}
