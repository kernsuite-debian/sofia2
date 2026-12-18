// ____________________________________________________________________ //
//                                                                      //
// SoFiA 2 (Help.h) - Source Finding Application                        //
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

/// @file   Help.h
/// @author Tobias Westmeier
/// @date   18/12/2024
/// @brief  Class for providing inline help with SoFiA to users (header).


#ifndef HELP_H
#define HELP_H

#include "common.h"
#include "Logger.h"


// ----------------------------------------------------------------- //
// Class 'Help'                                                      //
// ----------------------------------------------------------------- //
// The purpose of this class is to provide a simple inline help      //
// system to users of SoFiA to supply basic information on modules   //
// and parameter settings offered by the software.                   //
// ----------------------------------------------------------------- //

typedef CLASS Help Help;

// Constructor and destructor
PUBLIC Help         *Help_new        (const bool formatting, Logger *logger);
PUBLIC void          Help_delete     (Help *self);

// Methods
PUBLIC int           Help_print      (const Help *self, char *topic);

#endif
