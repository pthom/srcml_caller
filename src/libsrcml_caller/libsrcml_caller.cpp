#include "libsrcml_caller.h"

#include <srcml.h>

#include <string>
#include <optional>
#include <memory>
#include <map>

// inspired from int srcml(const char* input_filename, const char* output_filename)
// inside libsrcml.cpp


using ArchivePtr = std::unique_ptr<srcml_archive, decltype(&srcml_archive_free)>;
using UnitPtr = std::unique_ptr<srcml_unit, decltype(&srcml_unit_free)>;

static const std::map<CodeLanguage, const char*> gLanguageTable{
    { CodeLanguage::C, "C" },
    { CodeLanguage::CSharp, "C#"},
    { CodeLanguage::CPlusPlus, "C++"},
    { CodeLanguage::Java, "Java"},
    { CodeLanguage::ObjectiveC, "Objective-C"}
};


std::optional<std::string> to_code(
    const std::string& xml_str,
    const std::string& encoding_src,
    const std::string& encoding_xml
)
{
    ArchivePtr archive(srcml_archive_create(), srcml_archive_free);
    srcml_archive_set_src_encoding(archive.get(), encoding_src.c_str());
    srcml_archive_set_xml_encoding(archive.get(), encoding_xml.c_str());

    int status = srcml_archive_read_open_memory(archive.get(), xml_str.c_str(), xml_str.size());
    if (status != SRCML_STATUS_OK)
        return std::nullopt;

    UnitPtr unit(srcml_archive_read_unit(archive.get()), srcml_unit_free);
    if (!unit)
        return std::nullopt;

    char *buffer;
    size_t buffer_size;
    status = srcml_unit_unparse_memory(unit.get(), &buffer, &buffer_size);
    if (status != SRCML_STATUS_OK)
        return std::nullopt;

    std::unique_ptr<char, decltype(&srcml_memory_free)> source(buffer, srcml_memory_free);
    return std::string(source.get(), buffer_size);
}


std::optional<std::string> to_srcml(
    const std::string& cpp_code,
    CodeLanguage language,
    bool include_positions,
    const std::string& encoding_src,
    const std::string& encoding_xml
    )
{
    ArchivePtr archive(srcml_archive_create(), srcml_archive_free);
    srcml_archive_set_src_encoding(archive.get(), encoding_src.c_str());
    srcml_archive_set_xml_encoding(archive.get(), encoding_xml.c_str());

    UnitPtr unit(srcml_unit_create(archive.get()), srcml_unit_free);

    srcml_unit_set_language(unit.get(), gLanguageTable.at(language));
    srcml_unit_set_src_encoding(unit.get(), encoding_src.c_str());

    if (include_positions)
        srcml_archive_enable_option(archive.get(), SRCML_OPTION_POSITION);

    int status = srcml_unit_parse_memory(unit.get(), cpp_code.c_str(), cpp_code.size());
    if (status != SRCML_STATUS_OK)
        return std::nullopt;

    // The XML belongs to the unit. Copy it before releasing the unit.
    const char* xml = srcml_unit_get_srcml(unit.get());
    if (!xml)
        return std::nullopt;
    return std::string(xml);
}


std::optional<std::string> cpp_to_srcml(
    const std::string& code,
    bool include_positions,
    const std::string& encoding_src,
    const std::string& encoding_xml
)
{
    return to_srcml(code, CodeLanguage::CPlusPlus, include_positions, encoding_src, encoding_xml);
}

//int main()
//{
//    if (true) // to_srcml
//    {
//        std::string code = "int i = 1;";
//        auto r = to_srcml(code);
//        if (r)
//            printf("%s\n", r.value().c_str());
//        else
//            printf("Error!!!\n");
//    }
//    if(true) // to_cpp
//    {
//        std::string srcml = R"(<unit xmlns="http://www.srcML.org/srcML/src" revision="1.0.0" language="C++" hash="2282bfb857b594a3eacd2216145d1682fb980711"><decl_stmt><decl><type><name>int</name></type> <name>i</name> <init>= <expr><literal type="number">1</literal></expr></init></decl>;</decl_stmt></unit>)";
//        auto r = to_cpp(srcml);
//        if (r)
//            printf("%s\n", r.value().c_str());
//        else
//            printf("Error!!!\n");
//    }
//}
