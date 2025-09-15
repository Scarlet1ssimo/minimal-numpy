# setup.py
from setuptools import setup, Extension

# 定义我们的 C 扩展模块
# name: 模块的完整包名，比如 import minimal_numpy
# sources: 包含 C 源码文件的列表
vector_extension = Extension(
    'minimal_numpy',
    sources=['minimal_numpy.c'],
    extra_compile_args=["-O3", "-march=native"],  # Optimization and C++11 standard
)

setup(
    name='MinimalNumpy',
    version='1.0',
    description='A minimal vector library using the Python C API',
    ext_modules=[vector_extension]
)