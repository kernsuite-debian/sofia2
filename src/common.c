// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (common.c) - Source Finding Application                      //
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

/// @file   common.c
/// @author Tobias Westmeier
/// @date   25/11/2021
/// @brief  Functionality commonly required by all classes.


#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#include "common.h"



/// @brief Terminate programme execution if condition is true
///
/// If the specified condition is `true`, an error message will be
/// printed and execution of the programme will be terminated with
/// the signal specified by `errorCode`. The specified error message
/// can contain optional format specifiers as used in the `printf()`
/// function, in which case additional arguments need to be sup-
/// plied that will be printed as part of the message.
///
/// @param condition  Condition to be tested. If `true`, programme
///                   execution will be terminated with an error
///                   message.
/// @param errorCode  Integer value of the error code to be returned.
/// @param format     Message to be printed. This can contain optional
///                   format specifiers as used in the `printf()`
///                   function.
/// @param ...        Optional parameters to be printed as defined by
///                   the format specifiers, if present.

void check_condition(const bool condition, const int errorCode, const char *format, ...)
{
	if(condition)
	{
		va_list args;
		va_start(args, format);
		fprintf(stderr, "\n\033[31mERROR: ");
		vfprintf(stderr, format, args);
		fprintf(stderr, "\n       Terminating with error code %d.\033[0m\n\n", errorCode);
		va_end(args);
		exit(errorCode);
	}
	return;
}



/// @brief Check if pointer is `NULL`
///
/// This function will check if the supplied pointer is `NULL`
/// and terminate the current process in this case. Otherwise,
/// the function will do nothing.
///
/// @param ptr  Pointer to be checked.

void check_null(const void *ptr)
{
	check_condition(ptr == NULL, ERR_NULL_PTR, "NULL pointer encountered.");
	return;
}



/// @brief Display progress bar
///
/// Displays a progress bar showing the current progress relative
/// to the maximum possible progress. The progress bar can be
/// updated by calling this function repeatedly until
/// `progress == maximum`, in which case the progress is shown as 100%,
/// and a newline character will be printed to end the progress bar
/// update. No other output must occur in between the first and last
/// call to this function, as otherwise the progress bar would be
/// broken over onto a new line.
///
/// @param text      Text to appear in front of the progress bar.
/// @param progress  Progress value relative to maximum.
/// @param maximum   Maximum possible progress value.

void show_progress_bar(const char *text, const size_t progress, const size_t maximum)
{
	// Sanity checks
	if(!maximum || maximum < progress) return;
	
	const size_t size = 50;
	const size_t cur = size * progress / maximum;
	const bool success = (progress < maximum);
	size_t i;
	
	if(progress < maximum) printf("  %s |\033[33m", text);
	else printf("  %s |\033[32m", text);
	for(i = 0; i < cur; ++i) printf("=");
	if(success) for(i = cur; i < size; ++i) printf(" ");
	printf("\033[0m| %zu%%\r", 100 * progress / maximum);
	if(!success) printf("\n\n");
	fflush(stdout);
	
	return;
}



/// @brief Print horizontal ruler
///
/// Prints a coloured horizontal ruler. This can be used as a separator
/// between sections of output messages.

void show_horizontal_ruler(void)
{
	fprintf(stdout, "\033[36m____________________________________________________________________________\033[0m\n\n");
	return;
}



/// @brief Get string representation of current time
///
/// The function will fill the supplied buffer with a string
/// representation of the current time in the format specified by the
/// `format` argument. The format specifier must follow the same rules
/// as for the `strftime()` function of the C standard library. It is
/// up to the caller to ensure that the buffer is large enough to be
/// able to hold the full date and time string.
///
/// @param buffer  Buffer to hold data and time string.
/// @param size    Size of the buffer.
/// @param format  Format of the output (see `strftime()`).

void get_current_time(char *buffer, const size_t size, const char *format)
{
	time_t current_time = time(NULL);
	strftime(buffer, size, format, gmtime(&current_time));
	return;
}



/// @brief Wrapper around `malloc()` and `calloc()`
///
/// Wrapper function for `malloc()` and `calloc()`. The function will
/// reserve memory for `n_blocks` elements of size `block_size` and
/// return a pointer of type `void` to the allocated memory. If memory
/// allocation fails, an error message will be printed and the current
/// process terminated.
///
/// @param mode        `MALLOC` for `malloc()` or `CALLOC` for `calloc()`.
/// @param n_blocks    Number of array elements to be stored.
/// @param block_size  Size of each array element.
///
/// @return Pointer to allocated memory.

void *memory(const int mode, const size_t n_blocks, const size_t block_size)
{
	check_condition(n_blocks == 0 || block_size == 0, ERR_MEM_ALLOC, "Cannot allocate memory block of size 0.");
	void *ptr = (mode == CALLOC) ? calloc(n_blocks, block_size) : malloc(n_blocks * block_size);
	check_condition(ptr == NULL, ERR_MEM_ALLOC, "Failed to allocate %f GB of memory.", (double)(n_blocks * block_size) / GIGABYTE);
	return ptr;
}



/// @brief Wrapper around `realloc()`
///
/// Wrapper function for `realloc()`. The function will reallocate
/// memory for `n_blocks` elements of size `block_size` and return
/// a pointer of type `void` to the allocated memory block. If memory
/// allocation fails, an error message will be printed and the current
/// process terminated.
///
/// @param ptr         Pointer to memory address to be reallocated.
/// @param n_blocks    Number of array elements to be stored.
/// @param block_size  Size of each array element.
///
/// @return Pointer to allocated memory.

void *memory_realloc(void *ptr, const size_t n_blocks, const size_t block_size)
{
	check_condition(n_blocks == 0 || block_size == 0, ERR_MEM_ALLOC, "Cannot reallocate memory block of size 0.");
	void *ptr2 = realloc(ptr, n_blocks * block_size);
	check_condition(ptr2 == NULL, ERR_MEM_ALLOC, "Failed to allocate %f GB of memory.", (double)(n_blocks * block_size) / GIGABYTE);
	return ptr2;
}



/// @brief Trim whitespace from C string
///
/// Trims a string by removing whitespace from the beginning and
/// end of the string. Whitespace will be any character that is
/// considered as space by the `isspace()` function of the standard
/// library.
///
/// @param str  C string to be trimmed.
///
/// @return Returns a pointer to the beginning of the trimmed string.
///
/// @note This will modify the original string and return a
/// pointer to a different position in the specified string. This
/// means that the original pointer must not be overwritten or
/// discarded as otherwise its memory allocation could not be freed
/// any more! Furthermore, the returned string pointer must not be
/// freed under any circumstances, as it points to memory already
/// allocated elsewhere!

char *trim_string(char *str)
{
	if(str != NULL)
	{
		// Trim leading whitespace
		while(isspace((unsigned char)*str)) ++str;
		
		// All whitespace?
		if(*str == 0)  return str;
		
		// Trim trailing whitespace
		char *end = str + strlen(str) - 1;
		while(end > str && isspace((unsigned char)*end)) --end;
		
		// Terminate string with NUL
		end[1] = '\0';
	}
	
	return str;
}



/// @brief Convert integer number to string
///
/// Function for converting the specified integer value into a
/// string of size `size` pointed to by `str`. The user will need
/// to ensure that the string is large enough to be able to hold the
/// result. If the string is too small, the value will be truncated.
///
/// @param str    String to hold the result.
/// @param size   Size of the string.
/// @param value  Integer value to convert.

void int_to_str(char *str, const size_t size, const long int value)
{
	snprintf(str, size, "%ld", value);
	return;
}



/// @brief Compare two strings
///
/// Function to compare if the first `needle_size` characters in
/// `haystack` are the same as `needle`. If either of the two strings
/// is `NULL` or empty or `needle_size` is greater than `haystack_size`
/// then the function will return `false`. This function is essentially
/// a wrapper around `strncmp()` from the standard library, the latter
/// being inadequate in itself due to being ill-defined.
///
/// @param needle        String to compare with
/// @param needle_size   Size of the string to compare with.
/// @param haystack      String to compare against.
/// @param haystack_size Size of the string to compare against.
///
/// @return Returns `true` if `haystack_size` is greater than or equal
///         to `needle_size` and the first `needle_size` characters of
///         `haystack` are equal to `needle`. Returns `false` otherwise.

bool str_n_cmp(const char *needle, const size_t needle_size, const char *haystack, const size_t haystack_size)
{
	if(needle == NULL || haystack == NULL || needle_size == 0 || haystack_size == 0 || needle_size > haystack_size) return false;
	return strncmp(needle, haystack, needle_size) == 0;
}



/// @brief Swap two values
///
/// Function for swapping two double-precision floating-point
/// values.
///
/// @param val1  Pointer to first value.
/// @param val2  Pointer to second value.

void swap(double *val1, double *val2)
{
	check_null(val1);
	check_null(val2);
	
	const double tmp = *val1;
	*val1 = *val2;
	*val2 = tmp;
	
	return;
}



/// @brief Return minimum of two values
///
/// Function for returning the smaller one of two integer values.
///
/// @param val1  First value.
/// @param val2  Second value.

size_t min_uint(const size_t val1, const size_t val2)
{
	return val1 < val2 ? val1 : val2;
}



/// @brief Return maximum of two values
///
/// Function for returning the larger one of two integer values.
///
/// @param val1  First value.
/// @param val2  Second value.

size_t max_uint(const size_t val1, const size_t val2)
{
	return val1 > val2 ? val1 : val2;
}



/// @brief Convert decimal degree to deg, min, sec
///
/// Function for converting decimal degrees into degrees, minutes
/// and seconds. This uses the same algorithm as in `degrees_to_dms`
/// from `astropy/coordinates/angle_formats.py`. The resulting values
/// for integral degrees, integral minutes and fractional seconds
/// will be stored in the variables pointed to by `deg`, `min` and
/// `sec`, respectively.
///
/// @param d    Decimal degree value to be converted.
/// @param deg  Pointer to variable for integral degrees.
/// @param min  Pointer to variable for integral minutes.
/// @param sec  Pointer to variable for fractional seconds.

void deg_to_dms(const double d, double *deg, double *min, double *sec)
{
	check_null(deg);
	check_null(min);
	check_null(sec);
	
	const double sign = copysign(1.0, d);
	const double frac_deg = modf(fabs(d), deg);
	const double frac_min = modf(frac_deg * 60.0, min);
	*sec = frac_min * 60.0;
	
	*deg = floor(sign * *deg);
	*min = sign * floor(*min);
	*sec = sign * *sec;
	
	return;
}



/// @brief Determine optimal plot tick mark interval
///
/// Function for automatically determining the optimal interval
/// between tick marks on a plot based on the specified plotting
/// range and the desired total number of tick marks. The interval
/// will be optimised such that approximately the right number of
/// tick marks will be spread across the specified range while
/// setting the tick mark intervals to either 1, 2, 5 or 10 times
/// 10^N, where N is an integer number. Values for `n` should be
/// in the range of about 3-6 for optimal results.
///
/// @param range  Plot range.
/// @param n      Desired number of tick marks.
///
/// @return Optimal tick mark interval.

double auto_tick(const double range, const size_t n)
{
	const double tick  = fabs(range) / n;
	const double tick2 = pow(10.0, floor(log10(tick)));
	
	const double dist1 = fabs(tick / tick2 -  1.0);
	const double dist2 = fabs(tick / tick2 -  2.0);
	const double dist3 = fabs(tick / tick2 -  5.0);
	const double dist4 = fabs(tick / tick2 - 10.0);
	
	if(dist1 < dist2)      return  1.0 * tick2;
	else if(dist2 < dist3) return  2.0 * tick2;
	else if(dist3 < dist4) return  5.0 * tick2;
	else                   return 10.0 * tick2;
}



/// @brief Write header of EPS file
///
/// Function for writing header information to an EPS file pointed
/// to by `fp`. The user can specify the title, creator and bounding
/// box of the file. In addition, a number of useful procedures
/// will be defined.
///
/// @param fp       File pointer
/// @param title    Title of the EPS document.
/// @param creator  Creator of the EPS file.
/// @param bbox     Bounding box of the form "xmin ymin xmax ymax".

void write_eps_header(FILE *fp, const char *title, const char *creator, const char *bbox)
{
	fprintf(fp, "%%!PS-Adobe-3.0 EPSF-3.0\n");
	fprintf(fp, "%%%%Title: %s\n", title);
	fprintf(fp, "%%%%Creator: %s\n", creator);
	fprintf(fp, "%%%%BoundingBox: %s\n", bbox);
	fprintf(fp, "%%%%EndComments\n");
	fprintf(fp, "/m {moveto} bind def\n");
	fprintf(fp, "/l {lineto} bind def\n");
	fprintf(fp, "/a {arc} bind def\n");
	fprintf(fp, "/af {arc fill} bind def\n");
	fprintf(fp, "/as {arc stroke} bind def\n");
	fprintf(fp, "/s {stroke} bind def\n");
	fprintf(fp, "/f {fill} bind def\n");
	fprintf(fp, "/rgb {setrgbcolor} bind def\n");
	fprintf(fp, "/np {newpath} bind def\n");
	fprintf(fp, "/cp {closepath} bind def\n");
	fprintf(fp, "/lw {setlinewidth} bind def\n");
	fprintf(fp, "/roman {/Helvetica findfont 12 scalefont setfont} bind def\n");
	fprintf(fp, "/greek {/Symbol findfont 12 scalefont setfont} bind def\n");
	fprintf(fp, "/ellipse {gsave /scf exch def /pa exch def /rmin exch def /rmaj exch def /posy exch def /posx exch def 0.5 setlinewidth newpath posx posy translate matrix currentmatrix 1 scf scale pa rotate 1 rmin rmaj div scale 0 0 rmaj 0 360 arc closepath setmatrix stroke grestore} bind def\n");
	return;
}



/// @brief Write footer of EPS file
///
/// @param fp  File pointer
///
/// Function for writing footer information to an EPS file pointed
/// to by `fp`. Combined with `write_eps_header()` this will create
/// a valid EPS file.

void write_eps_footer(FILE *fp)
{
	fprintf(fp, "showpage\n");
	fprintf(fp, "%%%%EndDocument\n");
	return;
}



/// @brief Write header of spectrum
///
/// @param fp                   File pointer
/// @param current_time_string  String containing the current time to be written to file
///
/// Function for writing header information to a text file pointed
/// to by `fp`. This is meant to provide the header for frequency
/// spectra created for each source.

void write_spectral_header(FILE *fp, const char *current_time_string)
{
	fprintf(fp, "# Integrated source spectrum\n");
	fprintf(fp, "# Creator: %s (%s)\n", SOFIA_VERSION_FULL, SOFIA_CREATION_DATE);
	fprintf(fp, "# Time:    %s\n", current_time_string);
	fprintf(fp, "#\n");
	fprintf(fp, "# Description of parameters:\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# - chan    Spectral channel number (zero-based).\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# - v_opt / v_rad / v_app\n");
	fprintf(fp, "#           Radial velocity corresponding to the channel number as\n");
	fprintf(fp, "#           described by the WCS information in the header. The suf-\n");
	fprintf(fp, "#           fix denotes optical, radio or apparent radial velocity,\n");
	fprintf(fp, "#           respectively.\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# - freq    Frequency corresponding to the channel number as described\n");
	fprintf(fp, "#           by the WCS information in the header.\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# - f_sum   Sum of flux density values of all spatial pixels covered\n");
	fprintf(fp, "#           by the source in that channel. If the unit is Jy then\n");
	fprintf(fp, "#           the flux density has already been corrected for the solid\n");
	fprintf(fp, "#           angle of the beam. If instead the unit is Jy/beam, you\n");
	fprintf(fp, "#           will need to manually divide by the beam area which, for\n");
	fprintf(fp, "#           Gaussian beams, will be\n");
	fprintf(fp, "#\n");
	fprintf(fp, "#             pi * a * b / (4 * ln(2))\n");
	fprintf(fp, "#\n");
	fprintf(fp, "#           where a and b are the major and minor axis of the beam in\n");
	fprintf(fp, "#           units of pixels.\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# - n_pix   Number of spatial pixels covered by the source in that\n");
	fprintf(fp, "#           channel. This can be used to determine the statistical\n");
	fprintf(fp, "#           uncertainty of the summed flux value. Again, this has\n");
	fprintf(fp, "#           not yet been corrected for any potential spatial correla-\n");
	fprintf(fp, "#           tion of pixels due to the beam solid angle.\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# Note that a WCS-related column will only be present if WCS conversion\n");
	fprintf(fp, "# was explicitly requested when running the pipeline.\n");
	fprintf(fp, "#\n");
	fprintf(fp, "# Header rows:\n");
	fprintf(fp, "#   1 = column number\n");
	fprintf(fp, "#   2 = parameter name\n");
	fprintf(fp, "#   3 = parameter unit\n");
	fprintf(fp, "#\n");
	
	return;
}




/// @brief Check native endianness of system
///
/// Function for checking the native endianness of the machine at run
/// time. Note that the result will only be correct on machines where
/// `sizeof(char) < sizeof(int)`.
///
/// @return Returns `true` on little-endian and `false` on big-endian
///         machines.

bool is_little_endian(void)
{
	const unsigned int n = 1U;
	return *((unsigned char *)&n) == 1U;
}



/// @brief Swap the byte order of a multi-byte word
///
/// Function for reversing the order of the bytes in a multi-byte
/// word provided as an array of `char` with given size. Only word
/// sizes of 2, 4 or 8 are currently supported. Note that this
/// function will only work correctly on systems where `CHAR_BIT`
/// is equal to 8. In addition, the built-in byte swap functions from
/// GCC are required.
///
/// @param word  Pointer to a multi-byte value.
/// @param size  Number of bytes used by word; must be 2, 4 or 8.

void swap_byte_order(char *word, const size_t size)
{
	if     (size == 2) *((uint16_t *)word) = __builtin_bswap16(*((uint16_t *)word));
	else if(size == 4) *((uint32_t *)word) = __builtin_bswap32(*((uint32_t *)word));
	else if(size == 8) *((uint64_t *)word) = __builtin_bswap64(*((uint64_t *)word));
	
	return;
}



/// @brief Bilinear interpolation
///
/// Function for carrying out bilinear interpolation of four data
/// values, `v11`, `v21`, `v12` and `v22`, at a relative position
/// specified by `dx` and `dy` (both running from 0 to 1).
///
/// @param v11  Data value at position (x, y) = (1, 1).
/// @param v21  Data value at position (x, y) = (2, 1).
/// @param v12  Data value at position (x, y) = (1, 2).
/// @param v22  Data value at position (x, y) = (2, 2).
/// @param dx   Relative x-position of interpolation point in the
///             range of 0 (x = 1) to 1 (x = 2).
/// @param dy   Relative y-position of interpolation point in the
///             range of 0 (y = 1) to 1 (y = 2).
///
/// @return Interpolated data value.

double interpolation(const double v11, const double v21, const double v12, const double v22, const double dx, const double dy)
{
	const double v1 = v11 + (v21 - v11) * dx;
	const double v2 = v12 + (v22 - v12) * dx;
	
	return v1 + (v2 - v1) * dy;
}



/// @brief Colour lookup table
///
/// Function for turning an integer value in the range of 0 to 255
/// into RGB values from a colour lookup table. The available colour
/// schemes are Gouldian, Viridis, Inferno, Plasma and two different
/// rainbow schemes.
///
/// @param value  Data value in the range of 0-255 to be converted
///               to RGB values.
/// @param r      Pointer for holding R (red) value.
/// @param g      Pointer for holding G (green) value.
/// @param b      Pointer for holding B (blue) value.
/// @param lut    Colour scheme to apply; can be `LUT_RAINBOW`,
///               `LUT_RAINBOW`, `LUT_GOULDIAN`, `LUT_VIRIDIS`,
///               `LUT_INFERNO` or `LUT_PLASMA`.

void lookup_table(unsigned int value, unsigned int *r, unsigned int *g, unsigned int *b, const int lut)
{
	if(value > 255) value = 255;  // Clip at 255
	
	const int lut_rainbow[] = {4, 0, 108, 4, 0, 111, 4, 0, 114, 4, 0, 117, 4, 0, 120, 4, 0, 123, 4, 0, 126, 4, 0, 129, 4, 0, 132, 5, 0, 135, 5, 0, 138, 5, 0, 141, 5, 0, 145, 5, 0, 148, 5, 0, 151, 5, 1, 154, 5, 1, 156, 5, 1, 159, 5, 2, 162, 6, 2, 165, 6, 3, 167, 6, 4, 170, 6, 6, 172, 7, 7, 175, 7, 9, 177, 8, 11, 179, 8, 13, 181, 9, 15, 183, 9, 17, 185, 10, 19, 187, 10, 21, 189, 11, 23, 191, 11, 24, 193, 12, 26, 195, 12, 28, 197, 12, 29, 199, 13, 31, 201, 13, 32, 203, 14, 34, 205, 14, 36, 207, 14, 37, 209, 15, 39, 210, 15, 40, 212, 15, 42, 214, 16, 43, 216, 16, 44, 218, 16, 46, 220, 16, 47, 222, 17, 49, 224, 17, 50, 226, 17, 52, 228, 17, 53, 230, 18, 55, 232, 18, 56, 233, 18, 58, 235, 19, 59, 237, 20, 61, 238, 20, 63, 239, 21, 65, 240, 23, 67, 240, 24, 69, 240, 25, 71, 239, 27, 74, 238, 28, 77, 237, 29, 80, 235, 30, 83, 232, 31, 86, 229, 31, 89, 226, 32, 92, 222, 31, 95, 218, 31, 98, 214, 29, 101, 210, 28, 104, 206, 26, 106, 202, 23, 109, 197, 20, 112, 193, 17, 115, 188, 13, 117, 184, 9, 120, 179, 7, 122, 174, 5, 125, 170, 6, 127, 165, 8, 129, 160, 12, 131, 155, 16, 133, 150, 21, 135, 144, 25, 137, 139, 29, 139, 133, 33, 141, 128, 36, 142, 122, 39, 144, 116, 42, 146, 110, 43, 148, 104, 45, 149, 98, 46, 151, 92, 47, 153, 86, 48, 155, 80, 48, 156, 74, 48, 158, 68, 49, 160, 62, 49, 161, 56, 50, 163, 50, 51, 164, 44, 53, 166, 39, 55, 167, 34, 57, 169, 29, 60, 170, 25, 63, 171, 21, 67, 173, 17, 70, 174, 14, 74, 175, 12, 78, 176, 10, 82, 177, 8, 86, 178, 8, 90, 179, 7, 93, 180, 6, 97, 181, 6, 101, 182, 6, 104, 183, 6, 108, 184, 6, 111, 186, 5, 115, 187, 5, 118, 188, 5, 122, 189, 5, 125, 190, 5, 128, 191, 5, 131, 192, 5, 135, 193, 5, 138, 194, 4, 141, 195, 4, 144, 196, 4, 147, 197, 4, 150, 198, 4, 154, 199, 4, 157, 200, 4, 160, 201, 4, 163, 202, 4, 166, 203, 3, 169, 204, 3, 172, 205, 3, 175, 206, 3, 178, 207, 3, 181, 208, 3, 184, 209, 3, 187, 210, 3, 190, 211, 2, 193, 212, 2, 196, 213, 2, 199, 214, 2, 202, 215, 2, 205, 216, 2, 208, 217, 2, 211, 217, 2, 214, 218, 2, 217, 219, 2, 220, 220, 2, 223, 221, 2, 225, 222, 2, 228, 222, 2, 231, 223, 2, 234, 223, 2, 236, 223, 2, 238, 223, 2, 240, 222, 3, 242, 222, 3, 244, 221, 4, 245, 220, 5, 247, 218, 5, 248, 217, 6, 248, 215, 7, 249, 214, 7, 250, 212, 8, 250, 210, 9, 250, 208, 10, 250, 206, 11, 251, 204, 11, 251, 202, 12, 251, 200, 13, 251, 198, 13, 251, 196, 14, 251, 194, 14, 251, 192, 15, 251, 190, 15, 251, 188, 16, 252, 186, 16, 252, 184, 17, 252, 182, 17, 252, 180, 18, 252, 178, 18, 252, 176, 19, 252, 174, 19, 252, 172, 19, 252, 169, 20, 252, 167, 20, 252, 165, 20, 252, 163, 21, 252, 161, 21, 252, 159, 21, 252, 157, 21, 252, 154, 21, 252, 152, 22, 252, 150, 22, 252, 148, 22, 252, 145, 22, 252, 143, 21, 252, 141, 21, 252, 138, 21, 252, 136, 21, 252, 134, 20, 252, 131, 20, 253, 128, 20, 253, 126, 19, 253, 123, 19, 253, 121, 19, 253, 118, 18, 254, 115, 18, 254, 112, 17, 254, 110, 17, 254, 107, 17, 254, 104, 16, 254, 101, 16, 254, 98, 16, 254, 95, 15, 254, 91, 15, 254, 88, 15, 254, 85, 14, 254, 81, 14, 254, 78, 14, 254, 74, 14, 254, 71, 14, 254, 67, 13, 253, 63, 13, 253, 60, 13, 252, 56, 13, 251, 53, 13, 250, 50, 13, 249, 47, 13, 248, 44, 13, 246, 41, 13, 245, 39, 13, 243, 36, 13, 241, 34, 13, 240, 32, 13, 238, 31, 13, 236, 29, 13, 234, 27, 13, 232, 25, 13, 230, 23, 13, 228, 22, 13, 226, 20, 13, 224, 18, 13, 222, 16, 13, 220, 13, 13, 219, 11, 13, 217, 8, 13, 215, 5, 13};
	const int lut_gouldian[] = {48, 48, 48, 49, 49, 51, 50, 49, 53, 51, 49, 56, 52, 50, 59, 53, 50, 61, 54, 50, 64, 54, 51, 66, 55, 51, 69, 56, 51, 71, 57, 52, 74, 57, 52, 76, 58, 52, 79, 59, 53, 81, 59, 53, 84, 60, 54, 86, 60, 54, 89, 61, 54, 91, 61, 55, 94, 62, 55, 96, 62, 55, 99, 63, 56, 101, 63, 56, 104, 64, 57, 106, 64, 57, 108, 64, 57, 111, 65, 58, 113, 65, 58, 116, 65, 59, 118, 66, 59, 120, 66, 60, 123, 66, 60, 125, 66, 61, 127, 66, 61, 130, 67, 62, 132, 67, 62, 134, 67, 63, 137, 67, 63, 139, 67, 64, 141, 67, 64, 143, 67, 65, 145, 67, 65, 147, 67, 66, 150, 67, 66, 152, 67, 67, 154, 67, 67, 156, 67, 68, 158, 67, 69, 160, 67, 69, 162, 66, 70, 164, 66, 71, 166, 66, 71, 168, 66, 72, 169, 66, 73, 171, 66, 73, 173, 65, 74, 175, 65, 75, 176, 65, 75, 178, 65, 76, 180, 64, 77, 181, 64, 78, 183, 64, 78, 184, 63, 79, 186, 63, 80, 187, 63, 81, 188, 62, 82, 190, 62, 83, 191, 61, 83, 192, 61, 84, 193, 61, 85, 194, 60, 86, 195, 60, 87, 196, 59, 88, 197, 59, 89, 198, 58, 90, 198, 58, 91, 199, 58, 92, 200, 57, 93, 200, 57, 94, 200, 56, 96, 201, 55, 97, 201, 55, 98, 201, 54, 99, 201, 54, 100, 200, 53, 101, 200, 52, 103, 200, 52, 104, 199, 51, 105, 198, 50, 107, 197, 49, 108, 196, 48, 110, 195, 47, 111, 193, 46, 112, 192, 45, 114, 190, 43, 116, 187, 42, 117, 185, 41, 119, 183, 39, 120, 181, 38, 122, 179, 37, 123, 176, 36, 124, 174, 36, 126, 172, 35, 127, 170, 34, 128, 168, 34, 130, 166, 34, 131, 164, 34, 132, 161, 34, 133, 159, 34, 134, 157, 35, 136, 155, 36, 137, 153, 36, 138, 151, 37, 139, 149, 38, 140, 147, 40, 141, 145, 41, 142, 143, 42, 143, 141, 44, 144, 139, 45, 145, 137, 47, 146, 135, 49, 147, 133, 51, 148, 131, 53, 149, 129, 55, 150, 127, 57, 151, 125, 59, 152, 123, 61, 152, 121, 63, 153, 120, 66, 154, 118, 68, 155, 116, 70, 156, 114, 73, 157, 112, 75, 157, 110, 78, 158, 108, 80, 159, 106, 83, 159, 104, 85, 160, 103, 88, 161, 101, 91, 162, 99, 93, 162, 97, 96, 163, 95, 99, 163, 93, 102, 164, 91, 105, 165, 89, 108, 165, 87, 111, 166, 86, 113, 166, 84, 116, 167, 82, 119, 167, 80, 122, 168, 78, 124, 168, 76, 127, 169, 74, 130, 169, 72, 132, 170, 71, 135, 170, 69, 137, 171, 67, 140, 171, 65, 143, 172, 63, 145, 172, 61, 148, 173, 59, 150, 173, 58, 152, 174, 56, 155, 174, 54, 157, 174, 52, 160, 175, 50, 162, 175, 48, 165, 176, 46, 167, 176, 45, 170, 176, 43, 172, 177, 41, 175, 177, 39, 177, 178, 37, 180, 178, 36, 182, 178, 34, 185, 179, 32, 187, 179, 30, 190, 179, 29, 192, 179, 27, 195, 180, 25, 197, 180, 24, 200, 180, 23, 203, 180, 21, 205, 181, 20, 208, 181, 19, 211, 181, 19, 213, 181, 18, 216, 181, 18, 219, 181, 18, 221, 182, 18, 224, 182, 19, 226, 182, 19, 228, 182, 19, 230, 183, 19, 232, 183, 19, 233, 184, 20, 235, 184, 20, 236, 185, 20, 238, 186, 20, 239, 186, 20, 240, 187, 20, 241, 188, 20, 242, 188, 20, 243, 189, 20, 244, 190, 20, 245, 191, 20, 246, 192, 20, 247, 193, 20, 247, 193, 20, 248, 194, 20, 249, 195, 20, 249, 196, 20, 250, 197, 20, 250, 198, 20, 251, 199, 20, 251, 200, 20, 252, 201, 20, 252, 202, 20, 253, 203, 19, 253, 204, 19, 253, 205, 19, 253, 207, 19, 254, 208, 19, 254, 209, 19, 254, 210, 19, 254, 211, 19, 254, 212, 18, 254, 213, 18, 255, 214, 18, 255, 216, 18, 255, 217, 18, 255, 218, 18, 255, 219, 17, 255, 220, 17, 255, 221, 17, 255, 223, 17, 254, 224, 16, 254, 225, 16, 254, 226, 16, 254, 227, 16, 254, 229, 15, 254, 230, 15, 254, 231, 15, 253, 232, 15, 253, 234, 14, 253, 235, 14, 253, 236, 14, 252, 237, 13, 252, 239, 13, 252, 240, 13, 251, 241, 12, 251, 242, 12, 250, 244, 12, 250, 245, 11, 250, 246, 11, 249, 247, 10, 249, 249, 10};
	const int lut_viridis[] = {68, 1, 84, 68, 2, 86, 69, 4, 87, 69, 5, 89, 70, 7, 90, 70, 8, 92, 70, 10, 93, 70, 11, 94, 71, 13, 96, 71, 14, 97, 71, 16, 99, 71, 17, 100, 71, 19, 101, 72, 20, 103, 72, 22, 104, 72, 23, 105, 72, 24, 106, 72, 26, 108, 72, 27, 109, 72, 28, 110, 72, 29, 111, 72, 31, 112, 72, 32, 113, 72, 33, 115, 72, 35, 116, 72, 36, 117, 72, 37, 118, 72, 38, 119, 72, 40, 120, 72, 41, 121, 71, 42, 122, 71, 44, 122, 71, 45, 123, 71, 46, 124, 71, 47, 125, 70, 48, 126, 70, 50, 126, 70, 51, 127, 70, 52, 128, 69, 53, 129, 69, 55, 129, 69, 56, 130, 68, 57, 131, 68, 58, 131, 68, 59, 132, 67, 61, 132, 67, 62, 133, 66, 63, 133, 66, 64, 134, 66, 65, 134, 65, 66, 135, 65, 68, 135, 64, 69, 136, 64, 70, 136, 63, 71, 136, 63, 72, 137, 62, 73, 137, 62, 74, 137, 62, 76, 138, 61, 77, 138, 61, 78, 138, 60, 79, 138, 60, 80, 139, 59, 81, 139, 59, 82, 139, 58, 83, 139, 58, 84, 140, 57, 85, 140, 57, 86, 140, 56, 88, 140, 56, 89, 140, 55, 90, 140, 55, 91, 141, 54, 92, 141, 54, 93, 141, 53, 94, 141, 53, 95, 141, 52, 96, 141, 52, 97, 141, 51, 98, 141, 51, 99, 141, 50, 100, 142, 50, 101, 142, 49, 102, 142, 49, 103, 142, 49, 104, 142, 48, 105, 142, 48, 106, 142, 47, 107, 142, 47, 108, 142, 46, 109, 142, 46, 110, 142, 46, 111, 142, 45, 112, 142, 45, 113, 142, 44, 113, 142, 44, 114, 142, 44, 115, 142, 43, 116, 142, 43, 117, 142, 42, 118, 142, 42, 119, 142, 42, 120, 142, 41, 121, 142, 41, 122, 142, 41, 123, 142, 40, 124, 142, 40, 125, 142, 39, 126, 142, 39, 127, 142, 39, 128, 142, 38, 129, 142, 38, 130, 142, 38, 130, 142, 37, 131, 142, 37, 132, 142, 37, 133, 142, 36, 134, 142, 36, 135, 142, 35, 136, 142, 35, 137, 142, 35, 138, 141, 34, 139, 141, 34, 140, 141, 34, 141, 141, 33, 142, 141, 33, 143, 141, 33, 144, 141, 33, 145, 140, 32, 146, 140, 32, 146, 140, 32, 147, 140, 31, 148, 140, 31, 149, 139, 31, 150, 139, 31, 151, 139, 31, 152, 139, 31, 153, 138, 31, 154, 138, 30, 155, 138, 30, 156, 137, 30, 157, 137, 31, 158, 137, 31, 159, 136, 31, 160, 136, 31, 161, 136, 31, 161, 135, 31, 162, 135, 32, 163, 134, 32, 164, 134, 33, 165, 133, 33, 166, 133, 34, 167, 133, 34, 168, 132, 35, 169, 131, 36, 170, 131, 37, 171, 130, 37, 172, 130, 38, 173, 129, 39, 173, 129, 40, 174, 128, 41, 175, 127, 42, 176, 127, 44, 177, 126, 45, 178, 125, 46, 179, 124, 47, 180, 124, 49, 181, 123, 50, 182, 122, 52, 182, 121, 53, 183, 121, 55, 184, 120, 56, 185, 119, 58, 186, 118, 59, 187, 117, 61, 188, 116, 63, 188, 115, 64, 189, 114, 66, 190, 113, 68, 191, 112, 70, 192, 111, 72, 193, 110, 74, 193, 109, 76, 194, 108, 78, 195, 107, 80, 196, 106, 82, 197, 105, 84, 197, 104, 86, 198, 103, 88, 199, 101, 90, 200, 100, 92, 200, 99, 94, 201, 98, 96, 202, 96, 99, 203, 95, 101, 203, 94, 103, 204, 92, 105, 205, 91, 108, 205, 90, 110, 206, 88, 112, 207, 87, 115, 208, 86, 117, 208, 84, 119, 209, 83, 122, 209, 81, 124, 210, 80, 127, 211, 78, 129, 211, 77, 132, 212, 75, 134, 213, 73, 137, 213, 72, 139, 214, 70, 142, 214, 69, 144, 215, 67, 147, 215, 65, 149, 216, 64, 152, 216, 62, 155, 217, 60, 157, 217, 59, 160, 218, 57, 162, 218, 55, 165, 219, 54, 168, 219, 52, 170, 220, 50, 173, 220, 48, 176, 221, 47, 178, 221, 45, 181, 222, 43, 184, 222, 41, 186, 222, 40, 189, 223, 38, 192, 223, 37, 194, 223, 35, 197, 224, 33, 200, 224, 32, 202, 225, 31, 205, 225, 29, 208, 225, 28, 210, 226, 27, 213, 226, 26, 216, 226, 25, 218, 227, 25, 221, 227, 24, 223, 227, 24, 226, 228, 24, 229, 228, 25, 231, 228, 25, 234, 229, 26, 236, 229, 27, 239, 229, 28, 241, 229, 29, 244, 230, 30, 246, 230, 32, 248, 230, 33, 251, 231, 35, 253, 231, 37};
	const int lut_inferno[] = {0, 0, 4, 1, 0, 5, 1, 1, 6, 1, 1, 8, 2, 1, 10, 2, 2, 12, 2, 2, 14, 3, 2, 16, 4, 3, 18, 4, 3, 20, 5, 4, 23, 6, 4, 25, 7, 5, 27, 8, 5, 29, 9, 6, 31, 10, 7, 34, 11, 7, 36, 12, 8, 38, 13, 8, 41, 14, 9, 43, 16, 9, 45, 17, 10, 48, 18, 10, 50, 20, 11, 52, 21, 11, 55, 22, 11, 57, 24, 12, 60, 25, 12, 62, 27, 12, 65, 28, 12, 67, 30, 12, 69, 31, 12, 72, 33, 12, 74, 35, 12, 76, 36, 12, 79, 38, 12, 81, 40, 11, 83, 41, 11, 85, 43, 11, 87, 45, 11, 89, 47, 10, 91, 49, 10, 92, 50, 10, 94, 52, 10, 95, 54, 9, 97, 56, 9, 98, 57, 9, 99, 59, 9, 100, 61, 9, 101, 62, 9, 102, 64, 10, 103, 66, 10, 104, 68, 10, 104, 69, 10, 105, 71, 11, 106, 73, 11, 106, 74, 12, 107, 76, 12, 107, 77, 13, 108, 79, 13, 108, 81, 14, 108, 82, 14, 109, 84, 15, 109, 85, 15, 109, 87, 16, 110, 89, 16, 110, 90, 17, 110, 92, 18, 110, 93, 18, 110, 95, 19, 110, 97, 19, 110, 98, 20, 110, 100, 21, 110, 101, 21, 110, 103, 22, 110, 105, 22, 110, 106, 23, 110, 108, 24, 110, 109, 24, 110, 111, 25, 110, 113, 25, 110, 114, 26, 110, 116, 26, 110, 117, 27, 110, 119, 28, 109, 120, 28, 109, 122, 29, 109, 124, 29, 109, 125, 30, 109, 127, 30, 108, 128, 31, 108, 130, 32, 108, 132, 32, 107, 133, 33, 107, 135, 33, 107, 136, 34, 106, 138, 34, 106, 140, 35, 105, 141, 35, 105, 143, 36, 105, 144, 37, 104, 146, 37, 104, 147, 38, 103, 149, 38, 103, 151, 39, 102, 152, 39, 102, 154, 40, 101, 155, 41, 100, 157, 41, 100, 159, 42, 99, 160, 42, 99, 162, 43, 98, 163, 44, 97, 165, 44, 96, 166, 45, 96, 168, 46, 95, 169, 46, 94, 171, 47, 94, 173, 48, 93, 174, 48, 92, 176, 49, 91, 177, 50, 90, 179, 50, 90, 180, 51, 89, 182, 52, 88, 183, 53, 87, 185, 53, 86, 186, 54, 85, 188, 55, 84, 189, 56, 83, 191, 57, 82, 192, 58, 81, 193, 58, 80, 195, 59, 79, 196, 60, 78, 198, 61, 77, 199, 62, 76, 200, 63, 75, 202, 64, 74, 203, 65, 73, 204, 66, 72, 206, 67, 71, 207, 68, 70, 208, 69, 69, 210, 70, 68, 211, 71, 67, 212, 72, 66, 213, 74, 65, 215, 75, 63, 216, 76, 62, 217, 77, 61, 218, 78, 60, 219, 80, 59, 221, 81, 58, 222, 82, 56, 223, 83, 55, 224, 85, 54, 225, 86, 53, 226, 87, 52, 227, 89, 51, 228, 90, 49, 229, 92, 48, 230, 93, 47, 231, 94, 46, 232, 96, 45, 233, 97, 43, 234, 99, 42, 235, 100, 41, 235, 102, 40, 236, 103, 38, 237, 105, 37, 238, 106, 36, 239, 108, 35, 239, 110, 33, 240, 111, 32, 241, 113, 31, 241, 115, 29, 242, 116, 28, 243, 118, 27, 243, 120, 25, 244, 121, 24, 245, 123, 23, 245, 125, 21, 246, 126, 20, 246, 128, 19, 247, 130, 18, 247, 132, 16, 248, 133, 15, 248, 135, 14, 248, 137, 12, 249, 139, 11, 249, 140, 10, 249, 142, 9, 250, 144, 8, 250, 146, 7, 250, 148, 7, 251, 150, 6, 251, 151, 6, 251, 153, 6, 251, 155, 6, 251, 157, 7, 252, 159, 7, 252, 161, 8, 252, 163, 9, 252, 165, 10, 252, 166, 12, 252, 168, 13, 252, 170, 15, 252, 172, 17, 252, 174, 18, 252, 176, 20, 252, 178, 22, 252, 180, 24, 251, 182, 26, 251, 184, 29, 251, 186, 31, 251, 188, 33, 251, 190, 35, 250, 192, 38, 250, 194, 40, 250, 196, 42, 250, 198, 45, 249, 199, 47, 249, 201, 50, 249, 203, 53, 248, 205, 55, 248, 207, 58, 247, 209, 61, 247, 211, 64, 246, 213, 67, 246, 215, 70, 245, 217, 73, 245, 219, 76, 244, 221, 79, 244, 223, 83, 244, 225, 86, 243, 227, 90, 243, 229, 93, 242, 230, 97, 242, 232, 101, 242, 234, 105, 241, 236, 109, 241, 237, 113, 241, 239, 117, 241, 241, 121, 242, 242, 125, 242, 244, 130, 243, 245, 134, 243, 246, 138, 244, 248, 142, 245, 249, 146, 246, 250, 150, 248, 251, 154, 249, 252, 157, 250, 253, 161, 252, 255, 164};
	const int lut_plasma[] = {13, 8, 135, 16, 7, 136, 19, 7, 137, 22, 7, 138, 25, 6, 140, 27, 6, 141, 29, 6, 142, 32, 6, 143, 34, 6, 144, 36, 6, 145, 38, 5, 145, 40, 5, 146, 42, 5, 147, 44, 5, 148, 46, 5, 149, 47, 5, 150, 49, 5, 151, 51, 5, 151, 53, 4, 152, 55, 4, 153, 56, 4, 154, 58, 4, 154, 60, 4, 155, 62, 4, 156, 63, 4, 156, 65, 4, 157, 67, 3, 158, 68, 3, 158, 70, 3, 159, 72, 3, 159, 73, 3, 160, 75, 3, 161, 76, 2, 161, 78, 2, 162, 80, 2, 162, 81, 2, 163, 83, 2, 163, 85, 2, 164, 86, 1, 164, 88, 1, 164, 89, 1, 165, 91, 1, 165, 92, 1, 166, 94, 1, 166, 96, 1, 166, 97, 0, 167, 99, 0, 167, 100, 0, 167, 102, 0, 167, 103, 0, 168, 105, 0, 168, 106, 0, 168, 108, 0, 168, 110, 0, 168, 111, 0, 168, 113, 0, 168, 114, 1, 168, 116, 1, 168, 117, 1, 168, 119, 1, 168, 120, 1, 168, 122, 2, 168, 123, 2, 168, 125, 3, 168, 126, 3, 168, 128, 4, 168, 129, 4, 167, 131, 5, 167, 132, 5, 167, 134, 6, 166, 135, 7, 166, 136, 8, 166, 138, 9, 165, 139, 10, 165, 141, 11, 165, 142, 12, 164, 143, 13, 164, 145, 14, 163, 146, 15, 163, 148, 16, 162, 149, 17, 161, 150, 19, 161, 152, 20, 160, 153, 21, 159, 154, 22, 159, 156, 23, 158, 157, 24, 157, 158, 25, 157, 160, 26, 156, 161, 27, 155, 162, 29, 154, 163, 30, 154, 165, 31, 153, 166, 32, 152, 167, 33, 151, 168, 34, 150, 170, 35, 149, 171, 36, 148, 172, 38, 148, 173, 39, 147, 174, 40, 146, 176, 41, 145, 177, 42, 144, 178, 43, 143, 179, 44, 142, 180, 46, 141, 181, 47, 140, 182, 48, 139, 183, 49, 138, 184, 50, 137, 186, 51, 136, 187, 52, 136, 188, 53, 135, 189, 55, 134, 190, 56, 133, 191, 57, 132, 192, 58, 131, 193, 59, 130, 194, 60, 129, 195, 61, 128, 196, 62, 127, 197, 64, 126, 198, 65, 125, 199, 66, 124, 200, 67, 123, 201, 68, 122, 202, 69, 122, 203, 70, 121, 204, 71, 120, 204, 73, 119, 205, 74, 118, 206, 75, 117, 207, 76, 116, 208, 77, 115, 209, 78, 114, 210, 79, 113, 211, 81, 113, 212, 82, 112, 213, 83, 111, 213, 84, 110, 214, 85, 109, 215, 86, 108, 216, 87, 107, 217, 88, 106, 218, 90, 106, 218, 91, 105, 219, 92, 104, 220, 93, 103, 221, 94, 102, 222, 95, 101, 222, 97, 100, 223, 98, 99, 224, 99, 99, 225, 100, 98, 226, 101, 97, 226, 102, 96, 227, 104, 95, 228, 105, 94, 229, 106, 93, 229, 107, 93, 230, 108, 92, 231, 110, 91, 231, 111, 90, 232, 112, 89, 233, 113, 88, 233, 114, 87, 234, 116, 87, 235, 117, 86, 235, 118, 85, 236, 119, 84, 237, 121, 83, 237, 122, 82, 238, 123, 81, 239, 124, 81, 239, 126, 80, 240, 127, 79, 240, 128, 78, 241, 129, 77, 241, 131, 76, 242, 132, 75, 243, 133, 75, 243, 135, 74, 244, 136, 73, 244, 137, 72, 245, 139, 71, 245, 140, 70, 246, 141, 69, 246, 143, 68, 247, 144, 68, 247, 145, 67, 247, 147, 66, 248, 148, 65, 248, 149, 64, 249, 151, 63, 249, 152, 62, 249, 154, 62, 250, 155, 61, 250, 156, 60, 250, 158, 59, 251, 159, 58, 251, 161, 57, 251, 162, 56, 252, 163, 56, 252, 165, 55, 252, 166, 54, 252, 168, 53, 252, 169, 52, 253, 171, 51, 253, 172, 51, 253, 174, 50, 253, 175, 49, 253, 177, 48, 253, 178, 47, 253, 180, 47, 253, 181, 46, 254, 183, 45, 254, 184, 44, 254, 186, 44, 254, 187, 43, 254, 189, 42, 254, 190, 42, 254, 192, 41, 253, 194, 41, 253, 195, 40, 253, 197, 39, 253, 198, 39, 253, 200, 39, 253, 202, 38, 253, 203, 38, 252, 205, 37, 252, 206, 37, 252, 208, 37, 252, 210, 37, 251, 211, 36, 251, 213, 36, 251, 215, 36, 250, 216, 36, 250, 218, 36, 249, 220, 36, 249, 221, 37, 248, 223, 37, 248, 225, 37, 247, 226, 37, 247, 228, 37, 246, 230, 38, 246, 232, 38, 245, 233, 38, 245, 235, 39, 244, 237, 39, 243, 238, 39, 243, 240, 39, 242, 242, 39, 241, 244, 38, 241, 245, 37, 240, 247, 36, 240, 249, 33};
	const int lut_rainbow2[] = {0, 0, 192, 0, 4, 192, 0, 8, 192, 0, 12, 192, 0, 16, 192, 0, 20, 192, 0, 24, 192, 0, 28, 192, 0, 32, 192, 0, 36, 192, 0, 40, 192, 0, 44, 192, 0, 48, 192, 0, 52, 192, 0, 56, 192, 0, 60, 192, 0, 64, 192, 0, 68, 192, 0, 72, 192, 0, 76, 192, 0, 80, 192, 0, 84, 192, 0, 88, 192, 0, 92, 192, 0, 96, 192, 0, 100, 192, 0, 104, 192, 0, 108, 192, 0, 112, 192, 0, 116, 192, 0, 120, 192, 0, 124, 192, 0, 128, 192, 0, 132, 192, 0, 136, 192, 0, 140, 192, 0, 144, 192, 0, 148, 192, 0, 152, 192, 0, 156, 192, 0, 160, 192, 0, 164, 192, 0, 168, 192, 0, 172, 192, 0, 176, 192, 0, 180, 192, 0, 184, 192, 0, 188, 192, 0, 192, 192, 0, 196, 192, 0, 200, 192, 0, 204, 192, 0, 208, 192, 0, 212, 192, 0, 216, 192, 0, 220, 192, 0, 224, 192, 0, 228, 192, 0, 232, 192, 0, 236, 192, 0, 240, 192, 0, 244, 192, 0, 248, 192, 0, 252, 192, 0, 255, 192, 0, 255, 189, 0, 255, 186, 0, 255, 183, 0, 255, 180, 0, 255, 177, 0, 255, 174, 0, 255, 171, 0, 255, 168, 0, 255, 165, 0, 255, 162, 0, 255, 159, 0, 255, 156, 0, 255, 153, 0, 255, 150, 0, 255, 147, 0, 255, 144, 0, 255, 141, 0, 255, 138, 0, 255, 135, 0, 255, 132, 0, 255, 129, 0, 255, 126, 0, 255, 123, 0, 255, 120, 0, 255, 117, 0, 255, 114, 0, 255, 111, 0, 255, 108, 0, 255, 105, 0, 255, 102, 0, 255, 99, 0, 255, 96, 0, 255, 93, 0, 255, 90, 0, 255, 87, 0, 255, 84, 0, 255, 81, 0, 255, 78, 0, 255, 75, 0, 255, 72, 0, 255, 69, 0, 255, 66, 0, 255, 63, 0, 255, 60, 0, 255, 57, 0, 255, 54, 0, 255, 51, 0, 255, 48, 0, 255, 45, 0, 255, 42, 0, 255, 39, 0, 255, 36, 0, 255, 33, 0, 255, 30, 0, 255, 27, 0, 255, 24, 0, 255, 21, 0, 255, 18, 0, 255, 15, 0, 255, 12, 0, 255, 9, 0, 255, 6, 0, 255, 3, 0, 255, 0, 4, 255, 0, 8, 255, 0, 12, 255, 0, 16, 255, 0, 20, 255, 0, 24, 255, 0, 28, 255, 0, 32, 255, 0, 36, 255, 0, 40, 255, 0, 44, 255, 0, 48, 255, 0, 52, 255, 0, 56, 255, 0, 60, 255, 0, 64, 255, 0, 68, 255, 0, 72, 255, 0, 76, 255, 0, 80, 255, 0, 84, 255, 0, 88, 255, 0, 92, 255, 0, 96, 255, 0, 100, 255, 0, 104, 255, 0, 108, 255, 0, 112, 255, 0, 116, 255, 0, 120, 255, 0, 124, 255, 0, 128, 255, 0, 132, 255, 0, 136, 255, 0, 140, 255, 0, 144, 255, 0, 148, 255, 0, 152, 255, 0, 156, 255, 0, 160, 255, 0, 164, 255, 0, 168, 255, 0, 172, 255, 0, 176, 255, 0, 180, 255, 0, 184, 255, 0, 188, 255, 0, 192, 255, 0, 196, 255, 0, 200, 255, 0, 204, 255, 0, 208, 255, 0, 212, 255, 0, 216, 255, 0, 220, 255, 0, 224, 255, 0, 228, 255, 0, 232, 255, 0, 236, 255, 0, 240, 255, 0, 244, 255, 0, 248, 255, 0, 252, 255, 0, 255, 255, 0, 255, 251, 0, 255, 247, 0, 255, 243, 0, 255, 239, 0, 255, 235, 0, 255, 231, 0, 255, 227, 0, 255, 223, 0, 255, 219, 0, 255, 215, 0, 255, 211, 0, 255, 207, 0, 255, 203, 0, 255, 199, 0, 255, 195, 0, 255, 191, 0, 255, 187, 0, 255, 183, 0, 255, 179, 0, 255, 175, 0, 255, 171, 0, 255, 167, 0, 255, 163, 0, 255, 159, 0, 255, 155, 0, 255, 151, 0, 255, 147, 0, 255, 143, 0, 255, 139, 0, 255, 135, 0, 255, 131, 0, 255, 127, 0, 255, 123, 0, 255, 119, 0, 255, 115, 0, 255, 111, 0, 255, 107, 0, 255, 103, 0, 255, 99, 0, 255, 95, 0, 255, 91, 0, 255, 87, 0, 255, 83, 0, 255, 79, 0, 255, 75, 0, 255, 71, 0, 255, 67, 0, 255, 63, 0, 255, 59, 0, 255, 55, 0, 255, 51, 0, 255, 47, 0, 255, 43, 0, 255, 39, 0, 255, 35, 0, 255, 31, 0, 255, 27, 0, 255, 23, 0, 255, 19, 0, 255, 15, 0, 255, 11, 0, 255, 7, 0, 255, 3, 0};
	
	switch(lut)
	{
		case LUT_GOULDIAN:
			// Gouldian
			*r = lut_gouldian[value *= 3];
			*g = lut_gouldian[++value];
			*b = lut_gouldian[++value];
			break;
		
		case LUT_VIRIDIS:
			// Viridis
			*r = lut_viridis[value *= 3];
			*g = lut_viridis[++value];
			*b = lut_viridis[++value];
			break;
		
		case LUT_INFERNO:
			// Inferno
			*r = lut_inferno[value *= 3];
			*g = lut_inferno[++value];
			*b = lut_inferno[++value];
			break;
		
		case LUT_PLASMA:
			// Plasma
			*r = lut_plasma[value *= 3];
			*g = lut_plasma[++value];
			*b = lut_plasma[++value];
			break;
		
		case LUT_RAINBOW:
			// Rainbow
			*r = lut_rainbow[value *= 3];
			*g = lut_rainbow[++value];
			*b = lut_rainbow[++value];
			break;
		
		default:
			// Rainbow 2 (default)
			*r = lut_rainbow2[value *= 3];
			*g = lut_rainbow2[++value];
			*b = lut_rainbow2[++value];
			break;
	}
	
	return;
}
