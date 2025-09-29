#pragma once

#include <stdio.h>
#include <crtdbg.h>
#include "jbo_dbg_trace.h"

#if JBO_DBG_TRACE_TO_MEMORY_BUFFER
char g_jbo_dbg_trace[BUFFER_SIZE] = {};
unsigned int g_jbo_dbg_trace_index = 0;

void jbo_dbg_dump_trace()
{
    FILE* f = fopen(R"(D:\Data\dosbox-x\jbo_dbg_trace.txt)", "w");
    if(f)
    {
        fwrite(g_jbo_dbg_trace, 1, g_jbo_dbg_trace_index /*sizeof(g_jbo_dbg_trace)*/, f);
        fclose(f);
    }
}
#endif
