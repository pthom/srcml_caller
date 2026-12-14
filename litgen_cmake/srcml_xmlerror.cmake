# The parser target is created after project(). A precompiled header would also enter srcML's ld -r input list.
cmake_language(DEFER CALL target_compile_options parser PRIVATE -include libxml/xmlerror.h)
