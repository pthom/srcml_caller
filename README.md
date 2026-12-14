# srcml_caller

Simple python bindings for [srcML](https://www.srcml.org/).

Provides:

````python
from typing import Optional
import enum


class CodeLanguage(enum.Enum):
    c = enum.auto()            # (= 0)
    c_sharp = enum.auto()      # (= 1)
    c_plus_plus = enum.auto()  # (= 2)
    java = enum.auto()         # (= 3)
    objective_c = enum.auto()  # (= 4)


def to_code(
        xml_str: str,
        encoding_src: str = "utf-8",
        encoding_xml: str = "utf-8"
) -> Optional[str]:
    pass


def to_srcml(
        code: str,
        language: CodeLanguage,
        include_positions: bool = True,
        encoding_src: str = "utf-8",
        encoding_xml: str = "utf-8"
) -> Optional[str]:
    pass


def cpp_to_srcml(
        code: str,
        include_positions: bool = True,
        encoding_src: str = "utf-8",
        encoding_xml: str = "utf-8"
) -> Optional[str]:
    pass
````

# Example usage

```
>>> import srcml_caller
>>> srcml_caller.to_srcml("void foo(int v);", srcml_caller.CodeLanguage.c_plus_plus)

'<unit xmlns="http://www.srcML.org/srcML/src" xmlns:pos="http://www.srcML.org/srcML/position" revision="1.0.0" language="C++" pos:tabs="8" hash="80cb61613d8df1151a2a5a3118ba8c46da83ee39"><function_decl pos:start="1:1" pos:end="1:16"><type pos:start="1:1" pos:end="1:4"><name pos:start="1:1" pos:end="1:4">void</name></type> <name pos:start="1:6" pos:end="1:8">foo</name><parameter_list pos:start="1:9" pos:end="1:15">(<parameter pos:start="1:10" pos:end="1:14"><decl pos:start="1:10" pos:end="1:14"><type pos:start="1:10" pos:end="1:12"><name pos:start="1:10" pos:end="1:12">int</name></type> <name pos:start="1:14" pos:end="1:14">v</name></decl></parameter>)</parameter_list>;</function_decl></unit>'
```

## Encodings

Python returns Unicode strings. When converting source to XML, `encoding_src` specifies the byte encoding of the source passed to srcML. Use UTF-8 unless you need another source encoding.

When converting XML to source, set `encoding_xml` to match the XML declaration. Unicode fragments without a declaration are passed as UTF-8. Python's `to_code` accepts `encoding_src` for compatibility and always returns Unicode. To write the result in another encoding, use `code.encode("iso-8859-1")` or specify the encoding when opening the output file.

# Install instructions (from pypi)

```bash
pip install -v srcml_caller
```


# Build from source

The submodule pins upstream [srcML](https://github.com/srcML/srcML). CMake builds its static library in a separate build directory. The parser generator builds from C++ sources. Git and network access are required for srcML to fetch TinySHA1.

```bash
git clone --recurse-submodules https://github.com/pthom/srcml_caller.git
cd srcml_caller
```

For an existing checkout, run `git submodule sync` and `git submodule update --init` before building.

Use a C++20 compiler and a Python virtual environment. Pip installs CMake 3.28 or newer in the build environment.

## Linux

On Ubuntu, install the development libraries and build tools.

```bash
sudo apt-get install g++ git libxml2-dev libxslt1-dev
python -m pip install .
```

## macOS

Install the Xcode command line tools. The SDK provides libxml2, libxslt and iconv. To build the same Apple Silicon wheel as CI with a universal Python, specify both the target architecture and the wheel platform.

```bash
ARCHFLAGS="-arch arm64" _PYTHON_HOST_PLATFORM=macosx-11.0-arm64 MACOSX_DEPLOYMENT_TARGET=11.0 python -m pip wheel .
```

## Windows x64

Install Visual Studio with Desktop development with C++. Run these commands in PowerShell from the repository root.

```powershell
git clone https://github.com/Microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat
.\vcpkg\vcpkg install libxml2:x64-windows-static-md libxslt:x64-windows-static-md libiconv:x64-windows-static-md
$env:CMAKE_ARGS = "-DCMAKE_TOOLCHAIN_FILE=`"$PWD/vcpkg/scripts/buildsystems/vcpkg.cmake`" -DVCPKG_TARGET_TRIPLET=x64-windows-static-md"
python -m pip install .
```
