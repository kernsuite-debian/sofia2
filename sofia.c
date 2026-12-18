// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (sofia.c) - Source Finding Application                       //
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


// NOTE: The SoFiA pipeline contains conditional code blocks depending
//       on whether the standard C/C++ version of the pipeline or the
//       Python bindings are to be built. Python-specific code segments
//       are enclosed in /* BEGIN Python */ and /* END Python */ comments
//       while C-specific code block are marked with /* BEGIN C */ and
//       /* END C */ comments to make them easy to locate in the source
//       code. The Python bindings use C++/pybind11.


// WARNING: The following is compiler-specific and
//          not part of the C standard library.
#ifdef _OPENMP
#include <omp.h>
#endif

#ifdef BUILD_PYTHON_BINDINGS /* BEGIN Python */
#include <pybind11/pybind11.h>
namespace py = pybind11;
#include <iostream>
#include <string>
#include <cstring>
#endif /* END Python */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#ifndef BUILD_PYTHON_BINDINGS /* BEGIN C */
#include <string.h>
#endif /* END C */

// WARNING: The following will only work on POSIX-compliant
//          systems, but is needed for mkdir() and opendir().
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>

// WARNING: The following will only work on POSIX-compliant
//          systems, but is needed for sysconf().
#include <unistd.h>

#include "src/common.h"
#include "src/Logger.h"
#include "src/Table.h"
#include "src/Path.h"
#include "src/Array_dbl.h"
#include "src/Array_siz.h"
#include "src/Map.h"
#include "src/Matrix.h"
#include "src/Parameter.h"
#include "src/Catalog.h"
#include "src/WCS.h"
#include "src/DataCube.h"
#include "src/LinkerPar.h"
#include "src/Help.h"


#define TIME_STRING_BUFFER_SIZE 64  // Size of buffer for storing date & time string.



// ----------------------------------------------------------------- //
// This file contains the actual SoFiA pipeline that will read user  //
// parameters and data files, call the requested processing modules  //
// and write out catalogues and images.                              //
// ----------------------------------------------------------------- //

#ifdef BUILD_PYTHON_BINDINGS /* BEGIN Python */
void run_pipeline(py::args &args)
#else  /* BEGIN C */
int main(int argc, char **argv)
#endif /* END Python, C */
{
	// ---------------------------- //
	// Set up logger for messages   //
	// ---------------------------- //
	
	Logger *logger = Logger_new(LOG_VERB_INFO);
	
	
	
#ifndef BUILD_PYTHON_BINDINGS /* BEGIN C */
	// ---------------------------- //
	// Check if help requested      //
	// ---------------------------- //
	
	if(argc > 1 && strcmp(argv[1], "-h") == 0)
	{
		Help *help = Help_new(false, logger);
		Help_print(help, argc > 2 ? argv[2] : NULL);
		Help_delete(help);
		return 0;
	}
#endif /* END C */
	
	
	
	// ---------------------------- //
	// Record starting time         //
	// ---------------------------- //
	
	const time_t start_time = time(NULL);
	const clock_t start_clock = clock();
	char buffer[TIME_STRING_BUFFER_SIZE];  // To store string representation of date and time.
	
	
	
	// ---------------------------- //
	// A few global definitions     //
	// ---------------------------- //
	
	const char *noise_stat_name[] = {"standard deviation", "median absolute deviation", "Gaussian fit to flux histogram", "mean", "median"};
	const char *flux_range_name[] = {"negative", "full", "positive"};
	double global_rms = 1.0;
#ifdef _OPENMP
	const int n_cpu_cores = omp_get_num_procs();
#endif
#if defined(_SC_PHYS_PAGES) && defined(_SC_PAGESIZE)
	const double ram_total = (double)sysconf(_SC_PHYS_PAGES) * (double)sysconf(_SC_PAGESIZE);
#endif
	
	
	
	// ---------------------------- //
	// Print basic information      //
	// ---------------------------- //
	
	Logger_show_status(logger, "Pipeline started");
	
	Logger_message(logger, true, "Software:  Source Finding Application (SoFiA)");
	Logger_message(logger, true, "Version:   %s (%s)", SOFIA_VERSION, SOFIA_CREATION_DATE);
#ifdef __cplusplus
	Logger_message(logger, true, "Compiler:  C++");
#else
	Logger_message(logger, true, "Compiler:  C");
#endif
#ifdef USING_AST_LIBRARY
	Logger_message(logger, true, "WCS:       AST");
#else
	Logger_message(logger, true, "WCS:       WCSLIB");
#endif
#ifdef INCLUDE_HDF5_SUPPORT
	Logger_message(logger, true, "HDF5:      enabled");
#else
	Logger_message(logger, true, "HDF5:      disabled");
#endif
#ifdef _OPENMP
	Logger_message(logger, true, "CPU:       %d %s available", n_cpu_cores, n_cpu_cores == 1 ? "thread" : "threads");
#else
	Logger_message(logger, true, "CPU:       OpenMP disabled");
#endif
#if defined(_SC_PHYS_PAGES) && defined(_SC_PAGESIZE)
	if(ram_total >= 0.0) Logger_message(logger, true, "Memory:    %.1f GB", ram_total / GIGABYTE);
#endif
	get_current_time(buffer, TIME_STRING_BUFFER_SIZE, "%Y-%m-%d");
	Logger_message(logger, true, "Date:      %s", buffer);
	get_current_time(buffer, TIME_STRING_BUFFER_SIZE, "%H:%M:%S");
	Logger_message(logger, true, "Time:      %s h UTC\n", buffer);
	
	
	
#ifndef BUILD_PYTHON_BINDINGS /* BEGIN C */
	// ---------------------------- //
	// Check command line arguments //
	// ---------------------------- //
	
	Logger_ensure(logger, argc >= 2, ERR_USER_INPUT, "Unexpected number of command line arguments.\nUsage: %s <parameter_file>\n       Type 'sofia -h' to access SoFiA's help system.", argv[0]);
#endif /* END C */
	
	
	
	// ---------------------------- //
	// Set default parameters       //
	// ---------------------------- //
	
	Logger_show_status(logger, "Loading parameter settings");
	
	Logger_message(logger, true, "Activating SoFiA default parameter settings.");
	
	Parameter *par = Parameter_new(logger);
	Parameter_default(par);
	
	
	
	// ---------------------------- //
	// Load user parameters         //
	// ---------------------------- //
	
#ifdef BUILD_PYTHON_BINDINGS /* BEGIN Python */
	for (auto &arg: args)
	{
		// Convert Python strings to C strings
		std::string cpp_arg = py::cast<std::string>(arg);
		const char* c_arg = cpp_arg.c_str();
		
		// Assume parameter is known
		bool unknown_parameter = false;
		
		// Leave .par file handling in case someone wants to use old interface
		if(strchr(c_arg, '=') == NULL)
		{
			// Load parameter file
			Logger_message(logger, true, "- Loading user parameter file: %s", c_arg);
			Parameter_load(par, c_arg, PARAMETER_UPDATE);
		}
		else
		{
			// Read command-line setting
			String *key = String_new("", logger);
			String *val = String_new("", logger);
			
			String_set_delim(key, c_arg, '=', true, true);
			String_set_delim(val, c_arg, '=', true, false);
#else /* BEGIN C */
	Logger_message(logger, true, "Loading user-specified parameters.");
	
	for(int i = 1; i < argc; ++i)
	{
		bool unknown_parameter = false;
		
		if(strchr(argv[i], '=') == NULL)
		{
			// Load parameter file
			Logger_message(logger, true, "- Loading user parameter file: %s", argv[i]);
			Parameter_load(par, argv[i], PARAMETER_UPDATE);
		}
		else
		{
			// Read command-line setting
			String *key = String_new("", logger);
			String *val = String_new("", logger);
			
			String_set_delim(key, argv[i], '=', true, true);
			String_set_delim(val, argv[i], '=', true, false);
#endif /* END Python, C */
			
			if(Parameter_exists(par, String_get(key), NULL))
			{
				Logger_message(logger, true, "- Setting parameter: %s = %s", String_get(key), String_get(val));
				Parameter_set(par, String_get(key), String_get(val));
			}
			else
			{
				unknown_parameter = true;
				
				// Deprecation warnings (also see Parameter.c)
				if(strcmp(String_get(key), "linker.keepNegative") == 0)
					Logger_warning(logger, true, "Parameter \'linker.keepNegative' replaced by\n         \'filter.discardNegative\' in SoFiA 2.6.38.");
				else if(strcmp(String_get(key), "reliability.minSNR") == 0)
					Logger_warning(logger, true, "Parameter \'reliability.minSNR' replaced by\n         \'filter.minSNR\' in SoFiA 2.6.38.");
				else if(strcmp(String_get(key), "reliability.minPixels") == 0)
					Logger_warning(logger, true, "Parameter \'reliability.minPixels' replaced by\n         \'filter.minPixels\' in SoFiA 2.6.38.");
				else if(strcmp(String_get(key), "reliability.plotExtra") == 0)
					Logger_warning(logger, true, "Parameter \'reliability.plotExtra' replaced by\n         \'output.writeDiagnosticPlot\' in SoFiA 2.6.38.");
				else if(strcmp(String_get(key), "output.marginCubelets") == 0)
					Logger_warning(logger, true, "Parameter \'output.marginCubelets' replaced by\n         \'output.marginCubeletsXY\' and \'output.marginCubeletsZ\'\n         in SoFiA 2.6.43.");
				else if(strcmp(String_get(key), "rippleFilter.enable") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.enable' replaced by\n         \'background.enable\' in SoFiA 2.6.54.");
				else if(strcmp(String_get(key), "rippleFilter.statistic") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.statistic' replaced by\n         \'background.statistic\' in SoFiA 2.6.54.");
				else if(strcmp(String_get(key), "rippleFilter.windowXY") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.windowXY' replaced by\n         \'background.windowXY\' in SoFiA 2.6.54.");
				else if(strcmp(String_get(key), "rippleFilter.windowZ") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.windowZ' replaced by\n         \'background.windowZ\' in SoFiA 2.6.54.");
				else if(strcmp(String_get(key), "rippleFilter.gridXY") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.gridXY' replaced by\n         \'background.gridXY\' in SoFiA 2.6.54.");
				else if(strcmp(String_get(key), "rippleFilter.gridZ") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.gridZ' replaced by\n         \'background.gridZ\' in SoFiA 2.6.54.");
				else if(strcmp(String_get(key), "rippleFilter.interpolate") == 0)
					Logger_warning(logger, true, "Parameter \'rippleFilter.interpolate' replaced by\n         \'background.interpolate\' in SoFiA 2.6.54.");
				else
					Logger_warning(logger, true, "Unknown parameter: \'%s\'.", String_get(key));
			}
			
			String_delete(key);
			String_delete(val);
		}
		
		Logger_ensure(logger, !unknown_parameter || !Parameter_get_bool(par, "pipeline.pedantic"), ERR_USER_INPUT, "Unknown parameter settings encountered. Please check\n       your input or change \'pipeline.pedantic\' to \'false\'.");
	}
	
	
	
	// ---------------------------- //
	// Set number of threads        //
	// ---------------------------- //
	
	#ifdef _OPENMP
		const int n_threads = Parameter_get_int(par, "pipeline.threads");
		if(n_threads > 0)
		{
			if(n_threads < n_cpu_cores)
			{
				omp_set_num_threads(n_threads);
				Logger_message(logger, true, "Using %d out of %d available CPU threads.\n", n_threads, n_cpu_cores);
			}
			else
			{
				omp_set_num_threads(n_cpu_cores);
				Logger_message(logger, true, "Using all %d available CPU threads.\n", n_cpu_cores);
			}
		}
		else
		{
			char *env_omp_num_threads = getenv("OMP_NUM_THREADS");
			Logger_message(logger, true, "Number of CPU threads controlled by OMP_NUM_THREADS = %s.\n", env_omp_num_threads == NULL ? "[undefined]" : env_omp_num_threads);
		}
	#else
		Logger_warning(logger, true, "Multi-threading is currently disabled. To enable it, please re-\n         compile SoFiA with the 'OMP=true' option.");
	#endif
	
	
	
	// ---------------------------- //
	// Extract important settings   //
	// ---------------------------- //
	
	const bool verbosity          = Parameter_get_bool(par, "pipeline.verbose");
	const bool use_region         = strlen(Parameter_get_str(par, "input.region"))      ? true : false;
	const bool use_gain           = strlen(Parameter_get_str(par, "input.gain"))        ? true : false;
	const bool use_noise          = strlen(Parameter_get_str(par, "input.noise"))       ? true : false;
	const bool use_weights        = strlen(Parameter_get_str(par, "input.weights"))     ? true : false;
	const bool use_pbeam          = strlen(Parameter_get_str(par, "input.primaryBeam")) ? true : false;
	const bool use_mask           = strlen(Parameter_get_str(par, "input.mask"))        ? true : false;
	const bool use_invert         = Parameter_get_bool(par, "input.invert");
	const bool use_flag_cube      = strlen(Parameter_get_str(par, "flag.cube"))         ? true : false;
	      bool use_flagging       = strlen(Parameter_get_str(par, "flag.region"))       ? true : false;
	const bool use_flag_cat       = strlen(Parameter_get_str(par, "flag.catalog"))      ? true : false;
	const bool autoflag_log       = Parameter_get_bool(par, "flag.log");
	const bool use_cont_sub       = Parameter_get_bool(par, "contsub.enable");
	const bool use_noise_scaling  = Parameter_get_bool(par, "scaleNoise.enable");
	const bool use_local_scaling  = (strcmp(Parameter_get_str(par, "scaleNoise.mode"), "local") == 0);
	const bool use_spat_scaling   = (strcmp(Parameter_get_str(par, "scaleNoise.mode"), "spatial") == 0);
	const bool use_sc_scaling     = Parameter_get_bool(par, "scaleNoise.scfind");
	const bool use_background     = Parameter_get_bool(par, "background.enable");
	const bool use_scfind         = Parameter_get_bool(par, "scfind.enable");
	const bool use_threshold      = Parameter_get_bool(par, "threshold.enable");
	const bool use_linker         = Parameter_get_bool(par, "linker.enable");
	const bool linker_pos_pix     = Parameter_get_bool(par, "linker.positivity");
	const bool use_reliability    = Parameter_get_bool(par, "reliability.enable");
	const bool use_rel_plot       = Parameter_get_bool(par, "reliability.plot");
	const bool use_rel_cat        = strlen(Parameter_get_str(par, "reliability.catalog")) ? true : false;
	const bool use_rel_debug      = Parameter_get_bool(par, "reliability.debug");
	const bool discard_negative   = Parameter_get_bool(par, "filter.discardNegative");
	const bool use_mask_dilation  = Parameter_get_bool(par, "dilation.enable");
	const bool use_parameteriser  = Parameter_get_bool(par, "parameter.enable");
	const bool use_wcs            = Parameter_get_bool(par, "parameter.wcs");
	const bool use_physical       = Parameter_get_bool(par, "parameter.physical");
	const bool use_pos_offset     = Parameter_get_bool(par, "parameter.offset");
	
	const bool write_ascii        = Parameter_get_bool(par, "output.writeCatASCII");
	const bool write_xml          = Parameter_get_bool(par, "output.writeCatXML");
	const bool write_sql          = Parameter_get_bool(par, "output.writeCatSQL");
	const bool write_karma        = Parameter_get_bool(par, "output.writeKarma");
	const bool write_noise        = Parameter_get_bool(par, "output.writeNoise");
	const bool write_filtered     = Parameter_get_bool(par, "output.writeFiltered");
	const bool write_mask         = Parameter_get_bool(par, "output.writeMask");
	const bool write_mask2d       = Parameter_get_bool(par, "output.writeMask2d");
	const bool write_rawmask      = Parameter_get_bool(par, "output.writeRawMask");
	const bool write_moments      = Parameter_get_bool(par, "output.writeMoments");
	const bool write_cubelets     = Parameter_get_bool(par, "output.writeCubelets");
	const bool write_logfile      = Parameter_get_bool(par, "output.writeLogFile");
	const bool write_diag_plot    = Parameter_get_bool(par, "output.writeDiagnosticPlot");
	const bool overwrite          = Parameter_get_bool(par, "output.overwrite");
	
	const double thresh_mom       = Parameter_get_flt(par,  "output.thresholdMom12");
	const double rel_threshold    = Parameter_get_flt(par,  "reliability.threshold");
	const double rel_snr_min      = Parameter_get_flt(par,  "filter.minSNR");
	const size_t rel_min_pix      = Parameter_get_int(par,  "filter.minPixels");
	
	unsigned int autoflag_mode = 0;
	if     (strcmp(Parameter_get_str(par, "flag.auto"), "channels") == 0) autoflag_mode = 1;
	else if(strcmp(Parameter_get_str(par, "flag.auto"), "pixels")   == 0) autoflag_mode = 2;
	else if(strcmp(Parameter_get_str(par, "flag.auto"), "true")     == 0) autoflag_mode = 3;
	
	unsigned int data_format = 0;
	if(strcmp(Parameter_get_str(par, "output.dataFormat"), "hdf5") == 0)
	{
		#ifdef INCLUDE_HDF5_SUPPORT
			data_format = 1;
		#else
			Logger_warning(logger, true, "HDF5 support disabled. Falling back to FITS format.\n         Recompile SoFiA with \'HDF5=true\' to enable HDF5 support.");
		#endif
	}
	
	// Statistic and range for noise measurement in
	// noise scaling, S+C finder and threshold finder
	noise_stat sn_statistic = NOISE_STAT_STD;
	if(strcmp(Parameter_get_str(par, "scaleNoise.statistic"), "mad") == 0) sn_statistic = NOISE_STAT_MAD;
	else if(strcmp(Parameter_get_str(par, "scaleNoise.statistic"), "gauss") == 0) sn_statistic = NOISE_STAT_GAUSS;
	
	int sn_range = 0;
	if(strcmp(Parameter_get_str(par, "scaleNoise.fluxRange"), "negative") == 0) sn_range = -1;
	else if(strcmp(Parameter_get_str(par, "scaleNoise.fluxRange"), "positive") == 0) sn_range = 1;
	
	noise_stat sc_statistic = NOISE_STAT_STD;
	if(strcmp(Parameter_get_str(par, "scfind.statistic"), "mad") == 0) sc_statistic = NOISE_STAT_MAD;
	else if(strcmp(Parameter_get_str(par, "scfind.statistic"), "gauss") == 0) sc_statistic = NOISE_STAT_GAUSS;
	
	int sc_range = 0;
	if(strcmp(Parameter_get_str(par, "scfind.fluxRange"), "negative") == 0) sc_range = -1;
	else if(strcmp(Parameter_get_str(par, "scfind.fluxRange"), "positive") == 0) sc_range = 1;
	
	noise_stat tf_statistic = NOISE_STAT_STD;
	if(strcmp(Parameter_get_str(par, "threshold.statistic"), "mad") == 0) tf_statistic = NOISE_STAT_MAD;
	else if(strcmp(Parameter_get_str(par, "threshold.statistic"), "gauss") == 0) tf_statistic = NOISE_STAT_GAUSS;
	
	int tf_range = 0;
	if(strcmp(Parameter_get_str(par, "threshold.fluxRange"), "negative") == 0) tf_range = -1;
	else if(strcmp(Parameter_get_str(par, "threshold.fluxRange"), "positive") == 0) tf_range = 1;
	
	// Background filter statistic
	noise_stat background_filter_statistic = NOISE_STAT_MEDIAN;
	if(strcmp(Parameter_get_str(par, "background.statistic"), "mean") == 0) background_filter_statistic = NOISE_STAT_MEAN;
	
	// Noise and weights sanity check
	if((use_noise && use_weights) || (use_noise && use_pbeam) || (use_pbeam && use_weights)) Logger_warning(logger, true, "Applying weights, beam and/or noise cube simultaneously.");
	
	// Negative detections sanity check
	Logger_ensure(logger, (discard_negative || !use_reliability), ERR_USER_INPUT, "With the reliability filter enabled, negative detections would always\n       be discarded irrespective of the value of filter.discardNegative!\n       Please set filter.discardNegative = true or disable reliability\n       filtering.");
	Logger_ensure(logger, !(linker_pos_pix && use_reliability), ERR_USER_INPUT, "With linker.positivity = true, there would be no negative\n       detections for the reliability filter to work on. Please either\n       disable the reliability filter or set linker.positivity = false.");
	
	// Update verbosity level of logger
	Logger_set_verbosity(logger, verbosity ? LOG_VERB_FULL : LOG_VERB_INFO);
	
	// Linker sanity check
	//Logger_ensure(logger, use_linker || write_noise || write_filtered || write_rawmask, ERR_USER_INPUT, "When disabling the linker, you will want to write either the\n       noise cube, the filtered cube or the raw mask, as otherwise\n       no output would be produced at all.");
	
	// Print parameterisation warning
	if(use_parameteriser && use_physical)
	{
		Logger_warning(logger, true,  "┌──────────────────────────────────────────────────────────┐\n"
		"         │ You have set parameter.physical = true. SoFiA will try   │\n"
		"         │ to convert some parameters to physical units under the   │\n"
		"         │ following fundamental assumptions:                       │\n"
		"         │                                                          │\n"
		"         │  * The beam information in the FITS header (BMAJ, BMIN)  │\n"
		"         │    is correct and accurate across the entire data cube.  │\n"
		"         │                                                          │\n"
		"         │  * The spectral channels of the data cube are uncorrela- │\n"
		"         │    ted, i.e. spectral resolution equals channel width.   │\n"
		"         │                                                          │\n"
		"         │ Should any of these assumptions be incorrect then the    │\n"
		"         │ measurement of parameters such as flux or line width may │\n"
		"         │ be wrong. Note that SoFiA will in principle not correct  │\n"
		"         │ line widths for any form of instrumental broadening.     │\n"
		"         └──────────────────────────────────────────────────────────┘\n");
	}
	
	
	
	// ---------------------------- //
	// Define file names and paths  //
	// ---------------------------- //
	
	const char *base_dir  = Parameter_get_str(par, "output.directory");
	const char *base_name = Parameter_get_str(par, "output.filename");
	
	// Create input paths
	Path *path_data_in    = Path_new(logger);
	Path *path_gain_in    = Path_new(logger);
	Path *path_noise_in   = Path_new(logger);
	Path *path_weights_in = Path_new(logger);
	Path *path_pbeam_in   = Path_new(logger);
	Path *path_mask_in    = Path_new(logger);
	Path *path_flag_cat   = Path_new(logger);
	Path *path_flag_cube  = Path_new(logger);
	
	// Set up input paths
	                  Path_set(path_data_in,    Parameter_get_str(par, "input.data"));
	if(use_gain)      Path_set(path_gain_in,    Parameter_get_str(par, "input.gain"));
	if(use_noise)     Path_set(path_noise_in,   Parameter_get_str(par, "input.noise"));
	if(use_weights)   Path_set(path_weights_in, Parameter_get_str(par, "input.weights"));
	if(use_pbeam)     Path_set(path_pbeam_in,   Parameter_get_str(par, "input.primaryBeam"));
	if(use_mask)      Path_set(path_mask_in,    Parameter_get_str(par, "input.mask"));
	if(use_flag_cat)  Path_set(path_flag_cat,   Parameter_get_str(par, "flag.catalog"));
	if(use_flag_cube) Path_set(path_flag_cube,  Parameter_get_str(par, "flag.cube"));
	
	// Choose appropriate output file and directory names depending on user input
	String *output_file_name = String_new(strlen(base_name) ? base_name : Path_get_file(path_data_in), logger);
	String *output_dir_name  = String_new(strlen(base_dir) ? base_dir : (strlen(Path_get_dir(path_data_in)) ? Path_get_dir(path_data_in) : "."), logger);
	
	// Ensure that output directory is accessible
	DIR *dp = opendir(String_get(output_dir_name));
	Logger_ensure(logger, dp, ERR_FILE_ACCESS, "Cannot access output directory:\n\n         %s\n\n       Ensure that the directory exists and has the right permissions.", String_get(output_dir_name));
	closedir(dp);
	
	// Ensure that output file name ends with .fits or similar
	String *check_mime_type = String_new("", logger);
	String_to_lower(String_set_delim(check_mime_type, String_get(output_file_name), '.', false, false));
	if(!String_compare(check_mime_type, "fits") && !String_compare(check_mime_type, "fit")) String_append(output_file_name, ".fits");
	String_delete(check_mime_type);
	
	// Create global output paths
	Path *path_cat_ascii = Path_new(logger);
	Path *path_cat_xml   = Path_new(logger);
	Path *path_cat_sql   = Path_new(logger);
	Path *path_cat_karma = Path_new(logger);
	Path *path_noise_out = Path_new(logger);
	Path *path_filtered  = Path_new(logger);
	Path *path_mask_out  = Path_new(logger);
	Path *path_mask_2d   = Path_new(logger);
	Path *path_mask_raw  = Path_new(logger);
	Path *path_mom0      = Path_new(logger);
	Path *path_mom1      = Path_new(logger);
	Path *path_mom2      = Path_new(logger);
	Path *path_chan      = Path_new(logger);
	Path *path_rel_plot  = Path_new(logger);
	Path *path_rel_cat_n = Path_new(logger);
	Path *path_rel_cat_p = Path_new(logger);
	Path *path_skel_plot = Path_new(logger);
	Path *path_diag_plot = Path_new(logger);
	Path *path_flag      = Path_new(logger);
	Path *path_cubelets  = Path_new(logger);
	Path *path_logfile   = Path_new(logger);
	
	// Set up global output directory names
	Path_set_dir(path_cat_ascii, String_get(output_dir_name));
	Path_set_dir(path_cat_xml,   String_get(output_dir_name));
	Path_set_dir(path_cat_sql,   String_get(output_dir_name));
	Path_set_dir(path_cat_karma, String_get(output_dir_name));
	Path_set_dir(path_noise_out, String_get(output_dir_name));
	Path_set_dir(path_filtered,  String_get(output_dir_name));
	Path_set_dir(path_mask_out,  String_get(output_dir_name));
	Path_set_dir(path_mask_2d,   String_get(output_dir_name));
	Path_set_dir(path_mask_raw,  String_get(output_dir_name));
	Path_set_dir(path_mom0,      String_get(output_dir_name));
	Path_set_dir(path_mom1,      String_get(output_dir_name));
	Path_set_dir(path_mom2,      String_get(output_dir_name));
	Path_set_dir(path_chan,      String_get(output_dir_name));
	Path_set_dir(path_rel_plot,  String_get(output_dir_name));
	Path_set_dir(path_rel_cat_n, String_get(output_dir_name));
	Path_set_dir(path_rel_cat_p, String_get(output_dir_name));
	Path_set_dir(path_skel_plot, String_get(output_dir_name));
	Path_set_dir(path_diag_plot, String_get(output_dir_name));
	Path_set_dir(path_flag,      String_get(output_dir_name));
	Path_set_dir(path_cubelets,  String_get(output_dir_name));
	Path_set_dir(path_logfile,   String_get(output_dir_name));
	
	// Set up global output file names
	Path_set_file_from_template(path_cat_ascii,  String_get(output_file_name), "_cat",         ".txt");
	Path_set_file_from_template(path_cat_xml,    String_get(output_file_name), "_cat",         ".xml");
	Path_set_file_from_template(path_cat_sql,    String_get(output_file_name), "_cat",         ".sql");
	Path_set_file_from_template(path_cat_karma,  String_get(output_file_name), "_cat",         ".ann");
	Path_set_file_from_template(path_noise_out,  String_get(output_file_name), "_noise",       (use_local_scaling || use_spat_scaling) ? (data_format == 1 ? ".hdf5" : ".fits") : ".txt");
	Path_set_file_from_template(path_filtered,   String_get(output_file_name), "_filtered",    data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_mask_out,   String_get(output_file_name), "_mask",        data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_mask_2d,    String_get(output_file_name), "_mask-2d",     data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_mask_raw,   String_get(output_file_name), "_mask-raw",    data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_mom0,       String_get(output_file_name), "_mom0",        data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_mom1,       String_get(output_file_name), "_mom1",        data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_mom2,       String_get(output_file_name), "_mom2",        data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_chan,       String_get(output_file_name), "_chan",        data_format == 1 ? ".hdf5" : ".fits");
	Path_set_file_from_template(path_rel_plot,   String_get(output_file_name), "_rel",         ".eps");
	Path_set_file_from_template(path_rel_cat_n,  String_get(output_file_name), "_rel_cat_neg", ".xml");
	Path_set_file_from_template(path_rel_cat_p,  String_get(output_file_name), "_rel_cat_pos", ".xml");
	Path_set_file_from_template(path_skel_plot,  String_get(output_file_name), "_skellam",     ".eps");
	Path_set_file_from_template(path_diag_plot,  String_get(output_file_name), "_diagnostic", ".eps");
	Path_set_file_from_template(path_flag,       String_get(output_file_name), "_flags",       ".log");
	Path_set_file_from_template(path_logfile,    String_get(output_file_name), "_logfile",     ".log");
	
	// Set up cubelet directory and file base name
	Path_append_dir_from_template(path_cubelets, String_get(output_file_name), "_cubelets");
	Path_set_file_from_template(path_cubelets,   String_get(output_file_name), "", "");
	
	// Delete temporary strings again
	String_delete(output_file_name);
	String_delete(output_dir_name);
	
	
	
	// ---------------------------- //
	// Check input files            //
	// ---------------------------- //
	
	Logger_ensure(logger, Path_file_is_readable(path_data_in), ERR_FILE_ACCESS,
		"Failed to read input data cube. Please ensure\n       that the file exists and is readable.");
	
	if(use_gain) {
		Logger_ensure(logger, Path_file_is_readable(path_gain_in), ERR_FILE_ACCESS,
			"Failed to read gain cube. Please ensure\n       that the file exists and is readable.");
	}
	if(use_noise) {
		Logger_ensure(logger, Path_file_is_readable(path_noise_in), ERR_FILE_ACCESS,
			"Failed to read noise cube. Please ensure\n       that the file exists and is readable.");
	}
	if(use_weights) {
		Logger_ensure(logger, Path_file_is_readable(path_weights_in), ERR_FILE_ACCESS,
			"Failed to read weights cube. Please ensure\n       that the file exists and is readable.");
	}
	if(use_pbeam) {
		Logger_ensure(logger, Path_file_is_readable(path_pbeam_in), ERR_FILE_ACCESS,
			"Failed to read primary beam cube. Please ensure\n       that the file exists and is readable.");
	}
	if(use_mask) {
		Logger_ensure(logger, Path_file_is_readable(path_mask_in), ERR_FILE_ACCESS,
			"Failed to read mask cube. Please ensure\n       that the file exists and is readable.");
	}
	if(use_flag_cat) {
		Logger_ensure(logger, Path_file_is_readable(path_flag_cat), ERR_FILE_ACCESS,
			"Failed to read flagging catalogue. Please ensure\n       that the file exists and is readable.");
	}
	if(use_flag_cube) {
		Logger_ensure(logger, Path_file_is_readable(path_flag_cube), ERR_FILE_ACCESS,
			"Failed to read flagging cube. Please ensure\n       that the file exists and is readable.");
	}
	
	
	// ---------------------------- //
	// Check output settings        //
	// ---------------------------- //
	
	// Try to create cubelet directory
	if(write_cubelets)
	{
		errno = 0;
		mkdir(Path_get_dir(path_cubelets), 0755);
		Logger_ensure(logger, errno == 0 || errno == EEXIST, ERR_FILE_ACCESS, "Failed to create cubelet directory; please check write permissions.");
	}
	
	// Check overwrite conditions
	if(!overwrite)
	{
		if(write_cubelets) {
			Logger_ensure(logger, errno != EEXIST, ERR_FILE_ACCESS,
				"Cubelet directory already exists. Please delete the directory\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_ascii) {
			Logger_ensure(logger, !Path_file_is_readable(path_cat_ascii), ERR_FILE_ACCESS,
				"ASCII catalogue file already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_xml) {
			Logger_ensure(logger, !Path_file_is_readable(path_cat_xml), ERR_FILE_ACCESS,
				"XML catalogue file already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_sql) {
			Logger_ensure(logger, !Path_file_is_readable(path_cat_sql), ERR_FILE_ACCESS,
				"SQL catalogue file already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_karma) {
			Logger_ensure(logger, !Path_file_is_readable(path_cat_karma), ERR_FILE_ACCESS,
				"Karma annotation file already exists. Please delete the\n"
				"       file or set \'output.overwrite = true\'.");
		}
		if(use_noise_scaling && write_noise) {
			Logger_ensure(logger, !Path_file_is_readable(path_noise_out), ERR_FILE_ACCESS,
				"Noise cube/spectrum already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_filtered) {
			Logger_ensure(logger, !Path_file_is_readable(path_filtered), ERR_FILE_ACCESS,
				"Filtered cube already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_mask) {
			Logger_ensure(logger, !Path_file_is_readable(path_mask_out), ERR_FILE_ACCESS,
				"Mask cube already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_mask2d) {
			Logger_ensure(logger, !Path_file_is_readable(path_mask_2d), ERR_FILE_ACCESS,
				"2-D mask cube already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_rawmask) {
			Logger_ensure(logger, !Path_file_is_readable(path_mask_raw), ERR_FILE_ACCESS,
				"Raw mask cube already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_moments) {
			Logger_ensure(logger, !Path_file_is_readable(path_mom0) && !Path_file_is_readable(path_mom1) && !Path_file_is_readable(path_mom2), ERR_FILE_ACCESS,
				"Moment maps already exist. Please delete the files\n"
				"       or set \'output.overwrite = true\'.");
			Logger_ensure(logger, !Path_file_is_readable(path_chan), ERR_FILE_ACCESS,
				"Channel map already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(use_rel_plot) {
			Logger_ensure(logger, !Path_file_is_readable(path_rel_plot), ERR_FILE_ACCESS,
				"Reliability plot already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
			Logger_ensure(logger, !Path_file_is_readable(path_skel_plot), ERR_FILE_ACCESS,
				"Skellam plot already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_diag_plot) {
			Logger_ensure(logger, !Path_file_is_readable(path_diag_plot), ERR_FILE_ACCESS,
				"Diagnostic plot already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(use_rel_debug) {
			Logger_ensure(logger, !Path_file_is_readable(path_rel_cat_n) && !Path_file_is_readable(path_rel_cat_p), ERR_FILE_ACCESS,
				"Reliability debugging catalogue already exists. Please delete\n"
				"       the file or set \'output.overwrite = true\'.");
		}
		if(autoflag_log) {
			Logger_ensure(logger, !Path_file_is_readable(path_flag), ERR_FILE_ACCESS,
				"Flagging log file already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
		if(write_logfile) {
			Logger_ensure(logger, !Path_file_is_readable(path_logfile), ERR_FILE_ACCESS,
				"Log file already exists. Please delete the file\n"
				"       or set \'output.overwrite = true\'.");
		}
	}
	
	
	
	// ---------------------------- //
	// Open log file if requested   //
	// ---------------------------- //
	
	if(write_logfile) Logger_open_logfile(logger, Path_get(path_logfile));
	
	
	
	// ---------------------------- //
	// Load data cube               //
	// ---------------------------- //
	
	// Set up region if required
	Array_siz *region = use_region ? Array_siz_new_str(Parameter_get_str(par, "input.region"), logger) : NULL;
	
	// Set up flagging region if required
	Array_siz *flag_regions = use_flagging ? Array_siz_new_str(Parameter_get_str(par, "flag.region"), logger) : Array_siz_new(0, logger);
	
	// Load data cube
	Logger_show_status(logger, "Loading data cube");
	DataCube *dataCube = DataCube_new(logger);
	DataCube_load(dataCube, Path_get(path_data_in), region);
	
	// Check for CELLSCAL = '1/F' setting
	if(DataCube_cmphd(dataCube, "CELLSCAL", "1/F", 3))
	{
		Logger_warning(logger, true,  "┌──────────────────────────────────────────────────────────┐\n"
		"         │ FITS header keyword of CELLSCAL = '1/F' detected.  SoFiA │\n"
		"         │ does not support cubes with variable spatial pixel size. │\n"
		"         │ While basic source finding will work, there could be un- │\n"
		"         │ foreseen side effects, including wrong coordinates in 2D │\n"
		"         │ output images from SoFiA (such as moment maps) and inac- │\n"
		"         │ curate celestial coordinate measurements.                │\n"
		"         │ It is possible to avoid this problem by regridding the   │\n"
		"         │ cube to a fixed pixel size before running SoFiA. This    │\n"
		"         │ can be done with, e.g., MIRIAD's task 'regrid' setting   │\n"
		"         │ 'options=noscale'. However, note that the regridded cube │\n"
		"         │ may have a varying beam size (in pixels), which may lead │\n"
		"         │ to errors in, e.g., the measurement of total fluxes.     │\n"
		"         └──────────────────────────────────────────────────────────┘\n");
	}
	
	// Search for values of infinity and append affected pixels to flagging region
	// (Yes, some data cubes do contain those!)
	if(DataCube_flag_infinity(dataCube, flag_regions)) use_flagging = true;
	
	// Apply flags if required
	if(use_flagging) DataCube_flag_regions(dataCube, flag_regions);
	
	// Invert cube if requested
	if(use_invert)
	{
		Logger_message(logger, true, "Inverting data cube");
		DataCube_multiply_const(dataCube, -1.0);
	}
	
	// Print time
	Logger_timestamp(logger, start_time, start_clock);
	
	
	
	// ---------------------------- //
	// Load and apply flagging cube //
	// ---------------------------- //
	
	if(use_flag_cube)
	{
		Logger_show_status(logger, "Loading and applying flag cube");
		DataCube *flagCube = DataCube_new(logger);
		DataCube_load(flagCube, Path_get(path_flag_cube), region);
		
		// Ensure that flag_cube has the right type and size
		Logger_ensure(logger, 
			DataCube_gethd_int(flagCube, "BITPIX") == 8 ||
			DataCube_gethd_int(flagCube, "BITPIX") == 16 ||
			DataCube_gethd_int(flagCube, "BITPIX") == 32 ||
			DataCube_gethd_int(flagCube, "BITPIX") == 64,
			ERR_USER_INPUT, "Flag cube must be of integer type."
		);
		Logger_ensure(logger, 
			DataCube_gethd_int(flagCube, "NAXIS1") == DataCube_gethd_int(dataCube, "NAXIS1") &&
			DataCube_gethd_int(flagCube, "NAXIS2") == DataCube_gethd_int(dataCube, "NAXIS2") &&
			DataCube_gethd_int(flagCube, "NAXIS3") == DataCube_gethd_int(dataCube, "NAXIS3"),
			ERR_USER_INPUT, "Data cube and flag cube have different sizes."
		);
		
		// Mask input cube based on flag cube
		DataCube_set_masked(dataCube, flagCube, NAN);
		
		// Delete flag cube
		DataCube_delete(flagCube);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	

	// ---------------------------- //
	// Apply flagging catalogue     //
	// ---------------------------- //
	
	if(use_flag_cat)
	{
		Logger_show_status(logger, "Loading and applying flagging catalogue");
		Logger_message(logger, true, "Catalogue file:   %s", Parameter_get_str(par, "flag.catalog"));
		Logger_message(logger, true, "Flagging radius:  %ld", Parameter_get_int(par, "flag.radius"));
		DataCube_continuum_flagging(dataCube, Parameter_get_str(par, "flag.catalog"), 1, Parameter_get_int(par, "flag.radius"));
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Load and apply noise cube    //
	// ---------------------------- //
	
	if(use_noise)
	{
		Logger_show_status(logger, "Loading and applying noise cube");
		DataCube *noiseCube = DataCube_new(logger);
		DataCube_load(noiseCube, Path_get(path_noise_in), region);
		
		// Divide data by noise cube
		DataCube_divide(dataCube, noiseCube);
		
		// Delete noise cube again
		DataCube_delete(noiseCube);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Load and apply weights cube  //
	// ---------------------------- //
	
	if(use_weights)
	{
		Logger_show_status(logger, "Loading and applying weights cube");
		DataCube *weightsCube = DataCube_new(logger);
		DataCube_load(weightsCube, Path_get(path_weights_in), region);
		
		// Multiply data by square root of weights cube
		DataCube_apply_weights(dataCube, weightsCube);
		
		// Delete weights cube again
		DataCube_delete(weightsCube);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Load and apply primary beam  //
	// ---------------------------- //
	
	if(use_pbeam)
	{
		Logger_show_status(logger, "Loading and applying primary beam cube");
		DataCube *pbeamCube = DataCube_new(logger);
		DataCube_load(pbeamCube, Path_get(path_pbeam_in), region);
		
		// Multiply data by primary beam cube
		DataCube_multiply(dataCube, pbeamCube);
		
		// Delete primary beam cube again
		DataCube_delete(pbeamCube);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Continuum subtraction        //
	// ---------------------------- //
	
	if(use_cont_sub)
	{
		Logger_show_status(logger, "Continuum subtraction");
		Logger_message(logger, true, "Subtracting residual continuum emission.");
		Logger_message(logger, true, "- Polynomial order:  %ld",   Parameter_get_int(par, "contsub.order"));
		Logger_message(logger, true, "- Clip threshold:    %.1f",  Parameter_get_flt(par, "contsub.threshold"));
		Logger_message(logger, true, "- Shift:             %ld",   Parameter_get_int(par, "contsub.shift"));
		Logger_message(logger, true, "- Padding:           %ld\n", Parameter_get_int(par, "contsub.padding"));
		
		DataCube_contsub(dataCube, Parameter_get_int(par, "contsub.order"), Parameter_get_int(par, "contsub.shift"), Parameter_get_int(par, "contsub.padding"), Parameter_get_flt(par, "contsub.threshold"));
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Scale data by noise level    //
	// ---------------------------- //
	
	if(use_noise_scaling)
	{
		Logger_show_status(logger, "Scaling data by noise");
		
		if(use_local_scaling)
		{
			// Local noise scaling
			Logger_message(logger, true, "Correcting for local noise variations.");
			Logger_message(logger, true, "- Noise statistic:  %s", noise_stat_name[sn_statistic]);
			Logger_message(logger, true, "- Flux range:       %s\n", flux_range_name[sn_range + 1]);
			
			Array_siz *windows_xy = Array_siz_new_str(Parameter_get_str(par, "scaleNoise.windowXY"), logger);
			Array_siz *windows_z  = Array_siz_new_str(Parameter_get_str(par, "scaleNoise.windowZ"), logger);
			Array_siz *grids_xy = Array_siz_new_str(Parameter_get_str(par, "scaleNoise.gridXY"), logger);
			Array_siz *grids_z  = Array_siz_new_str(Parameter_get_str(par, "scaleNoise.gridZ"), logger);
			
			const size_t n_windows_xy = Array_siz_get_size(windows_xy);
			const size_t n_windows_z  = Array_siz_get_size(windows_z);
			const size_t n_grids_xy   = Array_siz_get_size(grids_xy);
			const size_t n_grids_z    = Array_siz_get_size(grids_z);
			const bool single_grid    = (n_grids_xy == 1);
			
			Logger_ensure(
				logger,
				n_windows_xy >= 1
				&& n_windows_xy == n_windows_z
				&& n_grids_xy >= 1
				&& n_grids_xy == n_grids_z
				&& (single_grid || n_grids_xy == n_windows_xy),
				ERR_USER_INPUT,
				"Inconsistent number of noise scaling parameters."
			);
			
			DataCube *noiseCube = NULL;
			
			for(size_t i = 0; i < n_windows_xy; ++i)
			{
				noiseCube = DataCube_scale_noise_local(
					dataCube,
					sn_statistic,
					sn_range,
					Array_siz_get(windows_xy, i),
					Array_siz_get(windows_z, i),
					single_grid ? Array_siz_get(grids_xy, 0) : Array_siz_get(grids_xy, i),
					single_grid ? Array_siz_get(grids_z,  0) : Array_siz_get(grids_z,  i),
					Parameter_get_bool(par, "scaleNoise.interpolate")
				);
			}
			
			// Clean up again
			Array_siz_delete(windows_xy);
			Array_siz_delete(windows_z);
			Array_siz_delete(grids_xy);
			Array_siz_delete(grids_z);
			
			if(write_noise)
			{
				// Apply flags to noise cube
				if(use_flagging) DataCube_flag_regions(noiseCube, flag_regions);
				DataCube_copy_history(dataCube, noiseCube);
				DataCube_add_history(noiseCube, par);
				#ifdef INCLUDE_HDF5_SUPPORT
					if(data_format == 1) DataCube_save_hdf5(noiseCube, Path_get(path_noise_out), overwrite);
					else
				#endif
				DataCube_save(noiseCube, Path_get(path_noise_out), overwrite, DESTROY);
			}
			
			DataCube_delete(noiseCube);
		}
		else if(use_spat_scaling)
		{
			// Global noise scaling in the spatial domain
			Logger_message(logger, true, "Correcting for noise variations in the spatial plane.");
			Logger_message(logger, true, "- Noise statistic:  %s", noise_stat_name[sn_statistic]);
			Logger_message(logger, true, "- Flux range:       %s\n", flux_range_name[sn_range + 1]);
			DataCube *noiseCube = DataCube_scale_noise_spat(dataCube, sn_statistic, sn_range);
			
			if(write_noise)
			{
				DataCube_copy_history(dataCube, noiseCube);
				DataCube_add_history(noiseCube, par);
				#ifdef INCLUDE_HDF5_SUPPORT
					if(data_format == 1) DataCube_save_hdf5(noiseCube, Path_get(path_noise_out), overwrite);
					else
				#endif
				DataCube_save(noiseCube, Path_get(path_noise_out), overwrite, DESTROY);
			}
			
			DataCube_delete(noiseCube);
		}
		else
		{
			// Global noise scaling along spectral axis
			Logger_message(logger, true, "Correcting for noise variations along spectral axis.");
			Logger_message(logger, true, "- Noise statistic:  %s", noise_stat_name[sn_statistic]);
			Logger_message(logger, true, "- Flux range:       %s\n", flux_range_name[sn_range + 1]);
			Array_dbl *noise_spectrum = DataCube_scale_noise_spec(dataCube, sn_statistic, sn_range);
			
			if(write_noise)
			{
				FILE *fp;
				if(overwrite) fp = fopen(Path_get(path_noise_out), "wb");
				else fp = fopen(Path_get(path_noise_out), "wxb");
				Logger_ensure(logger, fp != NULL, ERR_FILE_ACCESS, "Failed to open output file: %s", Path_get(path_noise_out));
				Logger_message(logger, true, "Writing noise spectrum: %s", Path_get_file(path_noise_out));
				
				fprintf(fp, "# Measured noise spectrum\n# Creator: %s\n#\n# Channel\tNoise\n", SOFIA_VERSION_FULL);
				for(size_t i = 0; i < Array_dbl_get_size(noise_spectrum); ++i) fprintf(fp, "%zu\t%.15f\n", i, Array_dbl_get(noise_spectrum, i));
				
				fclose(fp);
			}
			
			Array_dbl_delete(noise_spectrum);
		}
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Automatic data flagging      //
	// ---------------------------- //
	
	if(autoflag_mode)
	{
		Logger_show_status(logger, "Auto-flagging");
		
		// Set up auto-flagging if requested
		Array_siz *autoflag_regions = Array_siz_new(0, logger);
		DataCube_autoflag(dataCube, Parameter_get_flt(par, "flag.threshold"), autoflag_mode, autoflag_regions);
		
		const size_t size = Array_siz_get_size(autoflag_regions);
		
		// Apply flags if necessary
		if(size)
		{
			DataCube_flag_regions(dataCube, autoflag_regions);  // Apply auto-flagging regions
			Array_siz_cat(flag_regions, autoflag_regions);      // Append auto-flagging regions to general flagging regions
			use_flagging = true;                                // Update flagging switch
		}
		else Logger_message(logger, true, "No flagging required.");
		
		// Write auto-flags to log file if requested
		if(size && autoflag_log)
		{
			// Try to open output file
			FILE *fp;
			if(overwrite) fp = fopen(Path_get(path_flag), "wb");
			else fp = fopen(Path_get(path_flag), "wxb");
			
			// If successful...
			if(fp != NULL)
			{	
				// ...write out flags...
				Logger_message(logger, true, "Writing log file:     %s", Path_get_file(path_flag));
				fprintf(fp, "# Auto-flagging log file\n");
				fprintf(fp, "# Creator: %s\n#\n", SOFIA_VERSION_FULL);
				fprintf(fp, "# Flagging codes:\n");
				fprintf(fp, "#   C z            =  spectral channel (z)\n");
				fprintf(fp, "#   P x y          =  spatial pixel (x, y)\n");
				fprintf(fp, "#   R x1 x2 y1 y2  =  spatial region (x1:x2, y1:y2)\n");
				fprintf(fp, "# Note that coordinates will be relative to subregion\n");
				fprintf(fp, "# unless parameter.offset was set to true.\n\n");
				
				for(size_t i = 0; i < size; i += 6)
				{
					const size_t x_min = Array_siz_get(autoflag_regions, i);
					const size_t x_max = Array_siz_get(autoflag_regions, i + 1);
					const size_t y_min = Array_siz_get(autoflag_regions, i + 2);
					const size_t y_max = Array_siz_get(autoflag_regions, i + 3);
					const size_t z_min = Array_siz_get(autoflag_regions, i + 4);
					const size_t z_max = Array_siz_get(autoflag_regions, i + 5);
					
					// NOTE: Subregion offset will be added if requested (use_pos_offset == true).
					if(z_min == z_max)
					{
						fprintf(fp, "C %zu\n", z_min + ((use_region && use_pos_offset) ? Array_siz_get(region, 4) : 0));
					}
					else if(x_min == x_max && y_min == y_max)
					{
						fprintf(fp, "P %zu %zu\n", x_min + ((use_region && use_pos_offset) ? Array_siz_get(region, 0) : 0), y_min + ((use_region && use_pos_offset) ? Array_siz_get(region, 2) : 0));
					}
					else if(z_min == 0 && z_max == DataCube_get_axis_size(dataCube, 2) - 1)
					{
						fprintf(fp, "R %zu %zu %zu %zu\n", x_min + ((use_region && use_pos_offset) ? Array_siz_get(region, 0) : 0), x_max + ((use_region && use_pos_offset) ? Array_siz_get(region, 0) : 0), y_min + ((use_region && use_pos_offset) ? Array_siz_get(region, 2) : 0), y_max + ((use_region && use_pos_offset) ? Array_siz_get(region, 2) : 0));
					}
				}
				
				// ...and close output file again
				fclose(fp);
			}
			else Logger_warning(logger, true, "Failed to write flagging log file: %s", Path_get_file(path_flag));
		}
		
		// Clean up
		Array_siz_delete(autoflag_regions);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Background filter            //
	// ---------------------------- //
	
	if(use_background)
	{
		Logger_show_status(logger, "Applying background subtraction");
		
		// Background filter
		Logger_message(logger, true, "Subtracting offset from data.");
		Logger_message(logger, true, "- Statistic:    %s", noise_stat_name[background_filter_statistic]);
		
		DataCube *backgroundCube = DataCube_scale_noise_local(
			dataCube,
			background_filter_statistic,
			0,
			Parameter_get_int(par, "background.windowXY"),
			Parameter_get_int(par, "background.windowZ"),
			Parameter_get_int(par, "background.gridXY"),
			Parameter_get_int(par, "background.gridZ"),
			Parameter_get_bool(par, "background.interpolate")
		);
		
		DataCube_delete(backgroundCube);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Write filtered cube          //
	// ---------------------------- //
	
	if(write_filtered)  // UPDATE 24/10/2022: Condition changed to always write filtered cube if requested!
	{
		Logger_show_status(logger, "Writing filtered cube");
		DataCube_add_history(dataCube, par);
		#ifdef INCLUDE_HDF5_SUPPORT
			if(data_format == 1) DataCube_save_hdf5(dataCube, Path_get(path_filtered), overwrite);
			else
		#endif
		DataCube_save(dataCube, Path_get(path_filtered), overwrite, PRESERVE);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Measure global noise level   //
	// ---------------------------- //
	
	// NOTE: This is necessary so the linker and reliability module can
	//       divide all flux values by the RMS later on.
	// NOTE: This is currently being applied even when a noise cube has
	//       been applied before or noise scaling is enabled.
	//       This is needed, as other algorithms, such as continuum sub-
	//       traction, might alter the noise level.
	
	Logger_show_status(logger, "Measuring global noise level");
	
	size_t cadence = DataCube_get_size(dataCube) / NOISE_SAMPLE_SIZE;          // Stride for noise calculation
	if(cadence < 2) cadence = 1;
	else if(cadence % DataCube_get_axis_size(dataCube, 0) == 0) cadence -= 1;  // Ensure stride is not equal to multiple of x-axis size
	
	global_rms = MAD_TO_STD * DataCube_stat_mad(dataCube, 0.0, cadence, -1);
	Logger_message(logger, true, "Global RMS:  %.3e  (using stride of %zu)", global_rms, cadence);
	
	// Print time
	Logger_timestamp(logger, start_time, start_clock);
	
	
	
	// ---------------------------- //
	// Run source finder            //
	// ---------------------------- //
	
	// Terminate if no source finder is to be run, but no input mask is provided either
	Logger_ensure(logger, use_scfind || use_threshold || use_mask, ERR_USER_INPUT, "No mask provided and no source finder selected. Cannot proceed.");
	
	// Terminate if source finder enabled, but linker disabled
	Logger_ensure(logger, use_linker || (!use_scfind && !use_threshold), ERR_USER_INPUT, "Linker must be enabled if source finder is to be run.");
	
	// Create temporary 8-bit mask to hold source finding output
	DataCube *maskCubeTmp = DataCube_blank(DataCube_get_axis_size(dataCube, 0), DataCube_get_axis_size(dataCube, 1), DataCube_get_axis_size(dataCube, 2), 8, logger);
	DataCube_copy_wcs(dataCube, maskCubeTmp);
	DataCube_puthd_str(maskCubeTmp, "BUNIT", " ");
	
	// S+C finder
	if(use_scfind)
	{
		Logger_show_status(logger, "Running S+C finder");
		Logger_message(logger, true, "Using the following parameters:");
		Logger_message(logger, true, "- Kernels");
		Logger_message(logger, true, "  - spatial:        %s", Parameter_get_str(par, "scfind.kernelsXY"));
		Logger_message(logger, true, "  - spectral:       %s", Parameter_get_str(par, "scfind.kernelsZ"));
		Logger_message(logger, true, "- Flux threshold:   %s * rms", Parameter_get_str(par, "scfind.threshold"));
		Logger_message(logger, true, "- Noise statistic:  %s", noise_stat_name[sc_statistic]);
		Logger_message(logger, true, "- Flux range:       %s\n", flux_range_name[sc_range + 1]);
		
		// Extract and sort kernel sizes to ensure that smallest kernel comes first
		Array_dbl *kernels_spat = Array_dbl_new_str(Parameter_get_str(par, "scfind.kernelsXY"), logger);
		Array_siz *kernels_spec = Array_siz_new_str(Parameter_get_str(par, "scfind.kernelsZ"), logger);
		Array_dbl_sort(kernels_spat);
		Array_siz_sort(kernels_spec);
		
		// Sanity checks
		for(size_t i = 0; i < Array_dbl_get_size(kernels_spat); ++i)
		{
			const double ks = Array_dbl_get(kernels_spat, i);
			Logger_ensure(logger, ks >= 0.0 && ks < DataCube_get_axis_size(dataCube, 0) && ks < DataCube_get_axis_size(dataCube, 1), ERR_USER_INPUT, "Illegal spatial kernel size encountered.");
			if(ks > 0.0 && ks < 3.0) Logger_warning(logger, true, "Spatial kernel sizes of < 3 cannot be accurately modelled.");
		}
		for(size_t i = 0; i < Array_siz_get_size(kernels_spec); ++i)
		{
			const size_t ks = Array_siz_get(kernels_spec, i);
			Logger_ensure(logger, ks < DataCube_get_axis_size(dataCube, 2), ERR_USER_INPUT, "Illegal spectral kernel size encountered.");
			if(ks != 0 && ks % 2 == 0) Logger_warning(logger, true, "Spectral kernel size of %zu is even, will be treated as %zu!", ks, ks + 1);
			else if(ks == 1) Logger_warning(logger, true, "Spectral kernel size of 1 found, will be treated as 0!");
		}
		if(Array_dbl_get(kernels_spat, 0) > 0.0) Logger_warning(logger, true, "Including spatial kernel size of 0 is strongly advised.");
		if(Array_siz_get(kernels_spec, 0) > 0) Logger_warning(logger, true, "Including spectral kernel size of 0 is strongly advised.");
		
		// Run S+C finder to obtain mask
		DataCube_run_scfind(
			dataCube,
			maskCubeTmp,
			kernels_spat,
			kernels_spec,
			Parameter_get_flt(par, "scfind.threshold"),
			Parameter_get_flt(par, "scfind.replacement"),
			sc_statistic,
			sc_range,
			(use_noise_scaling && use_sc_scaling) ? (strcmp(Parameter_get_str(par, "scaleNoise.mode"), "local") == 0 ? 2 : 1) : 0,
			sn_statistic,
			sn_range,
			Parameter_get_int(par, "scaleNoise.windowXY"),
			Parameter_get_int(par, "scaleNoise.windowZ"),
			Parameter_get_int(par, "scaleNoise.gridXY"),
			Parameter_get_int(par, "scaleNoise.gridZ"),
			Parameter_get_bool(par, "scaleNoise.interpolate"),
			start_time,
			start_clock
		);
		
		// Clean up
		Array_dbl_delete(kernels_spat);
		Array_siz_delete(kernels_spec);
		
		// Apply flags to mask cube
		if(use_flagging) DataCube_flag_regions(maskCubeTmp, flag_regions);
	}
	
	// Threshold finder
	if(use_threshold)
	{
		// Determine mode
		const bool absolute = (strcmp(Parameter_get_str(par, "threshold.mode"), "absolute") == 0);
		
		Logger_show_status(logger, "Running threshold finder");
		Logger_message(logger, true, "Using the following parameters:");
		Logger_message(logger, true, "- Mode:             %s", absolute ? "absolute" : "relative");
		Logger_message(logger, true, "- Flux threshold:   %s%s", Parameter_get_str(par, "threshold.threshold"), absolute ? "" : " * rms");
		if(!absolute)
		{
			Logger_message(logger, true, "- Noise statistic:  %s", noise_stat_name[tf_statistic]);
			Logger_message(logger, true, "- Flux range:       %s", flux_range_name[tf_range + 1]);
		}
		
		// Run threshold finder
		DataCube_run_threshold(
			dataCube,
			maskCubeTmp,
			absolute,
			Parameter_get_flt(par, "threshold.threshold"),
			tf_statistic,
			tf_range
		);
		
		// Apply flags to mask cube
		if(use_flagging) DataCube_flag_regions(maskCubeTmp, flag_regions);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Load mask cube if specified  //
	// ---------------------------- //
	
	DataCube *maskCube = NULL;
	
	if(use_mask)
	{
		// Load mask cube
		Logger_show_status(logger, "Loading mask cube");
		DataCube *inputMaskCube = DataCube_new(logger);
		DataCube_load(inputMaskCube, Path_get(path_mask_in), region);
		
		// Ensure that mask has the right type and size
		Logger_ensure(logger, 
			DataCube_gethd_int(inputMaskCube, "BITPIX") == 8 ||
			DataCube_gethd_int(inputMaskCube, "BITPIX") == 16 ||
			DataCube_gethd_int(inputMaskCube, "BITPIX") == 32 ||
			DataCube_gethd_int(inputMaskCube, "BITPIX") == 64,
			ERR_USER_INPUT, "Mask cube must be of integer type."
		);
		Logger_ensure(logger, 
			DataCube_gethd_int(inputMaskCube, "NAXIS1") == DataCube_gethd_int(dataCube, "NAXIS1") &&
			DataCube_gethd_int(inputMaskCube, "NAXIS2") == DataCube_gethd_int(dataCube, "NAXIS2") &&
			DataCube_gethd_int(inputMaskCube, "NAXIS3") == DataCube_gethd_int(dataCube, "NAXIS3"),
			ERR_USER_INPUT, "Data cube and mask cube have different sizes."
		);
		
		if(DataCube_gethd_int(inputMaskCube, "BITPIX") == 32)
		{
			// If 32-bit, then make this the new source mask
			maskCube = inputMaskCube;
			if(use_linker) DataCube_reset_mask_32(maskCube, -1);  // Set all masked pixels to -1 if to be linked later
			
			// NOTE: This will accept whatever WCS is defined in the input mask
			//       without any sanity checks! This should not be critical,
			//       though, as the WCS information from the mask is presumably
			//       not used anywhere.
		}
		else
		{
			// If 8, 16 or 64 bit, then create new mask and copy pixels across
			maskCube = DataCube_blank(DataCube_get_axis_size(dataCube, 0), DataCube_get_axis_size(dataCube, 1), DataCube_get_axis_size(dataCube, 2), 32, logger);
			
			// Copy WCS header elements from data cube to mask cube
			DataCube_copy_wcs(dataCube, maskCube);
			
			// Set BUNIT keyword of mask cube
			DataCube_puthd_str(maskCube, "BUNIT", " ");
			
			// Copy pixels across
			const size_t n_pix_det = use_linker ? DataCube_copy_mask_32(maskCube, inputMaskCube, 0, -1) : DataCube_copy_mask_32(maskCube, inputMaskCube, 1, 0);
			Logger_message(logger, true, "%zu pixels copied from input mask (%.3f%%).", n_pix_det, 100.0 * (double)(n_pix_det) / (double)(DataCube_get_size(inputMaskCube)));
			
			// Delete input mask again
			DataCube_delete(inputMaskCube);
		}
		
		// Apply flags to mask cube
		if(use_flagging) DataCube_flag_regions(maskCube, flag_regions);
	}
	else
	{
		// Else create an empty mask cube
		Logger_show_status(logger, "Creating source mask");
		maskCube = DataCube_blank(DataCube_get_axis_size(dataCube, 0), DataCube_get_axis_size(dataCube, 1), DataCube_get_axis_size(dataCube, 2), 32, logger);
		
		// Copy WCS header elements from data cube to mask cube
		DataCube_copy_wcs(dataCube, maskCube);
		
		// Set BUNIT keyword of mask cube
		DataCube_puthd_str(maskCube, "BUNIT", " ");
	}
	
	
	
	// ---------------------------- //
	// Copy SF mask across          //
	// ---------------------------- //
	
	if((use_scfind || use_threshold) && use_linker)
	{
		// Copy SF mask prior to linking
		const size_t n_pix_det = DataCube_copy_mask_32(maskCube, maskCubeTmp, 0, -1);
		Logger_message(logger, true, "%zu pixels detected by source finder (%.3f%%).", n_pix_det, 100.0 * (double)(n_pix_det) / (double)(DataCube_get_size(maskCube)));
	}
	
	// Print time
	Logger_timestamp(logger, start_time, start_clock);
	
	
	
	// ---------------------------- //
	// Write SF mask if requested   //
	// ---------------------------- //
	
	if(write_rawmask)
	{
		Logger_show_status(logger, "Writing raw binary mask");
		DataCube_copy_history(dataCube, maskCubeTmp);
		DataCube_add_history(maskCubeTmp, par);
		#ifdef INCLUDE_HDF5_SUPPORT
		if(data_format == 1) DataCube_save_hdf5(maskCubeTmp, Path_get(path_mask_raw), overwrite);
		else
		#endif
		DataCube_save(maskCubeTmp, Path_get(path_mask_raw), overwrite, DESTROY);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	// Delete temporary SF mask again
	DataCube_delete(maskCubeTmp);
	
	
	
	// ---------------------------- //
	// Run linker                   //
	// ---------------------------- //
	
	LinkerPar *lpar = NULL;             // Pointer to linker parameter object
	Map *rel_filter = Map_new(logger);  // Empty container for storing old and new labels of reliable sources
	
	if(use_linker)
	{
		Logger_show_status(logger, "Running Linker");
		
		lpar = DataCube_run_linker(
			dataCube,
			maskCube,
			Parameter_get_int(par, "linker.radiusXY"),
			Parameter_get_int(par, "linker.radiusXY"),
			Parameter_get_int(par, "linker.radiusZ"),
			Parameter_get_int(par, "linker.minSizeXY"),
			Parameter_get_int(par, "linker.minSizeXY"),
			Parameter_get_int(par, "linker.minSizeZ"),
			Parameter_get_int(par, "linker.minPixels"),
			Parameter_get_flt(par, "linker.minFill"),
			Parameter_get_int(par, "linker.maxSizeXY"),
			Parameter_get_int(par, "linker.maxSizeXY"),
			Parameter_get_int(par, "linker.maxSizeZ"),
			Parameter_get_int(par, "linker.maxPixels"),
			Parameter_get_flt(par, "linker.maxFill"),
			linker_pos_pix,
			global_rms
		);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
		
		// Terminate pipeline if no sources left after linking
		Logger_ensure(logger, LinkerPar_get_size(lpar), ERR_NO_SRC_FOUND, "No sources left after linking. Terminating pipeline.");
	}
	else
	{
		Logger_message(logger, true, "Extracting source list from input mask cube.\n");
		lpar = DataCube_make_linkerpar(dataCube, maskCube, global_rms);
	}
	
	
	
	// ---------------------------- //
	// Calculate SNR threshold      //
	// ---------------------------- //
	
	// Extract beam and spectral resolution information from header
	// WARNING: Implicitly assumes the same units for BMAJ, BMIN and CDELT1!
	const double bmaj   = DataCube_gethd_flt(dataCube, "BMAJ");
	const double bmin   = DataCube_gethd_flt(dataCube, "BMIN");
	const double cdelt1 = fabs(DataCube_gethd_flt(dataCube, "CDELT1"));
	double sqrt_beam_area = 1.0;
	
	if(IS_NAN(bmaj) || IS_NAN(bmin) || IS_NAN(cdelt1)) Logger_warning(logger, true, "Failed to extract beam information from FITS header.\n         Ensure that BMIN, BMAX and BPA are defined in the header.\n         Assuming beam area of 1 px => reliability.minSNR may be wrong.");
	else sqrt_beam_area = sqrt(M_PI * bmaj * bmin / (4.0 * log(2.0) * cdelt1 * cdelt1));
	
	const double rel_fmin = rel_snr_min * sqrt_beam_area;
	
	
	
	// ---------------------------- //
	// Create diagnostic plot       //
	// ---------------------------- //
	
	if(write_diag_plot)
	{
		Logger_show_status(logger, "Creating diagnostic plot");
		
		// Extract parameter space and dimensionality
		Array_siz *diag_par_space = Array_siz_new(0, logger);
		Array_siz_push(diag_par_space, LINKERPAR_SUM);
		Array_siz_push(diag_par_space, LINKERPAR_MEAN);
		LinkerPar_rel_plots(lpar, false, diag_par_space, 0.0, rel_fmin, rel_snr_min, rel_min_pix, NULL, true, Path_get(path_diag_plot), overwrite);
		
		// Clean up
		Array_siz_delete(diag_par_space);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	


	// ---------------------------- //
	// Spectral channel correlation //
	// ---------------------------- //
	
	double noise_corrspec = 0.0;
	double noise_mean = 0.0;
	double noise_std  = 0.0;
	double noise_skew = 0.0;
	double noise_kurt = 0.0;
	
	if(DataCube_get_axis_size(dataCube, 2) > 1)
	{
		Logger_show_status(logger, "Measuring noise properties");
		
		noise_corrspec = DataCube_stat_corrspec(dataCube, maskCube, &noise_mean, &noise_std, &noise_skew, &noise_kurt);
		Logger_message(logger, true, "Pearson coefficient (adjacent channels): %.3f", noise_corrspec);
		if(noise_corrspec > 0.2) Logger_warning(logger, true, "Significant channel-to-channel noise correlation detected.");
		Logger_message(logger, true, "");
		Logger_message(logger, true, "Noise statistics (expected values in parentheses):");
		Logger_message(logger, true, "- Mean:      %+.5f  (0)", noise_mean);
		Logger_message(logger, true, "- Std. dev.: %+.5f  %s",  noise_std, use_noise || use_noise_scaling ? "(1)" : "");
		Logger_message(logger, true, "- Skewness:  %+.5f  (0)", noise_skew);
		Logger_message(logger, true, "- Kurtosis:  %+.5f  (3)", noise_kurt);
		if(noise_kurt < 2.5 || noise_kurt > 3.5) Logger_warning(logger, true, "The kurtosis deviates significantly from the expected value of 3.\n         This could indicate spatial or spectral noise variations in the\n         data cube or significant non-Gaussianity in the noise.");
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Run reliability filter       //
	// ---------------------------- //
	
	if(use_reliability)
	{
		Logger_show_status(logger, "Measuring reliability");
		Logger_message(logger, true, "Reliability threshold:  %.2f", rel_threshold);
		// Extract parameter space and dimensionality
		Array_siz *rel_par_space = Array_siz_new(0, logger);
		String *rel_par_str = String_new(Parameter_get_str(par, "reliability.parameters"), logger);
		char *rel_par_str_2 = (char *)String_get(rel_par_str);  // strtok() manipulates the string and doesn't like 'const'
		const char *token = strtok(rel_par_str_2, ", ");
		
		while(token != NULL)
		{
			if     (strcmp(token, "peak") == 0) Array_siz_push(rel_par_space, LINKERPAR_PEAK);
			else if(strcmp(token, "sum")  == 0) Array_siz_push(rel_par_space, LINKERPAR_SUM);
			else if(strcmp(token, "mean") == 0) Array_siz_push(rel_par_space, LINKERPAR_MEAN);
			else if(strcmp(token, "chan") == 0) Array_siz_push(rel_par_space, LINKERPAR_CHAN);
			else if(strcmp(token, "pix")  == 0) Array_siz_push(rel_par_space, LINKERPAR_PIX);
			else if(strcmp(token, "fill") == 0) Array_siz_push(rel_par_space, LINKERPAR_FILL);
			else if(strcmp(token, "std")  == 0) Array_siz_push(rel_par_space, LINKERPAR_STD);
			else if(strcmp(token, "skew") == 0) Array_siz_push(rel_par_space, LINKERPAR_SKEW);
			else if(strcmp(token, "kurt") == 0) Array_siz_push(rel_par_space, LINKERPAR_KURT);
			else Logger_ensure(logger, false, ERR_USER_INPUT, "Unknown reliability parameter: '%s'.", token);
			token = strtok(NULL, ", ");
		}
		
		String_delete(rel_par_str);
		Logger_ensure(logger, Array_siz_get_size(rel_par_space) > 1, ERR_USER_INPUT, "Reliability parameter space has < 2 dimensions.");
		
		// Check if catalogue supplied
		Table *rel_cat = NULL;
		if(use_rel_cat)
		{
			Logger_message(logger, true, "Reading in reliability catalogue.");
			
			// Read catalogue into table
			rel_cat = Table_from_file(Parameter_get_str(par, "reliability.catalog"), " \t,|", logger);
			
			if(Table_rows(rel_cat) == 0 || Table_cols(rel_cat) != 2)
			{
				Logger_warning(logger, true, "Reliability catalogue non-compliant; must contain 2 data columns.\n         Catalogue file will be ignored.");
				Table_delete(rel_cat);
				rel_cat = NULL;
			}
			else
			{
				Logger_message(logger, true, "Extracting %zu position%s from catalogue.", Table_rows(rel_cat), Table_rows(rel_cat) > 1 ? "s" : "");
				
				// Extract WCS information
				WCS *wcs = DataCube_extract_wcs(dataCube);
				
				if(wcs != NULL)
				{
					// Loop over all rows and convert WCS to pixels
					for(size_t row = 0; row < Table_rows(rel_cat); ++row)
					{
						double lon = -1e+30;
						double lat = -1e+30;
						WCS_convertToPixel(wcs, Table_get(rel_cat, row, 0), Table_get(rel_cat, row, 1), 0.0, &lon, &lat, NULL);
						Table_set(rel_cat, row, 0, lon);
						Table_set(rel_cat, row, 1, lat);
					}
				}
				else
				{
					Logger_warning(logger, true, "WCS conversion failed; cannot apply reliability catalogue.");
					Table_delete(rel_cat);
					rel_cat = NULL;
				}
				
				// Delete WCS object again
				WCS_delete(wcs);
			}
		}
		
		// Calculate reliability values
		double scale_kernel = Parameter_get_flt(par, "reliability.scaleKernel");
		Array_dbl *skellam = NULL;
		Matrix *covar = LinkerPar_reliability(lpar, rel_par_space, &scale_kernel, rel_fmin, rel_min_pix, rel_cat, use_rel_plot || scale_kernel == 0 ? &skellam : NULL, Parameter_get_bool(par, "reliability.autoKernel"), Parameter_get_int(par, "reliability.iterations"), Parameter_get_flt(par, "reliability.tolerance"));
		
		// Create reliability plots if requested
		if(use_rel_plot)
		{
			LinkerPar_rel_plots(lpar, true, rel_par_space, rel_threshold, rel_fmin, rel_snr_min, rel_min_pix, covar, false, Path_get(path_rel_plot), overwrite);
			LinkerPar_skellam_plot(lpar, skellam, Path_get(path_skel_plot), overwrite, scale_kernel);
		}
		
		// Clean up
		Array_dbl_delete(skellam);
		Array_siz_delete(rel_par_space);
		Matrix_delete(covar);
		Table_delete(rel_cat);
	}
	
	
	
	// ---------------------------- //
	// Source filtering             //
	// ---------------------------- //
	
	// Optionally filter sources based on:
	//   - abs(SNR)
	//   - Npix
	//   - total flux being negative

	Logger_show_status(logger, "Filtering sources");
	Logger_message(logger, true, "Keeping only sources with:");
	if(discard_negative) Logger_message(logger, true, " - Positive total flux");
	Logger_message(logger, true, " - SNR  > %.2f", rel_snr_min);
	Logger_message(logger, true, " - Npix > %zu",  rel_min_pix);

	// Set up relabelling filter by recording old and new label pairs of reliable sources
	size_t new_label  = 1;
	size_t filter_neg = 0;
	size_t filter_pos = 0;
	
	for(size_t i = 0; i < LinkerPar_get_size(lpar); ++i)
	{
		const size_t old_label = LinkerPar_get_label(lpar, i);
		if(LinkerPar_get_flux(lpar, old_label) < 0.0) ++filter_neg;
		else ++filter_pos;
		
		// Keep source if reliability, SNR and Npix thresholds are exceeded, and 
		if((!use_reliability || LinkerPar_get_rel(lpar, old_label) >= rel_threshold) && ((!discard_negative && LinkerPar_get_flux(lpar, old_label)<0) || LinkerPar_get_flux(lpar, old_label)>0) && fabs(LinkerPar_get_flux(lpar, old_label)) / sqrt(LinkerPar_get_npix(lpar, old_label)) >= rel_fmin && LinkerPar_get_npix(lpar, old_label) >= rel_min_pix) Map_push(rel_filter, old_label, new_label++);
	}
	
	// Check if any reliable sources left
	if(!use_reliability) Logger_message(logger, true, "%zu positive and %zu negative sources before filtering.", filter_pos, filter_neg);
	Logger_ensure(logger, Map_get_size(rel_filter), ERR_NO_SRC_FOUND, "No sources left after%s filtering. Terminating pipeline.", use_reliability ? " reliability analysis and" : "");
	Logger_message(logger, true, "%zu %s left after%s filtering.", Map_get_size(rel_filter), Map_get_size(rel_filter) > 1 ? "sources" : "source", use_reliability ? " reliability analysis and" : "");
	
	// Apply filter to mask cube, so unreliable sources are removed
	// and reliable ones relabelled in consecutive order
	DataCube_filter_mask_32(maskCube, rel_filter);
	
	// Print time
	Logger_timestamp(logger, start_time, start_clock);

	
	
	// ---------------------------- //
	// Create initial catalogue     //
	// ---------------------------- //
	
	Logger_show_status(logger, "Creating initial catalogue");
	
	// Extract flux unit from header
	String *unit_flux = String_trim(DataCube_gethd_string(dataCube, "BUNIT"));
	if(!String_size(unit_flux))
	{
		Logger_warning(logger, true, "No flux unit (\'BUNIT\') defined in header.");
		String_set(unit_flux, "???");
	}
	
	// Generate catalogue of reliable sources from linker output
	Catalog *catalog = LinkerPar_make_catalog(lpar, rel_filter, String_get(unit_flux));
	Logger_message(logger, true, "Initial source catalogue created.");
	
	// Create and save reliability parameter catalogues if requested
	if(use_rel_debug)
	{
		Logger_message(logger, true, "Writing reliability debugging catalogues:");
		Logger_message(logger, true, " - %s", Path_get_file(path_rel_cat_n));
		Logger_message(logger, true, " - %s", Path_get_file(path_rel_cat_p));
		
		Catalog *cat_rel_par_neg = Catalog_new(logger);
		Catalog *cat_rel_par_pos = Catalog_new(logger);
		
		LinkerPar_get_rel_cat(lpar, String_get(unit_flux), &cat_rel_par_neg, &cat_rel_par_pos);
		Catalog_save(cat_rel_par_neg, Path_get(path_rel_cat_n), CATALOG_FORMAT_XML, overwrite, par, noise_mean, noise_std, noise_skew, noise_kurt);
		Catalog_save(cat_rel_par_pos, Path_get(path_rel_cat_p), CATALOG_FORMAT_XML, overwrite, par, noise_mean, noise_std, noise_skew, noise_kurt);
		
		Catalog_delete(cat_rel_par_neg);
		Catalog_delete(cat_rel_par_pos);
	}
	
	// Delete linker parameters, reliability filter and flux unit string, as they are no longer needed
	LinkerPar_delete(lpar);
	Map_delete(rel_filter);
	String_delete(unit_flux);
	
	// Terminate if catalogue is empty
	Logger_ensure(logger, Catalog_get_size(catalog), ERR_NO_SRC_FOUND, "No reliable sources found. Terminating pipeline.");
	
	// Print time
	Logger_timestamp(logger, start_time, start_clock);
	
	
	
	// ---------------------------- //
	// Mask dilation if requested   //
	// ---------------------------- //
	// NOTE: It is not yet clear if mask dilation should happen in the noise-normalised data cube
	//       or the original data cube. Some more though will need to go into this...
	
	if(use_mask_dilation)
	{
		Logger_show_status(logger, "Mask dilation");
		
		Logger_message(logger, true, "Spectral dilation");
		DataCube_dilate_mask_z(dataCube, maskCube, catalog, Parameter_get_int(par, "dilation.iterationsZ"), Parameter_get_flt(par, "dilation.threshold"));
		
		Logger_message(logger, true, "Spatial dilation");
		DataCube_dilate_mask_xy(dataCube, maskCube, catalog, Parameter_get_int(par, "dilation.iterationsXY"), Parameter_get_flt(par, "dilation.threshold"));
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Reload data cube if required //
	// ---------------------------- //
	
	// ALERT: Add conditions here as needed.
	if(use_noise || use_weights || use_pbeam || use_noise_scaling || use_cont_sub || use_background || use_flagging || use_flag_cube || use_flag_cat)
	{
		// NOTE: Any preconditioning except inversion of the data cube
		//       will trigger a reload of the data cube before source
		//       parametrisation and the generation of output data
		//       products. This was changed from the previous behaviour
		//       where up to v2.5 only multiplicative filters would
		//       trigger a reload. The only preconditioning filter to
		//       be reapplied after reloading of the data cube is in-
		//       version of the cube.
		Logger_show_status(logger, "Reloading data cube for parameterisation");
		DataCube_load(dataCube, Path_get(path_data_in), region);
		
		// Invert cube if requested
		if(use_invert)
		{
			Logger_message(logger, true, "Inverting data cube");
			DataCube_multiply_const(dataCube, -1.0);
		}
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Apply gain cube if requested //
	// ---------------------------- //
	
	if(use_gain)
	{
		Logger_show_status(logger, "Loading and applying gain cube");
		DataCube *gainCube = DataCube_new(logger);
		DataCube_load(gainCube, Path_get(path_gain_in), region);
		
		// Divide by gain cube
		DataCube_divide(dataCube, gainCube);
		
		// Delete gain cube again
		DataCube_delete(gainCube);
	}
	
	
	
	// ---------------------------- //
	// Parameterise sources         //
	// ---------------------------- //
	
	if(use_parameteriser)
	{
		Logger_show_status(logger, "Measuring source parameters");
		DataCube_parameterise(dataCube, maskCube, catalog, use_wcs, use_physical, Parameter_get_str(par, "parameter.prefix"));
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Create and save cubelets     //
	// ---------------------------- //
	
	if(write_cubelets)
	{
		Logger_show_status(logger, "Creating cubelets");
		Logger_message(logger, true, "Flux threshold (moment 1 and 2): %.2e", thresh_mom);
		DataCube_create_cubelets(
			dataCube,
			maskCube,
			catalog,
			Path_get(path_cubelets),
			data_format,
			overwrite,
			use_wcs,
			use_physical,
			use_invert,
			Parameter_get_bool(par, "output.writePV"),
			Parameter_get_int(par, "output.marginCubeletsXY"),
			Parameter_get_int(par, "output.marginCubeletsZ"),
			Parameter_get_int(par, "output.marginAperSpec"),
			thresh_mom,
			(use_region && use_pos_offset) ? Array_siz_get(region, 4) : 0,
			par
		);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Create and save moment maps  //
	// ---------------------------- //
	
	if(write_moments)
	{
		Logger_show_status(logger, "Creating moment maps");
		
		// Generate moment maps
		DataCube *mom0 = NULL;
		DataCube *mom1 = NULL;
		DataCube *mom2 = NULL;
		DataCube *chan = NULL;
		DataCube *snr  = NULL;
		DataCube_create_moments(dataCube, maskCube, &mom0, &mom1, &mom2, &chan, &snr, NULL, use_wcs, 0.0, 0.0);
		// NOTE: snr will not actually be created or written, as this would not work in general
		//       unless the noise was guaranteed to be constant across the entire data cube.
		
		// Save moment maps to disk
		if(mom0 != NULL)
		{
			// Invert moment 0 map if data cube inverted
			if(use_invert) DataCube_multiply_const(mom0, -1.0);
			
			// Display moment 0 map in terminal if requested
			if(Parameter_get_bool(par, "output.showPreviewImage"))
			{
				fprintf(stdout, "  Low-resolution preview image:\n");
				DataCube_show_image(mom0, LUT_INFERNO);
			}
			
			DataCube_copy_history(dataCube, mom0);
			DataCube_add_history(mom0, par);
			#ifdef INCLUDE_HDF5_SUPPORT
				if(data_format == 1) DataCube_save_hdf5(mom0, Path_get(path_mom0), overwrite);
				else
			#endif
			DataCube_save(mom0, Path_get(path_mom0), overwrite, DESTROY);
		}
		if(mom1 != NULL)
		{
			DataCube_copy_history(dataCube, mom1);
			DataCube_add_history(mom1, par);
			#ifdef INCLUDE_HDF5_SUPPORT
				if(data_format == 1) DataCube_save_hdf5(mom1, Path_get(path_mom1), overwrite);
				else
			#endif
			DataCube_save(mom1, Path_get(path_mom1), overwrite, DESTROY);
		}
		if(mom2 != NULL)
		{
			DataCube_copy_history(dataCube, mom2);
			DataCube_add_history(mom2, par);
			#ifdef INCLUDE_HDF5_SUPPORT
				if(data_format == 1) DataCube_save_hdf5(mom2, Path_get(path_mom2), overwrite);
				else
			#endif
			DataCube_save(mom2, Path_get(path_mom2), overwrite, DESTROY);
		}
		if(chan != NULL)
		{
			DataCube_copy_history(dataCube, chan);
			DataCube_add_history(chan, par);
			#ifdef INCLUDE_HDF5_SUPPORT
				if(data_format == 1) DataCube_save_hdf5(chan, Path_get(path_chan), overwrite);
				else
			#endif
			DataCube_save(chan, Path_get(path_chan), overwrite, DESTROY);
		}
		
		// Delete moment maps again
		DataCube_delete(mom0);
		DataCube_delete(mom1);
		DataCube_delete(mom2);
		DataCube_delete(chan);
		DataCube_delete(snr);
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Save mask cube               //
	// ---------------------------- //
	
	if(write_mask || write_mask2d)
	{
		Logger_show_status(logger, "Writing mask cube");
		
		// Create and save projected 2-D mask image
		if(write_mask2d)
		{
			DataCube *maskImage = DataCube_2d_mask(maskCube);
			DataCube_copy_history(dataCube, maskImage);
			DataCube_add_history(maskImage, par);
			#ifdef INCLUDE_HDF5_SUPPORT
				if(data_format == 1) DataCube_save_hdf5(maskImage, Path_get(path_mask_2d), overwrite);
				else
			#endif
			DataCube_save(maskImage, Path_get(path_mask_2d), overwrite, DESTROY);
			DataCube_delete(maskImage);
		}
		
		// Write 3-D mask cube
		if(write_mask)
		{
			DataCube_copy_history(dataCube, maskCube);
			DataCube_add_history(maskCube, par);
			#ifdef INCLUDE_HDF5_SUPPORT
				if(data_format == 1) DataCube_save_hdf5(maskCube, Path_get(path_mask_out), overwrite);
				else
			#endif
			DataCube_save(maskCube, Path_get(path_mask_out), overwrite, DESTROY);
		}
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Save catalogue(s)            //
	// ---------------------------- //
	
	if(write_ascii || write_xml || write_sql)
	{
		Logger_show_status(logger, "Writing source catalogue");
		
		// Correct x, y and z for subregion offset if requested
		// WARNING: This will alter the original x, y and z positions!
		if(use_region && use_pos_offset)
		{
			for(size_t i = Catalog_get_size(catalog); i--;)
			{
				Source *src = Catalog_get_source(catalog, i);
				Source_offset_xyz(src, Array_siz_get(region, 0), Array_siz_get(region, 2), Array_siz_get(region, 4));
			}
		}
		
		// Invert flux values if data cube is inverted
		if(use_invert)
		{
			for(size_t i = 0; i < Catalog_get_size(catalog); ++i)
			{
				Source *src = Catalog_get_source(catalog, i);
				double f_min = Source_get_par_by_name_flt(src, "f_min");
				double f_max = Source_get_par_by_name_flt(src, "f_max");
				if(IS_NOT_NAN(f_min)) Source_set_par_flt(src, "f_max", -f_min, NULL, NULL);
				if(IS_NOT_NAN(f_max)) Source_set_par_flt(src, "f_min", -f_max, NULL, NULL);
				double f_sum = Source_get_par_by_name_flt(src, "f_sum");
				if(IS_NOT_NAN(f_sum)) Source_set_par_flt(src, "f_sum", -f_sum, NULL, NULL);
			}
		}
		
		if(write_ascii)
		{
			Logger_message(logger, true, "Writing ASCII file:   %s", Path_get_file(path_cat_ascii));
			Catalog_save(catalog, Path_get(path_cat_ascii), CATALOG_FORMAT_ASCII, overwrite, NULL, noise_mean, noise_std, noise_skew, noise_kurt);
		}
		
		if(write_xml)
		{
			Logger_message(logger, true, "Writing VOTable file: %s", Path_get_file(path_cat_xml));
			Catalog_save(catalog, Path_get(path_cat_xml), CATALOG_FORMAT_XML, overwrite, par, noise_mean, noise_std, noise_skew, noise_kurt);
		}
		
		if(write_sql)
		{
			Logger_message(logger, true, "Writing SQL file:     %s", Path_get_file(path_cat_sql));
			Catalog_save(catalog, Path_get(path_cat_sql), CATALOG_FORMAT_SQL, overwrite, NULL, noise_mean, noise_std, noise_skew, noise_kurt);
		}
		
		if(write_karma)
		{
			Logger_message(logger, true, "Writing Karma file:   %s", Path_get_file(path_cat_karma));
			Catalog_save(catalog, Path_get(path_cat_karma), CATALOG_FORMAT_KARMA, overwrite, NULL, noise_mean, noise_std, noise_skew, noise_kurt);
		}
		
		// Print time
		Logger_timestamp(logger, start_time, start_clock);
	}
	
	
	
	// ---------------------------- //
	// Clean up and exit            //
	// ---------------------------- //
	
	// Delete data cube and mask cube
	DataCube_delete(maskCube);
	DataCube_delete(dataCube);
	
	// Delete sub-cube region
	Array_siz_delete(region);
	
	// Delete flagging regions
	Array_siz_delete(flag_regions);
	
	// Delete input parameters
	Parameter_delete(par);
	
	// Delete input file paths
	Path_delete(path_data_in);
	Path_delete(path_gain_in);
	Path_delete(path_noise_in);
	Path_delete(path_weights_in);
	Path_delete(path_pbeam_in);
	Path_delete(path_mask_in);
	Path_delete(path_flag_cat);
	Path_delete(path_flag_cube);
	
	// Delete output file paths
	Path_delete(path_cat_ascii);
	Path_delete(path_cat_xml);
	Path_delete(path_cat_sql);
	Path_delete(path_cat_karma);
	Path_delete(path_mask_out);
	Path_delete(path_mask_2d);
	Path_delete(path_mask_raw);
	Path_delete(path_noise_out);
	Path_delete(path_filtered);
	Path_delete(path_mom0);
	Path_delete(path_mom1);
	Path_delete(path_mom2);
	Path_delete(path_chan);
	Path_delete(path_rel_plot);
	Path_delete(path_rel_cat_n);
	Path_delete(path_rel_cat_p);
	Path_delete(path_skel_plot);
	Path_delete(path_diag_plot);
	Path_delete(path_flag);
	Path_delete(path_cubelets);
	Path_delete(path_logfile);
	
	// Delete source catalogue
	Catalog_delete(catalog);
	
	// Print status message
	Logger_show_status(logger, "Pipeline finished");
	
	// Finally, delete logger
	Logger_delete(logger);
	
#ifdef BUILD_PYTHON_BINDINGS /* BEGIN Python */
	return;
#else /* BEGIN C */
	return ERR_SUCCESS;
#endif /* END Python, C */
}


#ifdef BUILD_PYTHON_BINDINGS /* BEGIN Python */
// Add pybind11 bindings
PYBIND11_MODULE(sofia, m)
{
	m.doc() = "Python bindings to the SoFiA source finder.\n\nNote: This module uses API without an input parameter file."; // Optional module docstring
	m.def("run_pipeline", &run_pipeline);
}
#endif /* END PYTHON */
