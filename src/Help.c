// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (Help.c) - Source Finding Application                        //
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

/// @file   Help.c
/// @author Tobias Westmeier
/// @date   18/12/2024
/// @brief  Class for providing inline help with SoFiA to users.


#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include "Help.h"
#include "String.h"



/// @brief Class for providing inline help with SoFiA to users.
///
/// The purpose of this class is to provide a simple inline help
/// system to users of SoFiA to supply basic information on modules
/// and parameter settings offered by the software.

CLASS Help
{
	bool    formatting;  ///< Should special shell formatting be used?
	Logger *logger;      ///< Logger for output and error messages.
};



/// Standard constructor
///
/// Standard constructor. Will create a new, empty Help object and
/// return a pointer to the newly created object. Note that the
/// destructor will need to be called explicitly once the object is
/// no longer required to release any memory allocated during the
/// lifetime of the object.
///
/// @param logger  Logger for output and error messages.
///
/// @return Pointer to newly created Help object.

PUBLIC Help *Help_new(const bool formatting, Logger *logger)
{
	check_null(logger);
	
	Help *self = (Help *)memory(MALLOC, 1, sizeof(Help));
	self->formatting = formatting;
	self->logger = logger;
	
	#if defined(DEBUG_REFCOUNT_HELP) && defined(DEBUG_REFCOUNT_CONSTRUCT)
	Logger_refcount(self->logger, DEBUG_REFCOUNT_HELP, 1);
	#endif
	
	return self;
}



/// @brief Destructor
///
/// Destructor. Note that the destructor must be called explicitly
/// if the object is no longer required. This will release the
/// memory occupied by the object.
///
/// @param self  Object self-reference.

PUBLIC void Help_delete(Help *self)
{
	if(self != NULL)
	{
		#if defined(DEBUG_REFCOUNT_HELP) && defined(DEBUG_REFCOUNT_DESTRUCT)
		Logger_refcount(self->logger, DEBUG_REFCOUNT_HELP, -1);
		#endif
		free(self);
	}
	
	return;
}



/// @brief Print help information
///
/// Public method for printing help information in the terminal, either
/// generic information or information on a specific topic or user
/// parameter as specified by the `topic` argument. The latter can be
/// set to `NULL` in which case generic information on how to run
/// SoFiA will be printed.
///
/// @param self   Object self-reference.
/// @param topic  String containing the name of the topic or parameter
///               to print information about. If `NULL`, print generic
///               information about SoFiA.
///
/// @return 0 on success or 1 if the requested topic was not found.

PUBLIC int Help_print(const Help *self, char *topic)
{
	check_null(self);
	
	int success = 0;
	printf("\n");
	
	
	// General overview
	
	if(topic == NULL)
	{
		printf("  \33[1mUsage:\33[0m (1) \33[1msofia\33[0m <\33[3mparfile\33[0m>|<\33[3msetting\33[0m> [<\33[3mparfile\33[0m>|<\33[3msetting\33[0m>]...\n");
		printf("         (2) \33[1msofia\33[0m -h [<\33[3mtopic\33[0m>]\n\n");
		printf("  (1) The first usage example will run SoFiA with specific settings stored in\n");
		printf("  one or more parameter files, denoted by \33[36m<parfile>\33[0m, or one or more parameter\n");
		printf("  settings, denoted by \33[36m<setting>\33[0m. Parameter settings supplied on the command\n");
		printf("  line must be of the form\n\n");
		printf("      \33[36mmodule.parameter=value\33[0m\n\n");
		printf("  (without any whitespace) where the value can be enclosed in quotation marks\n");
		printf("  if special characters recognised by the terminal are included. Any number of\n");
		printf("  parameter files or settings can be specified; these will be evaluated in the\n");
		printf("  order in which they are supplied, with later parameter settings overriding\n");
		printf("  earlier ones.\n\n");
		printf("  (2) The second usage example will call the SoFiA help system to show infor-\n");
		printf("  mation on a specific topic or parameter specified by \33[36m<topic>\33[0m. If \33[36m<topic>\33[0m is\n");
		printf("  unspecified, this help message on how to use SoFiA will instead be shown.\n\n");
		printf("  Information on the following modules is available:\n\n");
		printf("   * \33[36mpipeline\33[0m     - settings related to running the SoFiA pipeline\n");
		printf("   * \33[36minput\33[0m        - description of input files accepted by SoFiA\n");
		printf("   * \33[36mflag\33[0m         - data flagging options\n");
		printf("   * \33[36mcontsub\33[0m      - continuum subtraction\n");
		printf("   * \33[36mbackground\33[0m   - background subtraction\n");
		printf("   * \33[36mscaleNoise\33[0m   - noise normalisation\n");
		printf("   * \33[36mscfind\33[0m       - source finding using the default smooth+clip algorithm\n");
		printf("   * \33[36mthreshold\33[0m    - source finding based on a simple flux threshold\n");
		printf("   * \33[36mlinker\33[0m       - merging of detected pixels into coherent sources\n");
		printf("   * \33[36mreliability\33[0m  - estimate reliability of detections\n");
		printf("   * \33[36mfilter\33[0m       - filter for removing unreliable detections\n");
		printf("   * \33[36mdilation\33[0m     - spatial and spectral dilation of source masks\n");
		printf("   * \33[36mparameter\33[0m    - measurement of fundamental source parameters\n");
		printf("   * \33[36moutput\33[0m       - description of output files that SoFiA can produce\n\n");
		printf("  Please type '\33[36msofia -h <topic>\33[0m', where \33[36m<topic>\33[0m can be any of the modules li-\n");
		printf("  sted above, for more information. Module and parameter names can be short-\n");
		printf("  ened for as long as the remaining fragment is unique.\n\n");
		/*printf("\33[1mReferences\33[0m\n\n");
		printf("   * \33[1mSoFiA: a flexible source finder for 3D spectral line data\33[0m\n");
		printf("     Serra et al., 2015, MNRAS, 448, 1922 (\33[34mhttp://arxiv.org/abs/1501.03906\33[0m)\n\n");
		printf("   * \33[1mSoFiA 2 - An automated, parallel HI source finding pipeline for the\n");
		printf("     WALLABY survey\33[0m\n");
		printf("     Westmeier et al., 2021, MNRAS, 506, 3962 (\33[34mhttp://arxiv.org/abs/2106.15789\33[0m)\n");*/
		
		return 0;
	}
	
	
	// Do we want to search for full parameter?
	const bool full_par_search = !(strchr(topic, '.') == NULL);
	
	// Set up module and parameter search strings
	String *mod_name = String_new("", self->logger);
	String *par_name = String_new("", self->logger);
	
	String_to_lower(String_set_delim(mod_name, topic, '.', true, true));
	if(full_par_search) String_to_lower(String_set_delim(par_name, topic, '.', true, false));
	
	// Get pointers to C strings
	const char *mod_str = String_get(mod_name);
	const char *par_str = String_get(par_name);
	
	// Record length of module and parameter search strings
	const size_t mod_size = String_size(mod_name);
	const size_t par_size = String_size(par_name);
	
	
	// Documentation of modules
	if(!full_par_search)
	{
		if(str_n_cmp(mod_str, mod_size, "pipeline", 8))
		{
			printf("\33[1mModule: \33[36mpipeline\33[0m\n\n");
			printf("  The pipeline module controls several generic settings of the SoFiA pipeline.\n");
			printf("  The following settings are available in this module:\n\n");
			printf("   * \33[36mpipeline.pedantic\33[0m - deals with unknown parameters given by the user\n");
			printf("   * \33[36mpipeline.threads \33[0m - sets the number of CPU threads to be utilised\n");
			printf("   * \33[36mpipeline.verbose \33[0m - controls the level of output messages from SoFiA\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5))
		{
			printf("\33[1mModule: \33[36minput\33[0m\n\n");
			printf("  The input module allows users to define various input files needed by SoFiA.\n");
			printf("  Apart from the actual data cube to be searched, users can supply a number of\n");
			printf("  additional files for pre-processing of the data cube. The following settings\n");
			printf("  are available in this module:\n\n");
			printf("   * \33[36minput.data       \33[0m - data cube on which to run the source finder\n");
			printf("   * \33[36minput.mask       \33[0m - source mask cube, e.g. from a previous SoFiA run\n");
			printf("   * \33[36minput.noise      \33[0m - cube describing noise variations in the datae\n");
			printf("   * \33[36minput.weights    \33[0m - cube describing the weights of each pixel in the data\n");
			printf("   * \33[36minput.primaryBeam\33[0m - cube describing the primary beam shape\n");
			printf("   * \33[36minput.gain       \33[0m - cube describing gain variations in the data\n");
			printf("   * \33[36minput.region     \33[0m - specifies a subregion of the data to be loaded\n");
			printf("   * \33[36minput.invert     \33[0m - inverts the data cube to search for negative signal\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "contsub", 7))
		{
			printf("\33[1mModule: \33[36mcontsub\33[0m\n\n");
			printf("  The purpose of the '\33[36mcontsub\33[0m' module is to allow the user to fit and subtract\n");
			printf("  a polynomial from the spectrum in each pixel of the input data cube to remove\n");
			printf("  any residual continuum emission that may be present before running the source\n");
			printf("  finder. Currently, only 0th and 1st order polynomial fitting is supported.\n\n");
			printf("  The fitting is carried out in a robust way by first shifting and subtracting\n");
			printf("  the spectrum from itself and then applying a clip level to identify regions\n");
			printf("  that are free of emission and can be safely included in the fitting. Both the\n");
			printf("  number of channels by which to shift and the clipping threshold (relative to\n");
			printf("  the noise level) can be controlled by the user.\n\n");
			printf("  Continuum subtraction can be used to remove faint residual continuum emission\n");
			printf("  that may be present in the data cube. However, it is not designed to replace\n");
			printf("  the standard continuum subtraction step of spectral-line data reduction pipe-\n");
			printf("  lines and will not be able to remove strong, complex continuum emission from\n");
			printf("  data cubes which typically has a far more complicated frequency structure.\n\n");
			printf("  The following parameters are available in this module:\n\n");
			printf("   * \33[36mcontsub.enable   \33[0m - enable continuum subtraction\n");
			printf("   * \33[36mcontsub.order    \33[0m - order of the polynomial to be fitted\n");
			printf("   * \33[36mcontsub.threshold\33[0m - threshold for clipping emission before fitting\n");
			printf("   * \33[36mcontsub.padding  \33[0m - add extra padding around emission regions\n");
			printf("   * \33[36mcontsub.shift    \33[0m - amount by which to shift the spectrum\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4))
		{
			printf("\33[1mModule: \33[36mflag\33[0m\n\n");
			printf("  The '\33[36mflag\33[0m' module can be used to manually or automatically flag parts of the\n");
			printf("  input data cube affected by radio-frequency interference (RFI) or artefacts\n");
			printf("  prior to source finding. SoFiA 2 currently provides four methods of flagging\n");
			printf("  affected regions of the data cube. If the location of the interference or ar-\n");
			printf("  tefacts is known then the '\33[36mflag.region\33[0m' option can be used to provide SoFiA\n");
			printf("  with a list of spatial and spectral regions that need to be flagged (in units\n");
			printf("  of 0-based pixels and channels). It is important to note that, if applicable,\n");
			printf("  flagging regions are expected to be specified relative to the subregion being\n");
			printf("  processed, not the full data cube. Alternatively, the '\33[36mflag.catalog\33[0m' setting\n");
			printf("  can be used to load a file with sky positions to be flagged. A third option\n");
			printf("  offered by SoFiA is to load a data cube containing flagging information using\n");
			printf("  the '\33[36mflag.cube\33[0m' parameter.\n\n");
			printf("  If the regions that need to be flagged are not known a priori then SoFiA also\n");
			printf("  offers a convenient auto-flagger which can be enabled by '\33[36mflag.auto\33[0m'. The au-\n");
			printf("  tomatic flagging algorithm works by first measuring the rms noise level in\n");
			printf("  each spectral channel or spatial pixel. It then calculates the median of the\n");
			printf("  rms values and the median absolute deviation (mad) from the median which are\n");
			printf("  used as proxies for the mean noise level and the standard deviation about the\n");
			printf("  noise, respectively. Lastly, a user-specified threshold is applied (parameter\n");
			printf("  '\33[36mflag.threshold\33[0m') such that all channels or pixels, i, where\n\n");
			printf("      |rms(i) − median| > C * threshold * mad\n\n");
			printf("  will be flagged. A constant of C = 1.4826 is used to convert the median abso-\n");
			printf("  lute deviation into the standard deviation under the assumption that the un-\n");
			printf("  derlying scatter in the rms values follows a Gaussian distribution.\n\n");
			printf("  The following parameters are available in the '\33[36mflag\33[0m' module:\n\n");
			printf("   * \33[36mflag.region   \33[0m - manually define flagging regions\n");
			printf("   * \33[36mflag.catalog  \33[0m - load catalogue of positions to be flagged\n");
			printf("   * \33[36mflag.radius   \33[0m - set radius around positions to be flagged\n");
			printf("   * \33[36mflag.auto     \33[0m - enable SoFiA's auto-flagger\n");
			printf("   * \33[36mflag.threshold\33[0m - threshold to be used by auto-flagger\n");
			printf("   * \33[36mflag.cube     \33[0m - load data cube with flagging information\n");
			printf("   * \33[36mflag.log      \33[0m - write flagging information into log file\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 12))
		{
			printf("\33[1mModule: \33[36mbackground\33[0m\n\n");
			printf("  The '\33[36mbackground\33[0m' module enabled basic background subtraction before source\n");
			printf("  finding. It operates by calculating either the mean or the median (parameter\n");
			printf("  '\33[36mbackground.statistic\33[0m') across a running window, the spatial and spectral\n");
			printf("  size of which can be set by the user ('\33[36mbackground.windowXY\33[0m', '\33[36mbackground\n");
			printf("  .windowZ\33[0m'). Likewise, the spatial and spectral step by which the window is\n");
			printf("  moved can be controlled ('\33[36mbackground.gridXY\33[0m', '\33[36mbackground.gridZ\33[0m'); by de-\n");
			printf("  fault it will be set to half the window size. The mean or median is then sub-\n");
			printf("  tracted from every individual pixel within the grid cell, unless interpolati-\n");
			printf("  on is enabled ('\33[36mbackground.interpolate\33[0m'), in which case the values will\n");
			printf("  first be linearly interpolated in between grid cells before being subtracted\n");
			printf("  from the data.\n\n");
			printf("  While the filter is fairly robust against outliers and the presence of real\n");
			printf("  sources by using the median in the averaging process by default, it should\n");
			printf("  be used with great caution, as it has the potential to remove genuine astro-\n");
			printf("  nomical signal from the data cube. There is a particularly high risk in the\n");
			printf("  presence of spatially or spectrally extended sources such as nearby galaxies.\n\n");
			printf("  The following parameters are available in the '\33[36mbackground\33[0m' module:\n\n");
			printf("   * \33[36mbackground.enable     \33[0m - enable background subtraction\n");
			printf("   * \33[36mbackground.statistic  \33[0m - statistic to be used\n");
			printf("   * \33[36mbackground.windowXY   \33[0m - spatial size of the running window\n");
			printf("   * \33[36mbackground.windowZ    \33[0m - spectral size of the running window\n");
			printf("   * \33[36mbackground.gridXY     \33[0m - spatial grid size for the running window\n");
			printf("   * \33[36mbackground.gridZ      \33[0m - spectral grid size for the running window\n");
			printf("   * \33[36mbackground.interpolate\33[0m - enable interpolation between grid cells\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10))
		{
			printf("\33[1mModule: \33[36mscaleNoise\33[0m\n\n");
			printf("  The scaleNoise module is used to set up noise scaling of the data cube prior\n");
			printf("  to running the source finder. This can be used if the noise level in the in-\n");
			printf("  put data cube varies spatially or spectrally, but no weights, beam or noise\n");
			printf("  cube is available to correct for that variation. A constant noise level is\n");
			printf("  critical to ensure that a constant source finding threshold (relative to the\n");
			printf("  noise) can be applied.\n\n");
			printf("  SoFiA's noise scaling algorithm measures and divides by the noise in a run-\n");
			printf("  ning window the spatial and spectral size of which can be set by the user. It\n");
			printf("  is critical to ensure that the window is small enough to be effective in re-\n");
			printf("  moving small-scale noise variations, but at the same time large enough to not\n");
			printf("  not be affected by the presence of astronomical signal in the data.\n\n");
			printf("  Several options are available to help with obtaining a robust noise measure-\n");
			printf("  ment unaffected by real signal or artefacts, including the use of a robust\n");
			printf("  statistic such as the median absolute deviation (parameter '\33[36mscaleNoise.stati-\n");
			printf("  stic\33[0m') or the use of only negative flux values in the noise measurement (pa-\n");
			printf("  rameter '\33[36mscaleNoise.fluxRange\33[0m').\n\n");
			printf("  The following parameters are available in the '\33[36mscaleNoise\33[0m' module:\n\n");
			printf("   * \33[36mscaleNoise.enable     \33[0m - enable noise scaling\n");
			printf("   * \33[36mscaleNoise.mode       \33[0m - choose between spectral and 3D noise scaling\n");
			printf("   * \33[36mscaleNoise.statistic  \33[0m - statistic to be used to measure the noise\n");
			printf("   * \33[36mscaleNoise.fluxRange  \33[0m - restrict the flux range to be used\n");
			printf("   * \33[36mscaleNoise.windowXY   \33[0m - spatial size of the running window\n");
			printf("   * \33[36mscaleNoise.windowZ    \33[0m - spectral size of the running window\n");
			printf("   * \33[36mscaleNoise.gridXY     \33[0m - spatial grid size for the running window\n");
			printf("   * \33[36mscaleNoise.gridZ      \33[0m - spectral grid size for the running window\n");
			printf("   * \33[36mscaleNoise.interpolate\33[0m - enable interpolation between grid cells\n");
			printf("   * \33[36mscaleNoise.scfind     \33[0m - reapply in each iteration of the S+C finder\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6))
		{
			printf("\33[1mModule: \33[36mscfind\33[0m\n\n");
			printf("  The Smooth + Clip (S+C) finder is the most sophisticated source finding algo-\n");
			printf("  rithm in SoFiA. The S+C finder works by smoothing the original data cube on\n");
			printf("  multiple spatial and spectral scales. In each smoothing iteration a user-spe-\n");
			printf("  cified flux threshold relative to the global noise level after smoothing is\n");
			printf("  applied to the data. All pixels with an absolute flux density exceeding that\n");
			printf("  threshold will be added to the source mask. This will extract pixels with po-\n");
			printf("  sitive and negative flux density to remove the bias that would otherwise re-\n");
			printf("  sult from just considering positive flux densities.\n\n");
			printf("  By smoothing the data on the relevant scales, the signal-to-noise ratio of\n");
			printf("  sources with sizes matching the smoothing scales will be maximised (referred\n");
			printf("  as '\33[1mmatched filtering\33[0m'), making it possible to detect even faint, extended\n");
			printf("  emission that sits below the noise level in the original data cube. It is the\n");
			printf("  user's responsibility to select the appropriate filter sizes for the kind of\n");
			printf("  sources expected to be present in the data.\n\n");
			printf("  SoFiA 2 will apply a Gaussian filter in the spatial domain and a boxcar fil-\n");
			printf("  ter in the spectral domain. The FWHM of the spatial Gaussian kernels are spe-\n");
			printf("  cified with the '\33[36mscfind.kernelsXY\33[0m' option (in units of pixels). The Gaussian\n");
			printf("  filter is assumed to be circular. The widths of the spectral boxcar filters\n");
			printf("  are specified with the '\33[36mscfind.kernelsZ\33[0m' option and define the full width of\n");
			printf("  the boxcar filter (in units of channels). Spectral boxcar filter sizes must\n");
			printf("  be 0 or odd (3, 5, 7, ...). All filters from the spatial kernel list will be\n");
			printf("  combined with all of the filters from the spectral kernel list, and N spatial\n");
			printf("  filters combined with M spectral filters will therefore result in N * M dif-\n");
			printf("  ferent combinations of filters to be applied.\n\n");
			printf("  The following parameters are available in the '\33[36mscfind\33[0m' module:\n\n");
			printf("   * \33[36mscfind.enable     \33[0m - enable the S+C finder\n");
			printf("   * \33[36mscfind.fluxRange  \33[0m - flux range to use in noise measurement\n");
			printf("   * \33[36mscfind.statistic  \33[0m - statistic to use in noise measurement\n");
			printf("   * \33[36mscfind.threshold  \33[0m - flux threshold relative to noise\n");
			printf("   * \33[36mscfind.kernelsXY  \33[0m - spatial Gaussian smoothing kernel sizes\n");
			printf("   * \33[36mscfind.kernelsZ   \33[0m - spectral boxcar smoothing kernel sizes\n");
			printf("   * \33[36mscfind.replacement\33[0m - replacement value for previously detected pixels\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "threshold", 9))
		{
			printf("\33[1mModule: \33[36mthreshold\33[0m\n\n");
			printf("  The threshold finder is the most basic source finding algorithm offered by\n");
			printf("  SoFiA and simply adds all those pixels to the source mask that have a flux\n");
			printf("  density greater than the specified threshold. Note that this explicitly in-\n");
			printf("  cludes significant negative flux densities to avoid creating a positive bias.\n");
			printf("  The threshold can be either absolute or relative to the global noise level in\n");
			printf("  the data cube. The threshold finder is only useful if a prefiltered data cube\n");
			printf("  is to be searched for signal exceeding a certain level of significance.\n\n");
			printf("  The following parameters are available in the '\33[36mthreshold\33[0m' module:\n\n");
			printf("   * \33[36mthreshold.enable   \33[0m - enable the threshold finder\n");
			printf("   * \33[36mthreshold.threshold\33[0m - flux threshold to be applied\n");
			printf("   * \33[36mthreshold.mode     \33[0m - absolute or relative to noise\n");
			printf("   * \33[36mthreshold.fluxRange\33[0m - flux range to use in noise measurement\n");
			printf("   * \33[36mthreshold.statistic\33[0m - statistic to use in noise measurement\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6))
		{
			printf("\33[1mModule: \33[36mlinker\33[0m\n\n");
			printf("  Before a source catalogue can be produced, the pixels recorded in the source\n");
			printf("  mask will need to be grouped into individual sources. This is achieved by ap-\n");
			printf("  plying a basic \33[1mfriends-of-friends algorithm\33[0m based on merging lengths defined\n");
			printf("  by the user. The algorithm will loop over the mask cube until it detects a\n");
			printf("  pixel that has been marked as a detection, but not yet been associated with a\n");
			printf("  source. That pixel will be assigned a new source ID, and the algorithm will\n");
			printf("  then recursively search all of the neighbouring pixels within a certain mer-\n");
			printf("  ging length for additional detected pixels, all of which will be assigned the\n");
			printf("  same source ID. Once the recursion ends, all pixels belonging to that source\n");
			printf("  will have been correctly labelled, and the algorithm will move on to link the\n");
			printf("  next source.\n\n");
			printf("  Note that the linker can be disabled by setting '\33[36mlinker.enable = false\33[0m'. Dis-\n");
			printf("  abling the linker will only be useful if the user is merely interested in the\n");
			printf("  raw mask produced by the source finder (setting '\33[36moutput.writeRawMask = true\33[0m')\n");
			printf("  or if a labelled input mask is supplied (option '\33[36minput.mask\33[0m') in which case\n");
			printf("  SoFiA can recreate the source catalogue and data products for all sources de-\n");
			printf("  fined in the mask without rerunning the source finder or linker.\n\n");
			printf("  The following parameters are available in the '\33[36mlinker\33[0m' module:\n\n");
			printf("   * \33[36mlinker.enable      \33[0m - enable the linker\n");
			printf("   * \33[36mlinker.radiusXY    \33[0m - spatial merging length in pixels\n");
			printf("   * \33[36mlinker.radiusZ     \33[0m - spectral merging length in channels\n");
			printf("   * \33[36mlinker.minSizeXY   \33[0m - minimum spatial extent in pixels\n");
			printf("   * \33[36mlinker.maxSizeXY   \33[0m - maximum spatial extent in pixels\n");
			printf("   * \33[36mlinker.minSizeZ    \33[0m - minimum spectral extent in pixels\n");
			printf("   * \33[36mlinker.maxSizeZ    \33[0m - maximum spectral extent in pixels\n");
			printf("   * \33[36mlinker.minPixels   \33[0m - minimum total number of pixels in source mask\n");
			printf("   * \33[36mlinker.maxPixels   \33[0m - maximum total number of pixels in source mask\n");
			printf("   * \33[36mlinker.minFill     \33[0m - minimum filling factor within bounding box\n");
			printf("   * \33[36mlinker.maxfill     \33[0m - maximum filling factor within bounding box\n");
			printf("   * \33[36mlinker.positivity  \33[0m - only merge positive pixels\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11))
		{
			printf("\33[1mModule: \33[36mreliability\33[0m\n\n");
			printf("  Reliability calculation provides a way of automatically determining the re-\n");
			printf("  liability of detections and, by defining a reliability threshold, discard-\n");
			printf("  ing all sources that are deemed unreliable. This allows very low source\n");
			printf("  finding thresholds in the range of 3 to 4 times the noise level to be ap-\n");
			printf("  plied without the risk of having to deal with a large number of false de-\n");
			printf("  tections in the resulting source catalogue.\n\n");
			printf("  Reliability calculation in SoFiA is based on the method described by Serra\n");
			printf("  et al. (2012). In a nutshell, SoFiA determines the density of both positive\n");
			printf("  and negative detections in a 3D parameter space (default: peak flux densi-\n");
			printf("  ty, integrated flux and mean flux density within the source mask). Under\n");
			printf("  the assumption that astronomical signal is always positive while noise and\n");
			printf("  artefacts can have both positive and negative flux, SoFiA then compares the\n");
			printf("  density of positive and negative detections in parameter space to assign a\n");
			printf("  formal reliability to all positive detections.\n\n");
			printf("  The following parameters are available in the '\33[36mreliability\33[0m' module:\n\n");
			printf("   * \33[36mreliability.enable     \33[0m - enable reliability measurement\n");
			printf("   * \33[36mreliability.threshold  \33[0m - reliability threshold for sources\n");
			printf("   * \33[36mreliability.scaleKernel\33[0m - smoothing kernel scale factor\n");
			printf("   * \33[36mreliability.parameters \33[0m - parameters space for reliability analysis\n");
			printf("   * \33[36mreliability.catalog    \33[0m - catalogue with positions to be excluded\n");
			printf("   * \33[36mreliability.autoKernel \33[0m - optimise kernel size\n");
			printf("   * \33[36mreliability.iterations \33[0m - maximum number of auto-kernel iterations\n");
			printf("   * \33[36mreliability.tolerance  \33[0m - convergence tolerance for auto-kernel\n");
			printf("   * \33[36mreliability.plot       \33[0m - produce diagnostic plots\n");
			printf("   * \33[36mreliability.debug      \33[0m - write debugging information\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
			printf("\33[1mReferences\33[0m\n\n");
			printf("   * \33[1mUsing Negative Detections to Estimate Source-Finder Reliability\33[0m\n");
			printf("     Serra, P., et al., 2012, PASA, 29, 296 (\33[34mhttps://arxiv.org/abs/1112.3162\33[0m)\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "dilation", 8))
		{
			printf("\33[1mModule: \33[36mdilation\33[0m\n\n");
			printf("  Mask dilation allows the source mask established by the source finder to be\n");
			printf("  iteratively grown outwards. The purpose of this is to ensure that faint\n");
			printf("  emission in the outer regions of sources that was missed by the source fin-\n");
			printf("  der can be recovered. Mask dilation could be advisable in cases where the\n");
			printf("  source finding threshold was set to a fairly high value, e.g. to prevent\n");
			printf("  artefacts from affecting the source finding.\n\n");
			printf("  There are two principal methods by which the mask can be grown: it is pos-\n");
			printf("  sible to either grow the mask by a fixed number of pixels/channels, or to\n");
			printf("  grow the mask until the total flux within the mask stops increasing.\n\n");
			printf("  The following parameters are available in the '\33[36mdilation\33[0m' module:\n\n");
			printf("   * \33[36mdilation.enable      \33[0m - enable mask dilation\n");
			printf("   * \33[36mdilation.threshold   \33[0m - threshold for flux increase within mask\n");
			printf("   * \33[36mdilation.iterationsXY\33[0m - maximum number of spatial iterations\n");
			printf("   * \33[36mdilation.iterationsZ \33[0m - maximum number of spectral iterations\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "filter", 6))
		{
			printf("\33[1mModule: \33[36mfilter\33[0m\n\n");
			printf("  Filtering allows sources with certain properties to be removed from the ca-\n");
			printf("  talogue. This can be used to discard sources with low signal-to-noise ratio\n");
			printf("  or an unrealistically small number of pixels.\n\n");
			printf("   * \33[36mfilter.discardNegative\33[0m - remove sources with negative flux\n");
			printf("   * \33[36mfilter.minPixels      \33[0m - remove sources which are too small\n");
			printf("   * \33[36mfilter.minSNR         \33[0m - remove sources with low signal-to-noise ratio\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "parameter", 9))
		{
			printf("\33[1mModule: \33[36mparameter\33[0m\n\n");
			printf("  Source parametrisation will measure basic observational parameters of all\n");
			printf("  sources detected by SoFiA. This includes fundamental parameters such as the\n");
			printf("  position of each source, the peak flux density, integrated flux, spectral\n");
			printf("  line width, local noise level, etc. Source parameters are normally provi-\n");
			printf("  ded in the native pixel and flux density units of the input data cube,\n");
			printf("  but options are available for converting some of the parameters to more\n");
			printf("  meaningful physical units, e.g. positions from pixels to sky coordinates\n");
			printf("  and raw summed flux densities to proper beam-corrected flux.\n\n");
			printf("  The following parameters are available in the '\33[36mparameter\33[0m' module:\n\n");
			printf("   * \33[36mparameter.enable  \33[0m - enable source parametrisation\n");
			printf("   * \33[36mparameter.offset  \33[0m - correct pixel coordinate for subregion\n");
			printf("   * \33[36mparameter.physical\33[0m - convert some parameters to physical units\n");
			printf("   * \33[36mparameter.wcs     \33[0m - carry out basic WCS conversions\n");
			printf("   * \33[36mparameter.prefix  \33[0m - prefix to be used in source names\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6))
		{
			printf("\33[1mModule: \33[36moutput\33[0m\n\n");
			printf("  The '\33[36moutput\33[0m' module allows the user to select the output products that So-\n");
			printf("  FiA should produce and control some additional settings such as the output\n");
			printf("  directory, base name for output files, overwriting policies, etc.\n\n");
			printf("  The following parameters are available in the '\33[36moutput\33[0m' module:\n\n");
			printf("   * \33[36moutput.dataFormat         \33[0m - format of output images and cubes\n");
			printf("   * \33[36moutput.directory          \33[0m - destination for all output files\n");
			printf("   * \33[36moutput.filename           \33[0m - base name used for all output file names\n");
			printf("   * \33[36moutput.overwrite          \33[0m - overwrite existing files\n");
			printf("   * \33[36moutput.writeLogFile       \33[0m - save output messages to log file\n");
			printf("   * \33[36moutput.writeCatASCII      \33[0m - save catalogue in plain-text format\n");
			printf("   * \33[36moutput.writeCatXML        \33[0m - save catalogue in VOTable XML format\n");
			printf("   * \33[36moutput.writeCatSQL        \33[0m - save catalogue in SQL format\n");
			printf("   * \33[36moutput.writeMask          \33[0m - save global 3D source mask cube\n");
			printf("   * \33[36moutput.writeMask2d        \33[0m - save 2D projected source mask image\n");
			printf("   * \33[36moutput.writeMoments       \33[0m - save global moment 0, 1 and 2 maps\n");
			printf("   * \33[36moutput.writeCubelets      \33[0m - save image products for each source\n");
			printf("   * \33[36moutput.writePV            \33[0m - save PV diagrams for each source\n");
			printf("   * \33[36moutput.writeKarma         \33[0m - save Karma annotation file\n");
			printf("   * \33[36moutput.writeNoise         \33[0m - save data cube of noise measurement\n");
			printf("   * \33[36moutput.writeFiltered      \33[0m - save input data cube after preconditioning\n");
			printf("   * \33[36moutput.writeRawMask       \33[0m - save raw mask cube after source finding\n");
			printf("   * \33[36moutput.writeDiagnosticPlot\33[0m - save diagnostic plot for quality assessment\n");
			printf("   * \33[36moutput.marginCubeletsXY   \33[0m - spatial padding around cubes/images\n");
			printf("   * \33[36moutput.marginCubeletsZ    \33[0m - spectral padding around cubes/images/spectra\n");
			printf("   * \33[36moutput.marginAperSpec     \33[0m - padding on either side of aperture spectrum\n");
			printf("   * \33[36moutput.thresholdMom12     \33[0m - flux threshold for moment 1 and 2 maps\n");
			printf("   * \33[36moutput.showPreviewImage   \33[0m - show low-resolution preview image\n\n");
			printf("  Please request help on a specific setting for more detailed information.\n\n");
		}
		else
		{
			printf("  Sorry, no information available on '%s'.\n\n", topic);
			success = 1;
		}
	}
	else
	{
		// Documentation of parameters
		//
		// WARNING: The following content was auto-generated from the SoFiA parameter
		//          database by the PHP script create_help_system.php. Please do not
		//          edit directly, as any changes may get overwritten!
		if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mbackground.enable\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the background subtraction filter will be applied to\n  the data cube prior to source finding. The filter works by measuring and\n  subtracting either the mean or median across a running window. This can be\n  useful if a background offset or large-scale spatial/spectral ripple is\n  present in the data.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "gridxy", 6))
		{
			printf("\33[1mParameter: \33[36mbackground.gridXY\33[0m\n\n");
			printf("  Spatial grid separation in pixels for the running window used by the\n  background subtraction filter. The value must be an odd integer value and\n  specifies the spatial step by which the window is moved. Alternatively, it\n  can be set to \33[36m'0'\33[0m in which case it will default to half the spatial window\n  size (see \33[36m'background.windowXY'\33[0m).\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "gridz", 5))
		{
			printf("\33[1mParameter: \33[36mbackground.gridZ\33[0m\n\n");
			printf("  Spectral grid separation in channels for the running window used by the\n  background subtraction filter. The value must be an odd integer value and\n  specifies the spectral step by which the window is moved. Alternatively, it\n  can be set to \33[36m'0'\33[0m, in which case it will default to half the spectral window\n  size (see \33[36m'background.windowZ'\33[0m).\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "interpolate", 11))
		{
			printf("\33[1mParameter: \33[36mbackground.interpolate\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the mean or median values measured across the running\n  window in the background subtraction filter will be linearly interpolated in\n  between grid points. If set to \33[36m'false'\33[0m then the mean or median will be\n  subtracted from the entire grid cell without interpolation.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "statistic", 9))
		{
			printf("\33[1mParameter: \33[36mbackground.statistic\33[0m\n\n");
			printf("  Controls whether the mean or median should be measured and subtracted in the\n  running window of the background subtraction filter. The median is strongly\n  recommended as it is more robust against real signal and artefacts.\n\n");
			printf("  Default value: \33[36mmedian\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "windowxy", 8))
		{
			printf("\33[1mParameter: \33[36mbackground.windowXY\33[0m\n\n");
			printf("  Spatial size in pixels of the running window used by the background\n  subtraction filter. The size must be an odd integer number.\n\n");
			printf("  Default value: \33[36m31\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "background", 10) && str_n_cmp(par_str, par_size, "windowz", 7))
		{
			printf("\33[1mParameter: \33[36mbackground.windowZ\33[0m\n\n");
			printf("  Spectral size in channels of the running window used by the background\n  subtraction filter. The size must be an odd integer number.\n\n");
			printf("  Default value: \33[36m15\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "contsub", 7) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mcontsub.enable\33[0m\n\n");
			printf("  If enabled, SoFiA will try to subtract any residual continuum emission from\n  the data cube prior to source finding by fitting and subtracting a\n  polynomial of order 0 (offset) or 1 (offset + slope). The order of the\n  polynomial is defined by \33[36m'contsub.order'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "contsub", 7) && str_n_cmp(par_str, par_size, "order", 5))
		{
			printf("\33[1mParameter: \33[36mcontsub.order\33[0m\n\n");
			printf("  Order of the polynomial to be used in continuum subtraction if\n  \33[36m'contsub.enable = true'\33[0m. Can either be \33[36m'0'\33[0m for a simple offset or \33[36m'1'\33[0m for an\n  offset + slope. Higher orders are not currently supported.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "contsub", 7) && str_n_cmp(par_str, par_size, "padding", 7))
		{
			printf("\33[1mParameter: \33[36mcontsub.padding\33[0m\n\n");
			printf("  The amount of additional padding (in channels) applied to either side of\n  channels excluded from the fit.\n\n");
			printf("  Default value: \33[36m3\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "contsub", 7) && str_n_cmp(par_str, par_size, "shift", 5))
		{
			printf("\33[1mParameter: \33[36mcontsub.shift\33[0m\n\n");
			printf("  The number of channels by which the spectrum will be shifted (symmetrically\n  in both directions) before self-subtraction.\n\n");
			printf("  Default value: \33[36m4\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "contsub", 7) && str_n_cmp(par_str, par_size, "threshold", 9))
		{
			printf("\33[1mParameter: \33[36mcontsub.threshold\33[0m\n\n");
			printf("  Relative clipping threshold. All channels with a flux density >\n  \33[36m'contsub.threshold'\33[0m times the noise will be clipped and excluded from the\n  polynomial fit.\n\n");
			printf("  Default value: \33[36m2.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "dilation", 8) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mdilation.enable\33[0m\n\n");
			printf("  Set to \33[36m'true'\33[0m to enable source mask dilation. The mask of each source will\n  be iteratively expanded outwards until the resulting increase in integrated\n  flux drops below a given threshold (parameter \33[36m'dilation.threshold'\33[0m) or the\n  maximum number of iterations is reached (set by \33[36m'dilation.iterationsXY'\33[0m,\n  \33[36m'dilation.iterations.Z'\33[0m).\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "dilation", 8) && str_n_cmp(par_str, par_size, "iterationsxy", 12))
		{
			printf("\33[1mParameter: \33[36mdilation.iterationsXY\33[0m\n\n");
			printf("  Sets the maximum number of spatial iterations for the mask dilation\n  algorithm. Once this number of iterations has been reached, mask dilation in\n  the spatial plane will stop even if the flux increase still exceeds the\n  threshold set by \33[36m'dilation.threshold'\33[0m.\n\n");
			printf("  Default value: \33[36m10\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "dilation", 8) && str_n_cmp(par_str, par_size, "iterationsz", 11))
		{
			printf("\33[1mParameter: \33[36mdilation.iterationsZ\33[0m\n\n");
			printf("  Sets the maximum number of spectral iterations for the mask dilation\n  algorithm. Once this number of iterations has been reached, mask dilation\n  along the spectral axis will stop even if the flux increase still exceeds\n  the threshold set by \33[36m'dilation.threshold'\33[0m.\n\n");
			printf("  Default value: \33[36m5\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "dilation", 8) && str_n_cmp(par_str, par_size, "threshold", 9))
		{
			printf("\33[1mParameter: \33[36mdilation.threshold\33[0m\n\n");
			printf("  If a positive value is provided, mask dilation will end when the increment\n  in the integrated flux during a single iteration drops below this value\n  times the total integrated flux (from the previous iteration), or when the\n  maximum number of iterations has been reached. Specifying a negative\n  threshold will disable flux checking altogether and always carry out the\n  maximum number of iterations.\n\n");
			printf("  Default value: \33[36m0.001\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "filter", 6) && str_n_cmp(par_str, par_size, "discardnegative", 15))
		{
			printf("\33[1mParameter: \33[36mfilter.discardNegative\33[0m\n\n");
			printf("  If set to \33[36m'false'\33[0m then SoFiA will not remove detections with negative flux.\n  Note that reliability filtering must be disabled for negative sources to be\n  retained. Also note that negative sources will not appear in moment 1 and 2\n  maps. This setting should only ever be disabled for testing or debugging\n  purposes, but never in production mode.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "filter", 6) && str_n_cmp(par_str, par_size, "minpixels", 9))
		{
			printf("\33[1mParameter: \33[36mfilter.minPixels\33[0m\n\n");
			printf("  Minimum total number of spatial and spectral pixels within the source mask\n  for detections to be considered reliable. Detections with fewer pixels will\n  be removed from the catalogue.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "filter", 6) && str_n_cmp(par_str, par_size, "minsnr", 6))
		{
			printf("\33[1mParameter: \33[36mfilter.minSNR\33[0m\n\n");
			printf("  Lower signal-to-noise limit for reliable sources. Detections that fall below\n  this threshold will be deemed unreliable and removed from the catalogue. The\n  value denotes the integrated signal-to-noise ratio, SNR = |F_sum| / [RMS *\n  sqrt(N * Omega)], of the source, where Omega is the solid angle (in pixels)\n  of the point spread function of the data, N is the number of spatial and\n  spectral pixels of the source, F_sum is the summed flux density and RMS is\n  the local RMS noise level (assumed to be constant). Note that the spectral\n  resolution is assumed to be equal to the channel width. If \33[36m'BMAJ'\33[0m and \33[36m'BMIN'\33[0m\n  are not defined in the input FITS file header then Omega will be set to 1 by\n  default, thus assuming a beam size of 1 pixel.\n\n");
			printf("  Default value: \33[36m3.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "auto", 4))
		{
			printf("\33[1mParameter: \33[36mflag.auto\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m, SoFiA will attempt to automatically flag spectral channels\n  and spatial pixels affected by interference or artefacts based on their\n  noise level. If set to \33[36m'channels'\33[0m, only spectral channels will be flagged.\n  If set to \33[36m'pixels'\33[0m, only spatial pixels will be flagged. If set to \33[36m'false'\33[0m,\n  auto-flagging will be disabled. Please see the user manual for details.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "catalog", 7))
		{
			printf("\33[1mParameter: \33[36mflag.catalog\33[0m\n\n");
			printf("  Path to a catalogue file containing two columns that specify the longitude\n  and latitude of sky positions to be flagged. Coordinate values must be in\n  the native coordinate system and units of the input data cube (e.g., RA/Dec\n  in decimal degrees). The two columns can be separated by spaces, tabulators\n  or commas. Also see \33[36m'flag.radius'\33[0m.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "cube", 4))
		{
			printf("\33[1mParameter: \33[36mflag.cube\33[0m\n\n");
			printf("  Optional path to a data cube containing flagging information. All pixels\n  with a value greater than 0 in the flagging data cube will be flagged in the\n  input data cube. The flagging cube must be of integer type and must have the\n  same dimensions as the input data cube.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "log", 3))
		{
			printf("\33[1mParameter: \33[36mflag.log\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m, write a list of the channels and pixels flagged by the\n  auto-flagger to a log file with the file name extension: \33[36m'_flags.log'\33[0m. Note\n  that if no channels or pixels are found to be in need of flagging, the log\n  file will not be written irrespective of the value of \33[36m'flag.log'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "radius", 6))
		{
			printf("\33[1mParameter: \33[36mflag.radius\33[0m\n\n");
			printf("  Radius around the sky positions listed in the catalogue provided by\n  \33[36m'flag.catalog'\33[0m that should be flagged. If \33[36m'0'\33[0m then only the nearest pixel to\n  the position will be flagged. Otherwise, pixels within the specified radius\n  around the nearest pixel will be flagged.\n\n");
			printf("  Default value: \33[36m5\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "region", 6))
		{
			printf("\33[1mParameter: \33[36mflag.region\33[0m\n\n");
			printf("  Region(s) to be flagged in the input data cube prior to processing. The\n  flagging region must contain a multiple of six comma-separated integer\n  values of the following format: \33[36m'x_min'\33[0m, \33[36m'x_max'\33[0m, \33[36m'y_min'\33[0m, \33[36m'y_max'\33[0m, \33[36m'z_min'\33[0m,\n  \33[36m'z_max'\33[0m, ... (all in units of pixels and 0-based). Pixels within those\n  regions will be set to blank in the input cube. If unset, no flagging will\n  occur.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "flag", 4) && str_n_cmp(par_str, par_size, "threshold", 9))
		{
			printf("\33[1mParameter: \33[36mflag.threshold\33[0m\n\n");
			printf("  Relative threshold in multiples of the standard deviation to be applied by\n  the automatic flagging algorithm. Only relevant if \33[36m'flag.auto'\33[0m is enabled.\n  Please see the documentation for details.\n\n");
			printf("  Default value: \33[36m5.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "data", 4))
		{
			printf("\33[1mParameter: \33[36minput.data\33[0m\n\n");
			printf("  Name of the input data cube on which to run the source finder. The absolute\n  path to the data file should be provided. If only the file name is\n  specified, the pipeline will assume the file to be located in the current\n  working directory. Currently, only the FITS file format is supported.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "gain", 4))
		{
			printf("\33[1mParameter: \33[36minput.gain\33[0m\n\n");
			printf("  Name of an optional data cube containing the gain across the image. If\n  specified, the input data cube will be divided by the gain cube prior to\n  source parameterisation to ensure that the correct flux values are\n  extracted. The gain cube must have the same dimensions as the input data\n  cube. The absolute path to the gain file should be provided. If only the\n  file name is specified, the pipeline will assume the file to be located in\n  the current working directory. Currently, only the FITS file format is\n  supported.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "invert", 6))
		{
			printf("\33[1mParameter: \33[36minput.invert\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m, invert the data cube prior to processing. This is useful\n  when searching for negative rather than positive signals such as absorption\n  lines. Note that all flux-related parameters and maps will appear with the\n  correct sign such that sources with negative flux will be negative in moment\n  maps, spectra, etc.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "mask", 4))
		{
			printf("\33[1mParameter: \33[36minput.mask\33[0m\n\n");
			printf("  File name of an input mask cube. The mask must be of integer type, and all\n  pixels with a value > 0 will be considered as part of a source. Any\n  additional pixels detected by the source finder will be added to the input\n  mask. This can be useful if the results from two different source finding\n  runs need to be combined into a single mask. The mask cube must have the\n  same dimensions as the input data cube. The absolute path to the mask file\n  should be provided. If only the file name is specified, the pipeline will\n  assume the file to be located in the current working directory. Currently,\n  only the FITS file format is supported.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "noise", 5))
		{
			printf("\33[1mParameter: \33[36minput.noise\33[0m\n\n");
			printf("  Name of an optional data cube containing the noise levels across the image.\n  If specified, the input data cube will be divided by the noise cube prior to\n  source finding to ensure that a constant source finding threshold can be\n  applied. The noise cube must have the same dimensions as the input data\n  cube. The absolute path to the noise file should be provided. If only the\n  file name is specified, the pipeline will assume the file to be located in\n  the current working directory. Currently, only the FITS file format is\n  supported. Note that either a noise cube, a weights cube or a primary beam\n  cube should be applied, but not more than one of these.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "primarybeam", 11))
		{
			printf("\33[1mParameter: \33[36minput.primaryBeam\33[0m\n\n");
			printf("  Name of an optional data cube containing the primary beam response. If\n  specified, the input data cube will be multiplied by the primary beam cube\n  prior to source finding to ensure that a constant source finding threshold\n  can be applied. The primary beam cube must have the same dimensions as the\n  input data cube. The absolute path to the primary beam file should be\n  provided. If only the file name is specified, the pipeline will assume the\n  file to be located in the current working directory. Currently, only the\n  FITS file format is supported. Note that either a noise cube, a weights cube\n  or a primary beam cube should be applied, but not more than one of these.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "region", 6))
		{
			printf("\33[1mParameter: \33[36minput.region\33[0m\n\n");
			printf("  Region of the input data cube to be searched. Only the specified region will\n  be loaded into memory and processed. A region must contain six\n  comma-separated integer values of the following format: \33[36m'x_min'\33[0m, \33[36m'x_max'\33[0m,\n  \33[36m'y_min'\33[0m, \33[36m'y_max'\33[0m, \33[36m'z_min'\33[0m, \33[36m'z_max'\33[0m (all in units of pixels and 0-based). If\n  no region is specified then the entire data cube will be loaded.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "input", 5) && str_n_cmp(par_str, par_size, "weights", 7))
		{
			printf("\33[1mParameter: \33[36minput.weights\33[0m\n\n");
			printf("  Name of an optional data cube containing the weights across the image. If\n  specified, the input data cube will be multiplied by the square root of the\n  weights cube prior to source finding to ensure that a constant source\n  finding threshold can be applied. The weights cube must have the same\n  dimensions as the input data cube. The absolute path to the weights file\n  should be provided. If only the file name is specified, the pipeline will\n  assume the file to be located in the current working directory. Currently,\n  only the FITS file format is supported. Note that either a noise cube, a\n  weights cube or a primary beam cube should be applied, but not more than one\n  of these.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mlinker.enable\33[0m\n\n");
			printf("  If \33[36m'true'\33[0m then the linker will be run to merge the raw pixels detected by\n  the source finder into coherent sources which can then be parameterised and\n  catalogued. Disabling the linker is only meaningful in two situations: (1)\n  only the raw binay source mask from the source finder is need, or (2) a\n  labelled input mask is supplied from which source catalogues and other\n  output products can be generated without running the source finder and\n  linker again.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "maxfill", 7))
		{
			printf("\33[1mParameter: \33[36mlinker.maxFill\33[0m\n\n");
			printf("  Maximum allowed filling factor of a source within its rectangular bounding\n  box, defined as the number of spatial and spectral pixels that make up the\n  source divided by the number of pixels in the bounding box. The default\n  value of \33[36m'0.0'\33[0m disables maximum filling factor filtering.\n\n");
			printf("  Default value: \33[36m0.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "maxpixels", 9))
		{
			printf("\33[1mParameter: \33[36mlinker.maxPixels\33[0m\n\n");
			printf("  Maximum allowed number of spatial and spectral pixels that a source must not\n  exceed. The default value of \33[36m'0'\33[0m disables maximum size filtering.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "maxsizexy", 9))
		{
			printf("\33[1mParameter: \33[36mlinker.maxSizeXY\33[0m\n\n");
			printf("  Maximum size of sources in the spatial dimension in pixels. Sources that\n  exceed this limit will be discarded by the linker. If the value is set to\n  \33[36m'0'\33[0m, maximum size filtering will be disabled.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "maxsizez", 8))
		{
			printf("\33[1mParameter: \33[36mlinker.maxSizeZ\33[0m\n\n");
			printf("  Maximum size of sources in the spectral dimension in pixels. Sources that\n  exceed this limit will be discarded by the linker. If the value is set to\n  \33[36m'0'\33[0m, maximum size filtering will be disabled.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "minfill", 7))
		{
			printf("\33[1mParameter: \33[36mlinker.minFill\33[0m\n\n");
			printf("  Minimum allowed filling factor of a source within its rectangular bounding\n  box, defined as the number of spatial and spectral pixels that make up the\n  source divided by the number of pixels in the bounding box. The default\n  value of \33[36m'0.0'\33[0m disables minimum filling factor filtering.\n\n");
			printf("  Default value: \33[36m0.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "minpixels", 9))
		{
			printf("\33[1mParameter: \33[36mlinker.minPixels\33[0m\n\n");
			printf("  Minimum allowed number of spatial and spectral pixels that a source must\n  have. The default value of \33[36m'0'\33[0m disables minimum size filtering.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "minsizexy", 9))
		{
			printf("\33[1mParameter: \33[36mlinker.minSizeXY\33[0m\n\n");
			printf("  Minimum size of sources in the spatial dimension in pixels. Sources that\n  fall below this limit will be discarded by the linker.\n\n");
			printf("  Default value: \33[36m5\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "minsizez", 8))
		{
			printf("\33[1mParameter: \33[36mlinker.minSizeZ\33[0m\n\n");
			printf("  Minimum size of sources in the spectral dimension in pixels. Sources that\n  fall below this limit will be discarded by the linker.\n\n");
			printf("  Default value: \33[36m5\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "positivity", 10))
		{
			printf("\33[1mParameter: \33[36mlinker.positivity\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the linker will only merge positive pixels and discard\n  all negative pixels by removing them from the mask. This option should be\n  used with extreme caution and will render the reliability filter useless. It\n  can be useful, though, if there are significant negative artefacts such as\n  residual sidelobes in the data.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "radiusxy", 8))
		{
			printf("\33[1mParameter: \33[36mlinker.radiusXY\33[0m\n\n");
			printf("  Maximum merging length in the spatial dimension. Pixels with a separation of\n  up to this value will be merged into the same source.\n\n");
			printf("  Default value: \33[36m1\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "linker", 6) && str_n_cmp(par_str, par_size, "radiusz", 7))
		{
			printf("\33[1mParameter: \33[36mlinker.radiusZ\33[0m\n\n");
			printf("  Maximum merging length in the spectral dimension. Pixels with a separation\n  of up to this value will be merged into the same source.\n\n");
			printf("  Default value: \33[36m1\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "dataformat", 10))
		{
			printf("\33[1mParameter: \33[36moutput.dataFormat\33[0m\n\n");
			printf("  Format in which data cubes and images produced by SoFiA are written. Both\n  \33[36m'fits'\33[0m for FITS images (default) and \33[36m'hdf5'\33[0m for HDF5 format are currently\n  supported.\n\n");
			printf("  Default value: \33[36mfits\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "directory", 9))
		{
			printf("\33[1mParameter: \33[36moutput.directory\33[0m\n\n");
			printf("  Full path to the directory to which all output files will be written. If\n  unset, the directory of the input data cube will be used by default.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "filename", 8))
		{
			printf("\33[1mParameter: \33[36moutput.filename\33[0m\n\n");
			printf("  File name to be used as the template for all output files. For example, if\n  \33[36m'output.filename = my_data'\33[0m then the output files will be named\n  \33[36m'my_data_cat.xml'\33[0m, \33[36m'my_data_mom0.fits'\33[0m, etc. If unset then the name of the\n  input data cube will be used as the file name template by default.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "marginaperspec", 14))
		{
			printf("\33[1mParameter: \33[36moutput.marginAperSpec\33[0m\n\n");
			printf("  If positive, padding (in channels) to be added to either side of the\n  aperture spectrum. The default is \33[36m'-1'\33[0m which automatically sets the padding\n  to the size of the source bounding box along the spectral axis (but at least\n  10 channels) such that the spectral profile of each source occupies exactly\n  one third of the spectrum. The aperture spectrum will be automatically\n  truncated at the spectral boundaries of the cube if the margin is too large.\n\n");
			printf("  Default value: \33[36m-1\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "margincubeletsxy", 16))
		{
			printf("\33[1mParameter: \33[36moutput.marginCubeletsXY\33[0m\n\n");
			printf("  Spatial padding (in pixels) around detections to be added when creating\n  cubelets and moment maps of individual sources. The same margin will be\n  applied to both spatial axes of the cube. A value of 0 will create tight\n  cutouts without any extra padding, thus minimising file sizes. The default\n  is 10 pixels.\n\n");
			printf("  Default value: \33[36m10\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "margincubeletsz", 15))
		{
			printf("\33[1mParameter: \33[36moutput.marginCubeletsZ\33[0m\n\n");
			printf("  Spectral padding (in channels) around detections to be added when creating\n  cubelets, moment maps and spectra of individual sources. A value of 0 will\n  create tight cutouts without any extra padding, thus minimising file sizes.\n  The default is 10 channels.\n\n");
			printf("  Default value: \33[36m10\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "overwrite", 9))
		{
			printf("\33[1mParameter: \33[36moutput.overwrite\33[0m\n\n");
			printf("  If \33[36m'true'\33[0m then existing output files will be overwritten without warning. If\n  \33[36m'false'\33[0m then SoFiA will refuse to run if any of the output files and\n  directories to be created already exists.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "showpreviewimage", 16))
		{
			printf("\33[1mParameter: \33[36moutput.showPreviewImage\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m and the generation of moment maps is also enabled (option\n  \33[36m'output.writeMoments'\33[0m) then SoFiA will display a low-resolution preview\n  image of the moment-0 map of all detections in the terminal. Note that this\n  will only work in modern terminals with full Unicode and 24-bit true-colour\n  support. The image may not be displayed correctly in other terminals. Mac OS\n  users will need to use either xterm with the \33[36m'-en UTF-8'\33[0m option or iTerm2 to\n  correctly show the image, as the standard Mac OS terminal has no true-colour\n  support. Due to limited terminal support, the display of preview images is\n  disabled by default.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "thresholdmom12", 14))
		{
			printf("\33[1mParameter: \33[36moutput.thresholdMom12\33[0m\n\n");
			printf("  If \33[36m'output.cubelets'\33[0m is enabled then the moment 1 and 2 maps for each\n  individual detection will be created using only those spectral channels\n  where the flux density exceeds this value times the local noise level. E.g.,\n  setting \33[36m'output.thresholdMom12 = 3.0'\33[0m would set a 3-sigma flux density\n  threshold for moments 1 and 2. Note that this setting has no effect on\n  moment 0 maps or global moment 1 and 2 maps.\n\n");
			printf("  Default value: \33[36m0.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writecatascii", 13))
		{
			printf("\33[1mParameter: \33[36moutput.writeCatASCII\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then an output source catalogue will be produced in\n  plain-text ASCII format. The catalogue file will have the suffix \33[36m'_cat.txt'\33[0m.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writecatsql", 11))
		{
			printf("\33[1mParameter: \33[36moutput.writeCatSQL\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then an output source catalogue will be produced in SQL\n  format. The catalogue file will have the suffix \33[36m'_cat.sql'\33[0m. The SQL\n  catalogue can be imported into any SQL-compatible database. A new data\n  table, named \33[36m'SoFiA-Catalogue'\33[0m by default, will be generated and filled with\n  the source parameters measured by SoFiA.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writecatxml", 11))
		{
			printf("\33[1mParameter: \33[36moutput.writeCatXML\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m, an output source catalogue will be produced in\n  VO-compatible XML format. The catalogue file will have the suffix \33[36m'_cat.xml'\33[0m\n  and can be loaded into any VO-compatible software such as TopCat.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writecubelets", 13))
		{
			printf("\33[1mParameter: \33[36moutput.writeCubelets\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then individual output products for each detected source\n  will be created, including subcubes, masks, moment maps, integrated spectra,\n  etc. The source products will be written to a sub-directory with the suffix\n  \33[36m'_cubelets'\33[0m. Each source product will be labelled with the source ID number\n  for identification.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writediagnosticplot", 19))
		{
			printf("\33[1mParameter: \33[36moutput.writeDiagnosticPlot\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then a diagnostic plot showing the mean flux density and\n  summed flux density of all detections with positive and negative flux will\n  be produced. This can be used to assess the quality of the input data and\n  source finding. The diagnostic plot will have the suffix \33[36m'_diagnostic.eps'\33[0m.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writefiltered", 13))
		{
			printf("\33[1mParameter: \33[36moutput.writeFiltered\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then a data cube containing the filtered input data will be\n  written in FITS file format. This contains the data values after running all\n  of the preprocessing filters enabled in SoFiA (if any), e.g. noise scaling\n  or data flagging. The filtered data cube will have the suffix\n  \33[36m'_filtered.fits'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writekarma", 10))
		{
			printf("\33[1mParameter: \33[36moutput.writeKarma\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then a Karma annotation file will be created that contains\n  the source IDs of all detections in the catalogue. This can be used to\n  display source IDs on output images in Karma packages such as \33[36m'kvis'\33[0m. The\n  Karma annotation file will have the suffix \33[36m'_cat.ann'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writelogfile", 12))
		{
			printf("\33[1mParameter: \33[36moutput.writeLogFile\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m (default), SoFiA will create a log file containing a copy\n  of all output messages produced by the pipeline. The log file will follow\n  the same settings and conventions as the rest of the output files. Logging\n  can be disabled by setting this parameter to \33[36m'false'\33[0m.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writemask", 9))
		{
			printf("\33[1mParameter: \33[36moutput.writeMask\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then a data cube containing the final source mask produced\n  by the source finder will be written in FITS file format. The pixel values\n  in the source mask will correspond to the respective source ID numbers in\n  the catalogue. The mask cube will have the suffix \33[36m'_mask.fits'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writemask2d", 11))
		{
			printf("\33[1mParameter: \33[36moutput.writeMask2d\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then an image containing a two-dimensional spatial\n  projection of the 3D mask cube will be written in FITS file format. The 2D\n  mask image will have the suffix \33[36m'_mask-2d.fits'\33[0m. Note that some sources may\n  be partially or fully hidden behind others in this 2D projection.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writemoments", 12))
		{
			printf("\33[1mParameter: \33[36moutput.writeMoments\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then images of the spectral moments 0, 1 and 2 as well as\n  the number of channels and integrated signal-to-noise ratio in each pixel of\n  the moment 0 map will be written in FITS format. The maps will have the\n  suffixes \33[36m'_mom0.fits'\33[0m, \33[36m'_mom1.fits'\33[0m, \33[36m'_mom2.fits'\33[0m, \33[36m'_chan.fits'\33[0m and\n  \33[36m'_snr.fits'\33[0m. Note that moments 1 and 2 and the number of channels/SNR will\n  not be created if the input data cube is only two-dimensional.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writenoise", 10))
		{
			printf("\33[1mParameter: \33[36moutput.writeNoise\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m and local noise scaling is enabled then a data cube\n  containing the measured local noise values will be written in FITS file\n  format. The noise cube will have the suffix \33[36m'_noise.fits'\33[0m. If only spectral\n  noise scaling is enabled then the measured noise in each channel (in the\n  native flux density units of the data cube) will be written to a plain-text\n  file with the suffix \33[36m'_noise.txt'\33[0m instead.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writepv", 7))
		{
			printf("\33[1mParameter: \33[36moutput.writePV\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then position-velocity diagrams along the kinematic major\n  and minor axis of the data cube and mask cube of each detection will be\n  written in FITS file format. Note that \33[36m'output.writeCubelets'\33[0m must also be\n  set to \33[36m'true'\33[0m. The resulting PV diagrams will have the suffixes \33[36m'_pv.fits'\33[0m,\n  \33[36m'_pv_min.fits'\33[0m, \33[36m'_pv_mask.fits'\33[0m and \33[36m'_pv_min_mask.fits'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "output", 6) && str_n_cmp(par_str, par_size, "writerawmask", 12))
		{
			printf("\33[1mParameter: \33[36moutput.writeRawMask\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then a data cube containing the raw binary source mask\n  produced by the source finder prior to linking will be written in FITS file\n  format. The raw mask cube will have the suffix \33[36m'_mask-raw.fits'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "parameter", 9) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mparameter.enable\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the parametrisation module will be enabled to\n  determine the basic parameters of every detected source.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "parameter", 9) && str_n_cmp(par_str, par_size, "offset", 6))
		{
			printf("\33[1mParameter: \33[36mparameter.offset\33[0m\n\n");
			printf("  If set to \33[36m'false'\33[0m and a region of the data cube is read in using the\n  \33[36m'input.region'\33[0m parameter then the position parameters \33[36m'x'\33[0m, \33[36m'y'\33[0m, \33[36m'z'\33[0m,\n  \33[36m'x_min'\33[0m, \33[36m'x_max'\33[0m, \33[36m'y_min'\33[0m, \33[36m'y_max'\33[0m, \33[36m'z_min'\33[0m, \33[36m'z_max'\33[0m, \33[36m'x_peak'\33[0m, \33[36m'y_peak'\33[0m,\n  \33[36m'z_peak'\33[0m, \33[36m'z_w20'\33[0m, \33[36m'z_w50'\33[0m and \33[36m'z_wm50'\33[0m in the source catalogue will be\n  specified relative to the region. If set to \33[36m'true'\33[0m then the position\n  parameters will instead be relative to the full cube. Note that the\n  auto-flagging log file will also adhere to this setting.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "parameter", 9) && str_n_cmp(par_str, par_size, "physical", 8))
		{
			printf("\33[1mParameter: \33[36mparameter.physical\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then SoFiA will attempt to convert relevant parameters to\n  physical units. This involves conversion of channel widths to\n  frequency/velocity units and division of flux-based parameters by the solid\n  angle of the beam. For this to work, the relevant header parameters,\n  including \33[36m'CTYPE3'\33[0m, \33[36m'CDELT3'\33[0m, \33[36m'BMAJ'\33[0m and \33[36m'BMIN'\33[0m, must have been correctly\n  set. It is further assumed that the beam does not vary with frequency or\n  position.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "parameter", 9) && str_n_cmp(par_str, par_size, "prefix", 6))
		{
			printf("\33[1mParameter: \33[36mparameter.prefix\33[0m\n\n");
			printf("  Prefix to be used in source names. The default prefix is \33[36m'SoFiA'\33[0m, and the\n  resulting default source name is \33[36m'SoFiA Jhhmmss.ss-ddmmss.s'\33[0m for J2000\n  equatorial coordinates (and likewise for other coordinate types).\n\n");
			printf("  Default value: \33[36mSoFiA\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "parameter", 9) && str_n_cmp(par_str, par_size, "wcs", 3))
		{
			printf("\33[1mParameter: \33[36mparameter.wcs\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then SoFiA will attempt to convert the source centroid\n  position (\33[36m'x'\33[0m, \33[36m'y'\33[0m, \33[36m'z'\33[0m) to world coordinates using the WCS information\n  stored in the FITS file header. In addition, spectra and moment map units\n  will be converted from channels to WCS units as well.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "pipeline", 8) && str_n_cmp(par_str, par_size, "pedantic", 8))
		{
			printf("\33[1mParameter: \33[36mpipeline.pedantic\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the pipeline will terminate with an error message if\n  an unknown parameter name is encountered in the input parameter file. If set\n  to \33[36m'false'\33[0m then unknown parameters will be ignored and only prompt a\n  warning.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "pipeline", 8) && str_n_cmp(par_str, par_size, "threads", 7))
		{
			printf("\33[1mParameter: \33[36mpipeline.threads\33[0m\n\n");
			printf("  Sets the maximum number of CPU threads that multi-threaded algorithms within\n  SoFiA are allowed to utilise. If set to \33[36m'0'\33[0m (default value) then the\n  \33[36m'OMP_NUM_THREADS'\33[0m environment variable will be used to control the number of\n  threads. If \33[36m'OMP_NUM_THREADS'\33[0m is undefined or the user-defined value of\n  \33[36m'pipeline.threads'\33[0m exceeds the number of available threads then all CPU\n  cores will be utilised which minimises the runtime of the pipeline at the\n  cost of maximal CPU load.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "pipeline", 8) && str_n_cmp(par_str, par_size, "verbose", 7))
		{
			printf("\33[1mParameter: \33[36mpipeline.verbose\33[0m\n\n");
			printf("  Determines the level of output messages produced by the pipeline. Additional\n  warning messages can be enabled by setting the value to \33[36m'true'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "autokernel", 10))
		{
			printf("\33[1mParameter: \33[36mreliability.autoKernel\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then SoFiA will try to automatically determine the optimal\n  reliability kernel scale factor by iteratively increasing the kernel size\n  until the absolute value of the median of the Skellam distribution decreases\n  below \33[36m'reliability.tolerance'\33[0m. If the algorithm fails to converge after\n  \33[36m'reliability.iterations'\33[0m steps then the default value of\n  \33[36m'reliability.scaleKernel'\33[0m will be used instead.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "catalog", 7))
		{
			printf("\33[1mParameter: \33[36mreliability.catalog\33[0m\n\n");
			printf("  Path to a file containing positions on the sky to be excluded from the\n  reliability analysis. The file must contain two columns separated by a\n  space, tabulator or comma that specify the longitude and latitude of the\n  position to be excluded in the native WCS coordinates and units of the input\n  FITS file (e.g., RA/Dec in decimal degrees). Negative detections which\n  contain any of those positions within their bounding box will be excluded\n  from the reliability analysis, although they will still show up in the\n  reliability plot.\n\n");
			printf("  Default value: \33[3mno default\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "debug", 5))
		{
			printf("\33[1mParameter: \33[36mreliability.debug\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m and the reliability module is enabled then two catalogue\n  files containing relevant reliability parameters of negative and positive\n  detections are created for debugging purposes. The catalogues will be\n  written in VOTable format with the suffixes \33[36m'_rel_cat_neg.xml'\33[0m and\n  \33[36m'_rel_cat_pos.xml'\33[0m.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mreliability.enable\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then reliability calculation and filtering will be enabled.\n  This will determine the reliability of each detection with positive total\n  flux by comparing the density of positive and negative detections in a\n  three-dimensional parameter space. Sources below the specified reliability\n  threshold will be discarded. Note that this requires a sufficiently large\n  number of negative detections to be accurate and hence a sufficiently large\n  data cube combined with a somewhat lower source finding threshold.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "iterations", 10))
		{
			printf("\33[1mParameter: \33[36mreliability.iterations\33[0m\n\n");
			printf("  Maximum number of iterations of the reliability kernel auto-scaling\n  algorithm. If convergence is not achieved within this number of iterations\n  then a scaling factor of \33[36m'reliability.scaleKernel'\33[0m will instead be applied.\n\n");
			printf("  Default value: \33[36m30\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "parameters", 10))
		{
			printf("\33[1mParameter: \33[36mreliability.parameters\33[0m\n\n");
			printf("  Parameter space to be used in deriving the reliability of detections. This\n  must be a list of parameters the number of which defines the dimensionality\n  of the parameter space. Possible values are \33[36m'peak'\33[0m for the peak flux\n  density, \33[36m'sum'\33[0m for the summed flux density, \33[36m'mean'\33[0m for mean flux density,\n  \33[36m'chan'\33[0m for the number of spectral channels, \33[36m'pix'\33[0m for the total number of\n  spatial and spectral pixels, \33[36m'fill'\33[0m for the filling factor, \33[36m'std'\33[0m for the\n  standard deviation, \33[36m'skew'\33[0m for the skewness and \33[36m'kurt'\33[0m for the kurtosis\n  across the source mask. Flux densities will be divided by the global noise\n  level. \33[36m'peak'\33[0m, \33[36m'sum'\33[0m, \33[36m'mean'\33[0m, \33[36m'pix'\33[0m and \33[36m'fill'\33[0m will be logarithmic, all\n  other parameters linear.\n\n");
			printf("  Default value: \33[36mpeak, sum, mean\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "plot", 4))
		{
			printf("\33[1mParameter: \33[36mreliability.plot\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m, diagnostic plots (in EPS format) will be created to allow\n  the quality of the reliability estimation to be assessed. It is advisable to\n  generate and inspect these plots to ensure that the outcome of the\n  reliability filtering procedure is satisfactory.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "scalekernel", 11))
		{
			printf("\33[1mParameter: \33[36mreliability.scaleKernel\33[0m\n\n");
			printf("  When estimating the density of positive and negative detections in parameter\n  space, the size of the Gaussian kernel used in this process is determined\n  from the covariance of the distribution of negative detections in parameter\n  space. This parameter setting can be used to scale that kernel size by a\n  constant factor.\n\n");
			printf("  Default value: \33[36m0.4\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "threshold", 9))
		{
			printf("\33[1mParameter: \33[36mreliability.threshold\33[0m\n\n");
			printf("  Reliability threshold in the range of 0 to 1. Sources with a reliability\n  below this threshold will be discarded.\n\n");
			printf("  Default value: \33[36m0.9\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "reliability", 11) && str_n_cmp(par_str, par_size, "tolerance", 9))
		{
			printf("\33[1mParameter: \33[36mreliability.tolerance\33[0m\n\n");
			printf("  Convergence tolerance for the reliability kernel auto-scaling algorithm.\n  Convergence is achieved when the absolute value of the median of the Skellam\n  distribution drops below this tolerance.\n\n");
			printf("  Default value: \33[36m0.05\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.enable\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then noise scaling will be enabled. The purpose of the\n  noise scaling module is to measure the noise level in the input data cube\n  and then divide the input cube by that noise level. This can be used to\n  correct for any spatial and/or spectral noise variations in the input data\n  cube prior to running the source finder.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "fluxrange", 9))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.fluxRange\33[0m\n\n");
			printf("  Flux density range to be used in the noise measurement. If set to \33[36m'negative'\33[0m\n  or \33[36m'positive'\33[0m then only pixels with negative or positive flux density will\n  be used, respectively. This can be helpful to prevent real emission or\n  artefacts from affecting the noise measurement. If set to \33[36m'full'\33[0m then all\n  pixels will be used in the noise measurement irrespective of their flux\n  density.\n\n");
			printf("  Default value: \33[36mnegative\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "gridxy", 6))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.gridXY\33[0m\n\n");
			printf("  Size of the spatial grid by which the local noise measurement window is\n  moved across the data cube. It must be an odd integer value. If set to \33[36m'0'\33[0m\n  then the spatial grid size will default to half the spatial window size. It\n  is also possible to supply a comma-separated list of grid sizes for multiple\n  iterations of noise scaling. Also see \33[36m'scaleNoise.gridZ'\33[0m.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "gridz", 5))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.gridZ\33[0m\n\n");
			printf("  Size of the spectral grid by which the local noise measurement window is\n  moved across the data cube. It must be an odd integer value. If set to \33[36m'0'\33[0m\n  then the spectral grid size will default to half the spectral window size.\n  It is also possible to supply a comma-separated list of grid sizes for\n  multiple iterations of noise scaling. Also see \33[36m'scaleNoise.gridXY'\33[0m.\n\n");
			printf("  Default value: \33[36m0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "interpolate", 11))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.interpolate\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then linear interpolation will be used to interpolate the\n  measured local noise values in between grid points. If set to \33[36m'false'\33[0m then\n  the entire grid cell will instead be filled with the measured noise value.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "mode", 4))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.mode\33[0m\n\n");
			printf("  Noise scaling mode. If set to \33[36m'spectral'\33[0m then the noise level will be\n  determined in each spectral channel by measuring the noise within each image\n  plane. This is useful for data cubes where the noise varies with frequency.\n  If set to \33[36m'local'\33[0m then the noise level will be measured locally in a window\n  running across the entire data cube in all three dimensions. This is useful\n  for data cubes with more complex spatial and spectral noise variations, e.g.\n  interferometric data with primary-beam correction applied.\n\n");
			printf("  Default value: \33[36mspectral\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "scfind", 6))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.scfind\33[0m\n\n");
			printf("  If \33[36m'true'\33[0m and global or local noise scaling is enabled then noise scaling\n  will additionally be applied after each smoothing operation in the S+C\n  finder. This might be useful in certain situations where large-scale\n  artefacts are present in interferometric data. However, this feature should\n  be used with great caution as it has the potential to do more harm than\n  good.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "statistic", 9))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.statistic\33[0m\n\n");
			printf("  Statistic to be used in the noise measurement process. Possible values are\n  \33[36m'std'\33[0m, \33[36m'mad'\33[0m and \33[36m'gauss'\33[0m for standard deviation, median absolute deviation\n  and fitting of a Gaussian function to the flux histogram, respectively.\n  Standard deviation is by far the fastest algorithm, but it is also the least\n  robust with respect to emission and artefacts in the data. Median absolute\n  deviation and Gaussian fitting are far more robust in the presence of\n  strong, extended emission and artefacts, but will take slightly more time.\n\n");
			printf("  Default value: \33[36mmad\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "windowxy", 8))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.windowXY\33[0m\n\n");
			printf("  Spatial size of the window used in determining the local noise level. It\n  must be an odd integer value. If set to \33[36m'0'\33[0m then the pipeline will use the\n  default value instead. It is also possible to supply a comma-separated list\n  of window sizes for multiple iterations of noise scaling. Also see\n  \33[36m'scaleNoise.windowZ'\33[0m.\n\n");
			printf("  Default value: \33[36m25\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scalenoise", 10) && str_n_cmp(par_str, par_size, "windowz", 7))
		{
			printf("\33[1mParameter: \33[36mscaleNoise.windowZ\33[0m\n\n");
			printf("  Spectral size of the window used in determining the local noise level. It\n  must be an odd integer value. If set to \33[36m'0'\33[0m then the pipeline will use the\n  default value instead. It is also possible to supply a comma-separated list\n  of window sizes for multiple iterations of noise scaling. Also see\n  \33[36m'scaleNoise.windowXY'\33[0m.\n\n");
			printf("  Default value: \33[36m15\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mscfind.enable\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the Smooth + Clip (S+C) finder will be enabled. The\n  S+C finder operates by iteratively smoothing the data cube with a\n  user-defined set of spatial and spectral smoothing kernels, measuring the\n  noise level at each smoothing scale and adding all pixels with an absolute\n  flux density above a user-defined relative threshold (parameter\n  \33[36m'scfind.threshold'\33[0m) to the source detection mask.\n\n");
			printf("  Default value: \33[36mtrue\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "fluxrange", 9))
		{
			printf("\33[1mParameter: \33[36mscfind.fluxRange\33[0m\n\n");
			printf("  Flux range to be used in the S+C finder noise measurement. If set to\n  \33[36m'negative'\33[0m or \33[36m'positive'\33[0m then only pixels with negative or positive flux\n  density will be used, respectively. This can be useful to prevent real\n  emission or artefacts from affecting the noise measurement. If set to \33[36m'full'\33[0m\n  then all pixels will be used in the noise measurement irrespective of their\n  flux.\n\n");
			printf("  Default value: \33[36mnegative\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "kernelsxy", 9))
		{
			printf("\33[1mParameter: \33[36mscfind.kernelsXY\33[0m\n\n");
			printf("  Comma-separated list of spatial Gaussian kernel sizes to apply. The\n  individual kernel sizes must be floating-point values and denote the full\n  width at half maximum (FWHM) of the 2D Gaussian filter used to smooth the\n  data in the spatial domain. A value of \33[36m'0'\33[0m means that no spatial smoothing\n  will be applied.\n\n");
			printf("  Default value: \33[36m0, 3, 6\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "kernelsz", 8))
		{
			printf("\33[1mParameter: \33[36mscfind.kernelsZ\33[0m\n\n");
			printf("  Comma-separated list of spectral boxcar kernel sizes to apply. The\n  individual kernel sizes must be odd integer values of 3 or greater and\n  denote the full width of the boxcar filter used to smooth the data in the\n  spectral domain. A value of \33[36m'0'\33[0m means that no spectral smoothing will be\n  applied.\n\n");
			printf("  Default value: \33[36m0, 3, 7, 15\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "replacement", 11))
		{
			printf("\33[1mParameter: \33[36mscfind.replacement\33[0m\n\n");
			printf("  Before smoothing the data cube during an S+C iteration, every pixel in the\n  data cube that was already detected by the S+C finder in a previous\n  iteration will be replaced by this value multiplied by the original noise\n  level in the non-smoothed data cube while keeping the original sign of the\n  data value. The purpose of this feature is to prevent bright emission from\n  being smeared out too much when convolving with large spatial and spectral\n  filters. It can be disabled altogether by setting \33[36m'scfind.replacement'\33[0m to a\n  negative value.\n\n");
			printf("  Default value: \33[36m2.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "statistic", 9))
		{
			printf("\33[1mParameter: \33[36mscfind.statistic\33[0m\n\n");
			printf("  Statistic to be used in the S+C finder noise measurement process. Possible\n  values are \33[36m'std'\33[0m, \33[36m'mad'\33[0m and \33[36m'gauss'\33[0m for standard deviation, median absolute\n  deviation and fitting of a Gaussian function to the flux histogram,\n  respectively. Standard deviation is by far the fastest algorithm, but it is\n  also the least robust with respect to emission and artefacts in the data.\n  Median absolute deviation and Gaussian fitting are far more robust in the\n  presence of strong, extended emission or artefacts, but will take slightly\n  more time.\n\n");
			printf("  Default value: \33[36mmad\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "scfind", 6) && str_n_cmp(par_str, par_size, "threshold", 9))
		{
			printf("\33[1mParameter: \33[36mscfind.threshold\33[0m\n\n");
			printf("  Flux threshold to be used by the S+C finder relative to the measured noise\n  level in each smoothing iteration. In practice, values in the range of about\n  3 to 5 have proven to be useful in most situations, with lower values in\n  that range requiring use of the reliability filter to reduce the number of\n  false detections. Larger values are more robust in the presence of\n  artefacts, but will result in a reduced completeness of the source\n  catalogue.\n\n");
			printf("  Default value: \33[36m5.0\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "threshold", 9) && str_n_cmp(par_str, par_size, "enable", 6))
		{
			printf("\33[1mParameter: \33[36mthreshold.enable\33[0m\n\n");
			printf("  If set to \33[36m'true'\33[0m then the threshold finder will be enabled. The threshold\n  finder is a very basic source finder which simply applies a fixed threshold\n  (either absolute or relative to the noise) to the original data cube. It can\n  be useful if a simple flux threshold is to be applied to a pre-processed or\n  filtered data cube.\n\n");
			printf("  Default value: \33[36mfalse\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "threshold", 9) && str_n_cmp(par_str, par_size, "fluxrange", 9))
		{
			printf("\33[1mParameter: \33[36mthreshold.fluxRange\33[0m\n\n");
			printf("  Flux range to be used in the threshold finder noise measurement. If set to\n  \33[36m'negative'\33[0m or \33[36m'positive'\33[0m then only pixels with negative or positive flux\n  density will be used, respectively. This can be helpful to prevent real\n  emission or artefacts from affecting the noise measurement. If set to \33[36m'full'\33[0m\n  then all pixels will be used in the noise measurement irrespective of their\n  flux.\n\n");
			printf("  Default value: \33[36mnegative\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "threshold", 9) && str_n_cmp(par_str, par_size, "mode", 4))
		{
			printf("\33[1mParameter: \33[36mthreshold.mode\33[0m\n\n");
			printf("  If set to \33[36m'absolute'\33[0m then the flux threshold of the threshold finder will be\n  interpreted as an absolute flux density threshold in the native flux unit of\n  the input data cube. If set to \33[36m'relative'\33[0m then the threshold will be\n  relative to the noise level in the input data cube.\n\n");
			printf("  Default value: \33[36mrelative\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "threshold", 9) && str_n_cmp(par_str, par_size, "statistic", 9))
		{
			printf("\33[1mParameter: \33[36mthreshold.statistic\33[0m\n\n");
			printf("  Statistic to be used in the noise measurement process if \33[36m'threshold.mode'\33[0m is\n  set to \33[36m'relative'\33[0m. Possible values are \33[36m'std'\33[0m, \33[36m'mad'\33[0m and \33[36m'gauss'\33[0m for standard\n  deviation, median absolute deviation and fitting of a Gaussian function to\n  the flux histogram, respectively. Standard deviation is by far the fastest\n  algorithm, but it is also the least robust with respect to emission and\n  artefacts in the data. Median absolute deviation and Gaussian fitting are\n  far more robust in the presence of strong, extended emission or artefacts,\n  but will usually take slightly more time.\n\n");
			printf("  Default value: \33[36mmad\33[0m\n\n");
		}
		else if(str_n_cmp(mod_str, mod_size, "threshold", 9) && str_n_cmp(par_str, par_size, "threshold", 9))
		{
			printf("\33[1mParameter: \33[36mthreshold.threshold\33[0m\n\n");
			printf("  Flux threshold to be applied by the threshold finder. Depending on the\n  \33[36m'threshold.mode'\33[0m parameter, this can either be absolute (in native flux\n  units of the input data cube) or relative to the noise level of the cube.\n\n");
			printf("  Default value: \33[36m5.0\33[0m\n\n");
		}
		
		
		// WARNING: Do not accidentally overwrite anything below this line!
		else
		{
			printf("  Sorry, no information available on '%s'.\n\n", topic);
			success = 1;
		}
	}
	
	// Clean up
	String_delete(mod_name);
	String_delete(par_name);
	
	return success;
}
