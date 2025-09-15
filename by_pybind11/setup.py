from setuptools import setup, Extension
import pybind11

ext_modules = [
    Extension(
        "minimal_numpy",  # Module name
        ["minimal_numpy.cpp"],  # Source files
        include_dirs=[pybind11.get_include()],  # Include pybind11 headers
        language="c++",  # Specify C++ as the language
        extra_compile_args=["-O3", "-march=native"],  # Optimization and C++11 standard
    )
]

setup(
    name="minimal_numpy",
    version="0.1",
    ext_modules=ext_modules,
)