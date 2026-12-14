from xml.etree import ElementTree

import srcml_caller


def test_code():
    import srcml_caller
    code = """
    // Héloïse
    int a = 1;
    """
    xml = srcml_caller.to_srcml(
        code, srcml_caller.CodeLanguage.c_plus_plus,
        encoding_src="utf-8",
        encoding_xml="utf-8"
        )
    code2 = srcml_caller.to_code(xml, encoding_src="utf-8", encoding_xml="utf-8")
    assert code2 == code


def test_independent_encodings() -> None:
    code = "// Héloïse\nint a;\n"
    for src, xml_encoding in [("iso-8859-1", "utf-8"), ("utf-8", "iso-8859-1"), ("iso-8859-1", "iso-8859-1")]:
        xml = srcml_caller.cpp_to_srcml(code, False, src, xml_encoding)
        assert xml is not None
        assert "Héloïse" in xml
        assert xml == srcml_caller.to_srcml(code, srcml_caller.CodeLanguage.c_plus_plus, False, src, xml_encoding)
        assert srcml_caller.to_code(xml, src, xml_encoding) == code


def test_xml_encoding_declaration() -> None:
    xml = '<?xml version="1.0" encoding="ISO-8859-1"?><unit xmlns="http://www.srcML.org/srcML/src">// Héloïse</unit>'
    assert srcml_caller.to_code(xml, encoding_xml="iso-8859-1") == "// Héloïse"


def test_language_and_positions_are_local() -> None:
    xml = srcml_caller.to_srcml("int a;", srcml_caller.CodeLanguage.c, include_positions=True)
    assert xml is not None
    unit = ElementTree.fromstring(xml)
    assert unit.get("language") == "C"
    assert "{http://www.srcML.org/srcML/position}start" in unit[0].attrib
    xml = srcml_caller.cpp_to_srcml("int a;", include_positions=False)
    assert xml is not None and 'language="C++"' in xml and "pos:start" not in xml
