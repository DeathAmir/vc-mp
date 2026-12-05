#include <cstdarg>
#include <cstddef>
#include <cstdio>

#pragma comment(linker, "/alternatename:__snprintf=___snprintf")
#pragma comment(linker, "/alternatename:__vsnprintf=___vsnprintf")

extern "C" int __cdecl __snprintf(char* buffer, std::size_t count, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    const int result = vsnprintf(buffer, count, format, args);
    va_end(args);
    return result;
}

extern "C" int __cdecl __vsnprintf(char* buffer, std::size_t count, const char* format, va_list args)
{
    return vsnprintf(buffer, count, format, args);
}
