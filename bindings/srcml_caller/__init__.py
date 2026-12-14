from typing import Optional, Union

from ._srcml_caller import (  # type: ignore[import-not-found, import-untyped]
    CodeLanguage as CodeLanguage,
    __version__ as __version__,
    to_code as _to_code,
    to_srcml as _to_srcml,
)


__all__ = ["CodeLanguage", "cpp_to_srcml", "to_code", "to_srcml"]


def _encoded(text: Union[str, bytes], encoding: str) -> Union[str, bytes]:
    # pybind11 already passes str as UTF-8 and bytes unchanged.
    if isinstance(text, str) and encoding != "utf-8":
        return text.encode(encoding)
    return text


def to_srcml(
    code: str,
    language: CodeLanguage,
    include_positions: bool = True,
    encoding_src: str = "utf-8",
    encoding_xml: str = "utf-8",
) -> Optional[str]:
    return _to_srcml(_encoded(code, encoding_src), language, include_positions, encoding_src, encoding_xml)


def cpp_to_srcml(
    code: str,
    include_positions: bool = True,
    encoding_src: str = "utf-8",
    encoding_xml: str = "utf-8",
) -> Optional[str]:
    return to_srcml(code, CodeLanguage.c_plus_plus, include_positions, encoding_src, encoding_xml)


def to_code(xml_str: str, encoding_src: str = "utf-8", encoding_xml: str = "utf-8") -> Optional[str]:
    """Return Unicode source. encoding_src is retained for compatibility with the native API."""
    # A Unicode fragment has no byte encoding. Only a declaration can require re-encoding it.
    if isinstance(xml_str, str) and not xml_str.startswith("<?xml"):
        encoding_xml = "utf-8"
    # pybind11 decodes the native source buffer as UTF-8.
    return _to_code(_encoded(xml_str, encoding_xml), "utf-8", encoding_xml)
