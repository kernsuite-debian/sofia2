# SoFiA – Source Finding Application

#### 🌎 [Wiki](https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/home) ┊ 🕮 [User Manual](https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/documents/SoFiA-2_User_Manual.pdf) ┊ 🎓︎ [Tutorial](https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/SoFiA-Tutorial) ┊ ⚙ [Control Parameters](https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/SoFiA-2-Control-Parameters) ┊ 💻 [Stable Releases](https://gitlab.com/SoFiA-Admin/SoFiA-2/-/releases)

This repository contains the HI Source Finding Application (SoFiA), a **source finding pipeline** originally designed to detect and characterise galaxies in 3D extragalactic HI data cubes. It is strongly recommended to download and install the most recent **stable release** of SoFiA (https://gitlab.com/SoFiA-Admin/SoFiA-2/-/releases) as current development versions may be unstable or contain experimental and undocumented features.


## Features of SoFiA

* Written in **C** and **multi-threaded**, making it intrinsically fast and efficient
* Significantly **less memory** usage than the old SoFiA 1.x
* Only a **single external dependency** (either WCSLIB or AST), making it easy to compile and run on any machine with a Linux/Unix operating system with the GCC compiler and either WCSLIB or AST installed
* Optional **graphical user interface** based on Qt (https://gitlab.com/SoFiA-Admin/sofia-gui)
* Optional wrapper named **SoFiA-X** for distributed processing on multiple HPC nodes (https://github.com/AusSRC/SoFiAX)
* Experimental support for **HDF5** output (but no input yet)
* Experimental **Python bindings**, allowing SoFiA to be invoked from within Python


## Prerequisites

The following software is required before SoFiA can be installed:

* Operating system: **Linux**, **Mac OS** or **Microsoft Windows**
* **GNU C compiler** (GCC) version 4.8 or higher (https://gcc.gnu.org/)
* GNU **make** version 4 or higher (https://www.gnu.org/software/make/)
* Either **WCSLIB** version 7 or higher (https://www.atnf.csiro.au/people/mcalabre/WCS/) or **AST** (http://starlink.eao.hawaii.edu/starlink/AST)

The following dependencies are optional:

* **HDF5 library** (https://github.com/HDFGroup/hdf5) for experimental HDF5 output
* **pybind11** (https://github.com/pybind/pybind11) for experimental Python bindings

GCC, make, WCSLIB and AST are all freely available. Note that earlier versions of GCC, make or WCSLIB might work as well, but this has not been tested. In principle, other compilers which are compatible with GCC and support the C99 standard might also work, e.g. Apple’s Clang compiler or the Intel C compiler, possibly with some minor tweaking of the installation procedure.

The SoFiA source code also complies with the C++11 standard. Hence, a C++ compiler such as `g++` can alternatively be used to compile SoFiA if needed for some reason, although we recommend using a C compiler by default.

You may want to first check if WCSLIB is either already installed or available from your operating system’s software repository (`wcslib-dev` package on Ubuntu/Debian; `wcslib-devel` on Fedora/CentOS/Red Hat; `wcslib` on MacOS/Homebrew) before attempting to install it manually.

SoFiA now offers experimental support for writing output data cubes and images in **HDF5** format. HDF5 support is optional and requires the HDF5 library (https://github.com/HDFGroup/hdf5) to be installed. HDF5 might be available through your operating system’s package manager.


## Installation – Linux / Mac OS

SoFiA uses `make` for compilation and installation. Once all prerequisites have been successfully installed, download the latest stable release of SoFiA from https://gitlab.com/SoFiA-Admin/SoFiA-2/-/releases. Then unpack the archive in a directory of your choice, open a terminal, navigate to the SoFiA code directory and run the commend

    make OMP=true

to compile SoFiA using the C compiler and with **multi-threading** enabled. The `OMP` parameter is optional and will use OpenMP for multi-threading. If your compiler does not support OpenMP then this parameter can simply be omitted to install a single-threaded version of SoFiA, although SoFiA will be significantly slower in single-threaded mode.

If a **compilation error** related to WCSLIB occurs, ensure that WCSLIB is installed in a standard location where it can be found by the compiler. See the “Troubleshooting” section below for more information on how to deal with compilation errors. Then run `make` again to check if the problem has been resolved.

If you wish to use AST instead of WCSLIB for world coordinate transformation then you can provide the additional `WCS=AST` option when running `make`. This requires the AST library to be installed in a place where it can be found by the compiler.

Instead of the C compiler you can also use a C++ compiler to compile SoFiA. This can be achieved by running `make` with the additional `LANG=C++` option. However, we generally recommend using the C compiler unless there are special circumstances, as the C compiler typically produces more efficient machine code.

Once SoFiA has been successfully compiled, you can optionally install it in `/usr/bin` by running

    sudo make install

This will make the `sofia` executable globally accessible such that you can run it in any terminal by simply typing `sofia`. If you do not have root access on your computer or prefer to install SoFiA in a different location, you can use the `DESTDIR` option to specify a different installation directory, e.g. `make install DESTDIR=/usr/local/bin`.

Lastly, you can optionally choose to clean up and remove all of the temporary object code produced during compilation, which will no longer be needed, by running

    make clean

Overview of all installation options available in `make`:

| Option        | Description                                                       |
| ------------- | ----------------------------------------------------------------- |
| `OMP=true`    | Enable multi-threading using OpenMP (default: `false`)            |
| `WCS=AST`     | Use AST instead of WCSLIB for WCS conversions (default: `WCSLIB`) |
| `HDF5=true`   | Enable HDF5 support for SoFiA output products (default: `false`)  |
| `LANG=C++`    | Use C++ instead of C compiler (default: `C`)                      |
| `CC=`...      | Name of (or full path to) C compiler (default: `gcc`)             |
| `CXX=`...     | Name of (or full path to) C++ compiler (default: `g++`)           |
| `DESTDIR=`... | Installation directory of SoFiA executable (default: `/usr/bin`)  |
| `OPENMP=`...  | OpenMP compiler flag (default: `-fopenmp`)                        |

**NOTE:** Others may have created alternative ways of downloading and installing SoFiA. As we have no control over such third-party distributions or packages, we cannot provide any support for installation methods other than the one described here. If you have installed SoFiA through a third-party repository, please contact the administrator of that package in the case of installation issues.

### HDF5 support

If you require output images and data cubes in HDF5 instead of FITS format, you can try SoFiA’s experimental HDF5 support. HDF5 support can be enabled by running `make` with the additional `HDF5=true` option. This requires the **HDF5 library** to be installed (see Section “Prerequisites”). In addition, the SoFiA pipeline needs to be run with the option `output.dataFormat = hdf5` to switch from FITS to HDF5 output. Note that SoFiA currently only offers to create output files in HDF5 format, but input data files must still be in FITS format.

### Python bindings

SoFiA now also offers experimental Python bindings to allow the pipeline to be invoked directly from within Python. For this to work, the **pybind11** library (https://github.com/pybind/pybind11) must be installed as an additional dependency. Assuming the prerequisites have been fulfilled on your machine, the Python bindings to SoFiA can be installed using `pip` by navigating to the SoFiA base directory and running the command

    pip install .

By default, SoFiA will be installed using OpenMP and WCSLIB. It may be possible to use AST instead of WCSLIB by editing the `pyproject.toml` and `setup.py` files, although this is not officially supported.

Once the Python bindings are installed, SoFiA can be directly invoked from within Python, e.g.

``` python
import sofia
sofia.run_pipeline("input.data=my_data_cube.fits", "scfind.threshold=3.8")
```

When using the Python bindings, parameter settings are not read from a parameter file, but are directly passed on to the `run_pipeline()` function as arguments. For example, the code shown above would run SoFiA on an input data cube named `my_data_cube.fits` using a detection threshold of 3.8σ.


## Installation – Microsoft Windows

As compilation of SoFiA from source is more complicated under Windows, we instead provide a pre-compiled executable of SoFiA for Windows users. Windows users first need to download the two files `sofia.exe` and `cminpack.dll` for the desired stable version of SoFiA from the following location:

* SoFiA 2.7: https://gitlab.com/-/snippets/5980149

In order to run SoFiA, the two files must be placed in a directory that is in the user’s `PATH`. Alternatively, the actual location of the files can be manually added to the user’s `PATH` in the following way:

1. Right-click “My Computer” (either on the desktop or in the start menu).
2. In the “System Properties” dialog box, click the “Advanced” tab.
3. Click on “Environment Variables”.
4. In the top list, scroll down to the `PATH` variable under “user variables”, select it and click “Edit”.
5. Add the location where `sofia.exe` and `cminpack.dll` reside.

It should now be possible to run `sofia.exe` from the command line in a Windows PowerShell in any directory where the data reside.


## Installation – Docker

We also provide official Docker containers for all stable releases of SoFiA. These are available from https://hub.docker.com/r/sofiapipeline/sofia2. Note that Docker images can also be run in Singularity (see https://docs.sylabs.io/guides/latest/user-guide/singularity_and_docker.html). However, due to the significant overhead imposed by pre-packaged containers, we strongly advise users to compile SoFiA from source, which is straightforward using the instructions above and will use significantly less disc space.


## Troubleshooting

If you encounter installation errors while running `make`, the problem will almost certainly be due to the inability of the compiler to find the WCSLIB or AST library installation on your computer. Please consult the [Troubleshooting section](https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/home#troubleshooting) on the wiki for instructions on how to resolve this problem.


## Documentation

An overview of all control parameters as well as a PDF copy of the SoFiA User Manual can be found on the **SoFiA wiki** at https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/home. The wiki also contains a small test data cube and parameter file that users can download to verify their SoFiA installation. New users may also want to check the **SoFiA tutorial** which is available at https://gitlab.com/SoFiA-Admin/SoFiA-2/-/wikis/SoFiA-Tutorial.

SoFiA also comes with an **internal help system** which provides information on the different modules and parameter settings. The help system can be accessed by typing

    sofia -h [<topic>]

where `<topic>` is the optional name of a module or parameter setting.


## Additional tools

Several useful tools have been developed to help with running SoFiA or process the output produced by the pipeline:

* **SoFiA GUI** is an optional graphical user interface for SoFiA.  
  Download: https://gitlab.com/SoFiA-Admin/sofia-gui
* **SoFiA-X** is a parallel wrapper around SoFiA that can be used to process large data cubes in a supercomputing environment.  
  Download: https://github.com/AusSRC/SoFiAX
* **OptiFind** is a wrapper around SoFiA that can be used to search for HI emission in small regions of a data cube as defined by an input catalogue.  
  Download: https://gitlab.com/SoFiA-Admin/OptiFind
* **SoFiA Image Pipeline** is a powerful Python script for generating plots of SoFiA output products, including images, spectra and PV diagrams.  
  Download: https://github.com/kmhess/SoFiA-image-pipeline
* **SpecPlot** is a tool for producing publication-ready plots of integrated spectra from SoFiA.  
  Download: https://gitlab.com/SoFiA-Admin/SpecPlot
* **BusyFit** is a tool for fitting the Busy Function to an integrated spectrum for the purpose of accurate parameterisation.  
  Download: https://gitlab.com/SoFiA-Admin/BusyFit
* **deblend_sofia_detections** is a Python tool using the watershed algorithm for deblending confused SoFiA detections.  
  Download: https://github.com/PeterKamphuis/deblend_sofia_detections/


## Citation

Users are requested to cite the following two papers in any work that is based on the use of SoFiA:

* **SoFiA: a flexible source finder for 3D spectral line data**  
  Serra, P., Westmeier, T., Giese, N., et al., 2015, MNRAS, 448, 1922  
  https://ui.adsabs.harvard.edu/abs/2015MNRAS.448.1922S

* **SoFiA 2 – An automated, parallel HI source finding pipeline for the WALLABY survey**  
  Westmeier, T., Kitaeff, S., Pallot, D., et al., 2021, MNRAS, 506, 3962  
  https://ui.adsabs.harvard.edu/abs/2021MNRAS.506.3962W


## Feedback

Should you decide to run SoFiA on your own data cubes, we would welcome any feedback on how well SoFiA works for you and whether any improvements could be made. If you have a GitLab account, you can directly create a new issue (https://gitlab.com/SoFiA-Admin/SoFiA-2/-/issues/new) on GitLab for questions, feature requests or bug reports. Alternatively, please feel free to directly contact the lead developer, Tobias Westmeier, via e-mail at `tobias.westmeier (at) uwa.edu.au` to provide feedback on your experience with SoFiA. Note that the main purpose of SoFiA is to facilitate the processing of HI data from SKA precursor surveys, and we may not be able to accommodate requests for additional features beyond this primary scope.


## Copyright and licence

Copyright (C) 2026 The SoFiA Authors

SoFiA is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License  along with this program. If not, see http://www.gnu.org/licenses/.
