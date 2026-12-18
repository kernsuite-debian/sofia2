import os
from setuptools import setup
import pybind11
from pybind11.setup_helpers import Pybind11Extension, build_ext

__version__ = "0.1.0"

# Force C++ compiler, as 'language' setting below being ignored
os.environ["CC"] = "g++"
os.environ["CXX"] = "g++"

# Get current directory
proj_root = os.path.abspath(os.path.dirname(__file__))
SOFIA_SRC = os.path.join(proj_root, "src")

ext_modules = [
	Pybind11Extension(
		"sofia",
		sources=[
			"sofia.c",
			"src/Array_chr.c",
			"src/Array_dbl.c",
			"src/Array_siz.c",
			"src/Catalog.c",
			"src/common.c",
			"src/DataCube.c",
			"src/Header.c",
			"src/Help.c",
			"src/LinkerPar.c",
			"src/Logger.c",
			"src/Map.c",
			"src/Matrix.c",
			"src/Parameter.c",
			"src/Path.c",
			"src/Source.c",
			"src/Stack.c",
			"src/statistics_dbl.c",
			"src/statistics_flt.c",
			"src/String.c",
			"src/Table.c",
			"src/WCS.c"
		],
		language="c++",  # appears to be getting ignored
		include_dirs=[SOFIA_SRC, pybind11.get_include()],
		library_dirs=[SOFIA_SRC],
		extra_compile_args=["-fopenmp", "-pedantic", "-Wall", "-Wextra", "-Wshadow", "-Wno-unknown-pragmas", "-Wno-unused-function", "-Wfatal-errors", "-O3", "-fPIC", "-DBUILD_PYTHON_BINDINGS"],
		extra_link_args=["-fopenmp", "-lm", "-lwcs"]
	)
]

setup(
	name = "sofia",
	version = __version__,
	description = "Python bindings to the SoFiA source finding software",
	author = "Tobias Westmeier",
	author_email = "tobias.westmeier at uwa.edu.au",
	maintainer = "Tobias Westmeier",
	maintainer_email = "tobias.westmeier at uwa.edu.au",
	url = "https://gitlab.com/SoFiA-Admin/SoFiA-2",
	ext_modules=ext_modules,
	cmdclass={"build_ext": build_ext},
	zip_safe=False,
	python_requires=">=3.7"
)
