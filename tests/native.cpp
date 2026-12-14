#include "libsrcml_caller/libsrcml_caller.h"
#include <srcml.h>

static bool settings_unchanged()
{
    return std::string(srcml_get_language()) == "Java" &&
           std::string(srcml_get_src_encoding()) == "ISO-8859-1" &&
           std::string(srcml_get_xml_encoding()) == "UTF-8" && srcml_get_options() == 0;
}

// Run under a native leak checker, e.g. leaks --atExit -- ./srcml_native_test on macOS.
int main()
{
    srcml_set_language("Java");
    srcml_set_src_encoding("ISO-8859-1");
    srcml_set_xml_encoding("UTF-8");
    srcml_set_options(0);

    const std::string latin1 = "// H\xe9lo\xefse\n";
    auto xml_utf8 = cpp_to_srcml(latin1, false, "ISO-8859-1", "UTF-8");
    if (!xml_utf8 || xml_utf8->find("H\xc3\xa9lo\xc3\xafse") == std::string::npos)
        return 1;
    if (to_code(*xml_utf8, "ISO-8859-1", "UTF-8") != latin1 || !settings_unchanged())
        return 1;

    const std::string source = "int a = 1;\n";
    for (int i = 0; i < 100; ++i)
    {
        auto xml = cpp_to_srcml(source, i % 2 == 0);
        if (!xml || !settings_unchanged())
            return 1;
        if (to_code(*xml) != source || !settings_unchanged())
            return 1;
        if (to_code("").has_value() || !settings_unchanged())
            return 1;
    }
}
