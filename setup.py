import sys
import os
import platform

# add the directory containing this file to the python path
this_dir = os.path.dirname(__file__)
sys.path.insert(0, this_dir)


from skbuild import setup
from setuptools import find_packages


this_dir = os.path.dirname(__file__)
repository_dir = this_dir

def get_readme():
    with open("README.md") as f:
        r = f.read()
    return r


cmake_args = []
if platform.system() == "Windows" and os.environ.get("CIBUILDWHEEL"):
    cmake_args = [
        f"-DCMAKE_TOOLCHAIN_FILE={os.path.abspath(repository_dir)}/vcpkg/scripts/buildsystems/vcpkg.cmake",
        "-DVCPKG_TARGET_TRIPLET=x64-windows-static-md",
    ]


setup(
    name="srcml-caller",
    version="0.6.1",
    description="srcml_caller, simple python bindings for srcML ",
    long_description=get_readme(),
    long_description_content_type="text/markdown",
    author="Pascal Thomet",
    author_email="pthomet@gmail.com",
    url="https://github.com/pthom/srcml_caller",
    packages=(["srcml_caller"]),
    package_dir={"": "bindings"},
    cmake_install_dir="bindings/srcml_caller",
    # include_package_data=True,
    package_data={"srcml_caller": ["py.typed", "*.pyi"]},
    extras_require={"test": ["pytest"]},
    python_requires=">=3.6",
    install_requires=[],
    cmake_args=cmake_args,
)
