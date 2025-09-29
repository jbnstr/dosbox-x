#include <stdio.h>
#include <crtdbg.h>
#include <windows.h>


void jbo_dbg_dump_trace();

//#define JBO_DBG_TRACE_TO_MEMORY_BUFFER 1
#define __NOT__JBO_DBG_TRACE_TO_MEMORY_BUFFER 1
#define BUFFER_SIZE (20 * 1024 * 1024) // 20 MB


#if JBO_DBG_TRACE_TO_MEMORY_BUFFER
extern char g_jbo_dbg_trace[BUFFER_SIZE];
extern unsigned int g_jbo_dbg_trace_index;
#endif


//#define JBO_DBG_TRACE_DISABLED 1

// Then modify your existing macro:
#ifdef JBO_DBG_TRACE_DISABLED
#define JBO_TRACE(...) ((void)0)
#else
#define JBO_DBG_TRACE jbo_dbg_trace
#endif


template <typename ... TArgs>
void jbo_dbg_trace(const char* format, TArgs... args)
{
    #ifdef JBO_DBG_TRACE_TO_MEMORY_BUFFER

    g_jbo_dbg_trace_index += _snprintf_s(
        g_jbo_dbg_trace + g_jbo_dbg_trace_index,
        _countof(g_jbo_dbg_trace) - g_jbo_dbg_trace_index,
        _TRUNCATE,
        format,
        args...
    );

    #else

    static const int c_BufferSize = 8192; // 8 KB
    char buffer[c_BufferSize]{ 0 };
    _snprintf_s(buffer, _countof(buffer), _TRUNCATE, format, args ...);
    ::OutputDebugStringA(buffer);

    #endif
}




