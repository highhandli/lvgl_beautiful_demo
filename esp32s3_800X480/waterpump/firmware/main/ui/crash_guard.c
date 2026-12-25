/* crash_guard.c - in-process crash backtrace for the simulator.
 * The CRT "HEAP CORRUPTION" dialog gives no stack; this handler dumps a
 * symbolised backtrace (module!func+offset, file:line when PDBs are
 * present) to crash_report.txt next to the exe before the process dies.
 * Windows-only: on MCU targets this whole file compiles to nothing. */
#if defined(_WIN32)
#include <windows.h>
#include <dbghelp.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <stdlib.h>
#ifdef _DEBUG
#include <crtdbg.h>
#endif

#if defined(__GNUC__) && !defined(__clang__)
/* MinGW compat: MSVC __try/__except maps onto excpt.h __try1/__except1 —
 * real SEH on x86_64. The registration handler returning
 * EXCEPTION_EXECUTE_HANDLER (1) routes control to the code after
 * __except1, same as the MSVC except block. _snprintf_s/_TRUNCATE are
 * MSVC CRT spellings with no mingw header decl. */
EXCEPTION_DISPOSITION __cdecl _mingw_seh_guard(
        struct _EXCEPTION_RECORD * rec, void * frame,
        struct _CONTEXT * ctx, void * disp)
{
    (void)rec; (void)frame; (void)ctx; (void)disp;
    return 1; /* EXCEPTION_EXECUTE_HANDLER */
}
/* excpt.h __try1/__except1 uses fixed .l_startw/.l_endw labels that collide
 * file-wide, so emit our own scope table entries with a per-region suffix:
 * #define _SEH_REGION <tag> before each guarded function. Handler returning
 * 1 (EXCEPTION_EXECUTE_HANDLER) routes control past seh_e_<tag>.
 * seh_* names (not .l_*): PE .xdata relocs can't bind discarded local
 * labels, and the handler needs external linkage — a static name referenced
 * only inside asm strings gets dead-stripped at -O3. */
#define __MINGW_STR2(x) #x
#define __MINGW_STR(x) __MINGW_STR2(x)
#define __MINGW_GLUE2(a, b) a##b
#define __MINGW_GLUE(a, b) __MINGW_GLUE2(a, b)
/* __try emits the scope-start label where the guarded region begins;
 * __except emits the unwind-table entry via asm goto — its %l0 operand is
 * the real C label _seh_body_<tag> inside the except block, so the .rva
 * reference stays live (asm labels in unreachable blocks get DCE'd, asm
 * goto targets never do). Success paths goto over the except body. */
/* trailing ';' closes the asm statement so '__try {'/'__except(x) {' keep
 * MSVC's block-opening shape */
#define __try __asm__ __volatile__("\tseh_s" __MINGW_STR(_SEH_REGION) ":\n");
#define __except(x) __asm__ __volatile__ goto( \
    "\t.seh_handler __C_specific_handler, @except\n" \
    "\t.seh_handlerdata\n" \
    "\t.long 1\n" \
    "\t.rva seh_s" __MINGW_STR(_SEH_REGION) ", %l0, _mingw_seh_guard, %l0\n" \
    "\t.text" :::: __MINGW_GLUE(_seh_body_, _SEH_REGION));
#define _snprintf_s(b, n, t, ...) snprintf((b), (n), __VA_ARGS__)
#define _TRUNCATE ((size_t)-1)
#else
#pragma comment(lib, "dbghelp.lib")
#endif

static char g_report_path[MAX_PATH];
static volatile LONG g_in_handler;

static void _put(HANDLE f, const char * s)
{
    DWORD w;
    WriteFile(f, s, (DWORD)strlen(s), &w, NULL);
}

/* MinGW's SEH scope labels are file-global, so each guarded region needs a
 * distinct _SEH_REGION tag (used only by the __try/__except macros above;
 * MSVC ignores it) — and its own function, matching the MSVC structure. */
#define _SEH_REGION scan
static void _stack_scan(HANDLE f, DWORD64 rsp, DWORD64 img_base, DWORD64 img_end)
{
    char line[512];
    DWORD64 * sp = (DWORD64 *)rsp;
    MEMORY_BASIC_INFORMATION smbi;
    DWORD64 sp_end = (DWORD64)sp + 32768;
    if(VirtualQuery((LPCVOID)sp, &smbi, sizeof(smbi)) == sizeof(smbi) &&
       (DWORD64)smbi.BaseAddress + smbi.RegionSize < sp_end) {
        sp_end = (DWORD64)smbi.BaseAddress + smbi.RegionSize;
    }
    int hits = 0;
    __try {
        for(DWORD64 * p = sp; (DWORD64)p < sp_end && hits < 24; p++) {
            DWORD64 v = *p;
            if(v < img_base || v >= img_end) continue;
            char symbuf[sizeof(SYMBOL_INFO) + 256];
            SYMBOL_INFO * si = (SYMBOL_INFO *)symbuf;
            memset(symbuf, 0, sizeof(symbuf));
            si->SizeOfStruct = sizeof(SYMBOL_INFO);
            si->MaxNameLen = 255;
            DWORD64 disp = 0;
            const char * name = "?";
            if(SymFromAddr(GetCurrentProcess(), v - 1, &disp, si)) name = si->Name;
            _snprintf_s(line, sizeof(line), _TRUNCATE,
                        "  +%04llx %p %s+0x%llx\r\n",
                        (unsigned long long)((char *)p - (char *)sp),
                        (void *)v, name, (unsigned long long)disp);
            _put(f, line);
            hits++;
        }
        goto _scan_done; /* MinGW: except-body follows the scope inline —
                          * success must jump over it */
    } __except(EXCEPTION_EXECUTE_HANDLER) {
_seh_body_scan:
        _put(f, "  [scan aborted]\r\n");
    }
_scan_done:
    ;
}

#undef _SEH_REGION
#define _SEH_REGION walk
static void _stack_walk(HANDLE f, CONTEXT * ctx)
{
    STACKFRAME64 sf;
    memset(&sf, 0, sizeof(sf));
    sf.AddrPC.Offset    = ctx->Rip;
    sf.AddrPC.Mode      = AddrModeFlat;
    sf.AddrStack.Offset = ctx->Rsp;
    sf.AddrStack.Mode   = AddrModeFlat;
    sf.AddrFrame.Offset = ctx->Rbp;
    sf.AddrFrame.Mode   = AddrModeFlat;

    char line[512];
    HANDLE proc = GetCurrentProcess();
    HANDLE thr  = GetCurrentThread();
    __try {
        for(int i = 0; i < 64; i++) {
            if(!StackWalk64(IMAGE_FILE_MACHINE_AMD64, proc, thr, &sf, ctx,
                            NULL, SymFunctionTableAccess64,
                            SymGetModuleBase64, NULL))
                break;
            DWORD64 addr = sf.AddrPC.Offset;
            if(!addr) break;

            char symbuf[sizeof(SYMBOL_INFO) + 256];
            SYMBOL_INFO * si = (SYMBOL_INFO *)symbuf;
            memset(symbuf, 0, sizeof(symbuf));
            si->SizeOfStruct = sizeof(SYMBOL_INFO);
            si->MaxNameLen = 255;
            DWORD64 disp = 0;
            const char * name = "?";
            if(SymFromAddr(proc, addr, &disp, si)) name = si->Name;

            IMAGEHLP_LINE64 li;
            DWORD ldisp = 0;
            memset(&li, 0, sizeof(li));
            li.SizeOfStruct = sizeof(li);

            IMAGEHLP_MODULE64 mi;
            memset(&mi, 0, sizeof(mi));
            mi.SizeOfStruct = sizeof(mi);
            const char * mod = SymGetModuleInfo64(proc, addr, &mi)
                               ? mi.ModuleName : "?";

            if(SymGetLineFromAddr64(proc, addr, &ldisp, &li)) {
                wsprintfA(line, "  #%02d %s!%s+0x%llx  %s:%lu\r\n",
                          i, mod, name, (unsigned long long)disp,
                          li.FileName, li.LineNumber);
            } else {
                wsprintfA(line, "  #%02d %s!%s+0x%llx\r\n",
                          i, mod, name, (unsigned long long)disp);
            }
            _put(f, line);
        }
        goto _walk_done; /* same reason as _stack_scan above */
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
_seh_body_walk:
        _put(f, "[stack walk failed; raw exception module/context above]\r\n");
    }
_walk_done:
    ;
}

static void _dump_stack(EXCEPTION_POINTERS * ep)
{
    if(InterlockedCompareExchange(&g_in_handler, 1, 0)) return; /* re-entry: bail */

    HANDLE f = CreateFileA(g_report_path, GENERIC_WRITE, 0, NULL,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if(f == INVALID_HANDLE_VALUE) return;

    char line[512];
    EXCEPTION_RECORD * er = ep ? ep->ExceptionRecord : NULL;
    CONTEXT * ctx = ep ? ep->ContextRecord : NULL;
    wsprintfA(line, "exception 0x%08lX at 0x%p  flags=0x%lX\r\n",
              er ? er->ExceptionCode : 0,
              er ? er->ExceptionAddress : NULL,
              er ? er->ExceptionFlags : 0);
    _put(f, line);
    if(er && er->ExceptionCode == 0xC0000005 && er->NumberParameters >= 2) {
        wsprintfA(line, "access: %s addr 0x%p\r\n",
                  er->ExceptionInformation[0] == 1 ? "WRITE" :
                  er->ExceptionInformation[0] == 8 ? "DEP-EXEC" : "READ",
                  (void *)er->ExceptionInformation[1]);
        _put(f, line);
    }
    if(er && er->ExceptionAddress) {
        MEMORY_BASIC_INFORMATION mbi;
        if(VirtualQuery(er->ExceptionAddress, &mbi, sizeof(mbi)) == sizeof(mbi) && mbi.AllocationBase) {
            char module[MAX_PATH];
            DWORD n = GetModuleFileNameA((HMODULE)mbi.AllocationBase, module, sizeof(module));
            if(n > 0 && n < sizeof(module)) {
                _snprintf_s(line, sizeof(line), _TRUNCATE,
                            "module: %s base %p offset %llx\r\n", module,
                            mbi.AllocationBase,
                            (unsigned long long)((BYTE *)er->ExceptionAddress - (BYTE *)mbi.AllocationBase));
                _put(f, line);
            }
        }
    }
    if(ctx) {
        _snprintf_s(line, sizeof(line), _TRUNCATE,
                    "context: RIP=%p RSP=%p RBP=%p\r\n",
                    (void *)ctx->Rip, (void *)ctx->Rsp, (void *)ctx->Rbp);
        _put(f, line);
        /* Full GP register dump — for crashes inside CRT helpers like
         * memmove/memset, RCX/RDX/R8 are dst/src/len and identify the
         * bogus copy even when the stack is unusable. */
        _snprintf_s(line, sizeof(line), _TRUNCATE,
                    "regs: RAX=%p RBX=%p RCX=%p RDX=%p\r\n",
                    (void *)ctx->Rax, (void *)ctx->Rbx,
                    (void *)ctx->Rcx, (void *)ctx->Rdx);
        _put(f, line);
        _snprintf_s(line, sizeof(line), _TRUNCATE,
                    "      RSI=%p RDI=%p R8=%p R9=%p\r\n",
                    (void *)ctx->Rsi, (void *)ctx->Rdi,
                    (void *)ctx->R8, (void *)ctx->R9);
        _put(f, line);
        _snprintf_s(line, sizeof(line), _TRUNCATE,
                    "      R10=%p R11=%p R12=%p R13=%p\r\n",
                    (void *)ctx->R10, (void *)ctx->R11,
                    (void *)ctx->R12, (void *)ctx->R13);
        _put(f, line);
        _snprintf_s(line, sizeof(line), _TRUNCATE,
                    "      R14=%p R15=%p\r\n",
                    (void *)ctx->R14, (void *)ctx->R15);
        _put(f, line);
    }
    /* Symbolize the faulting instruction itself — StackWalk64 below can fail
     * when RBP is clobbered, but the crash PC alone still names the culprit. */
    if(er && er->ExceptionAddress) {
        HANDLE proc0 = GetCurrentProcess();
        char symbuf[sizeof(SYMBOL_INFO) + 256];
        SYMBOL_INFO * si = (SYMBOL_INFO *)symbuf;
        memset(symbuf, 0, sizeof(symbuf));
        si->SizeOfStruct = sizeof(SYMBOL_INFO);
        si->MaxNameLen = 255;
        DWORD64 disp = 0;
        if(SymFromAddr(proc0, (DWORD64)er->ExceptionAddress, &disp, si)) {
            IMAGEHLP_LINE64 li;
            DWORD ldisp = 0;
            memset(&li, 0, sizeof(li));
            li.SizeOfStruct = sizeof(li);
            if(SymGetLineFromAddr64(proc0, (DWORD64)er->ExceptionAddress, &ldisp, &li)) {
                _snprintf_s(line, sizeof(line), _TRUNCATE,
                            "fault: %s!%s+0x%llx  %s:%lu\r\n",
                            "lvgl_sim", si->Name, (unsigned long long)disp,
                            li.FileName, li.LineNumber);
            } else {
                _snprintf_s(line, sizeof(line), _TRUNCATE,
                            "fault: lvgl_sim!%s+0x%llx\r\n",
                            si->Name, (unsigned long long)disp);
            }
            _put(f, line);
        }
    }
    _put(f, "---- stack ----\r\n");

    /* RBP-free stack scan: when the frame chain is broken (RBP=0) the
     * StackWalk64 loop below finds nothing. Scan raw stack memory for
     * values that point into our image — those are return addresses. */
    if(ctx && ctx->Rsp) {
        MEMORY_BASIC_INFORMATION mbi;
        IMAGE_NT_HEADERS64 * nth;
        DWORD64 img_base = 0, img_end = 0;
        if(VirtualQuery((LPCVOID)ctx->Rip, &mbi, sizeof(mbi)) == sizeof(mbi) && mbi.AllocationBase) {
            nth = (IMAGE_NT_HEADERS64 *)((BYTE *)mbi.AllocationBase +
                    ((IMAGE_DOS_HEADER *)mbi.AllocationBase)->e_lfanew);
            img_base = (DWORD64)mbi.AllocationBase;
            img_end  = img_base + nth->OptionalHeader.SizeOfImage;
        }
        if(img_base) {
            _put(f, "---- stack scan (rsp-range code pointers) ----\r\n");
            /* Bound the scan by committed stack pages — probing past the
             * stack limit AVs inside the handler and aborts the scan. */
            _stack_scan(f, ctx->Rsp, img_base, img_end);
        }
    }

    if(ctx) {
        _stack_walk(f, ctx);
    }
    _put(f, "---- end ----\r\n");
    CloseHandle(f);
}

static LONG WINAPI crash_uef(EXCEPTION_POINTERS * ep)
{
    _dump_stack(ep);
    return EXCEPTION_EXECUTE_HANDLER;
}

/* first-chance: heap-corruption fastfail (0xC0000374) and friends raise
 * before UEF runs — catch them at raise time so the stack shows the
 * failing call, not the abort path. */
static LONG WINAPI crash_vectored(EXCEPTION_POINTERS * ep)
{
    DWORD code = ep && ep->ExceptionRecord ? ep->ExceptionRecord->ExceptionCode : 0;
    switch(code) {
    case 0xC0000374L: /* STATUS_HEAP_CORRUPTION */
    case 0xC0000409L: /* STATUS_STACK_BUFFER_OVERRUN / fastfail */
    case 0xC0000005L: /* access violation */
    case 0xC00000FDL: /* stack overflow */
        _dump_stack(ep);
        break;
    default:
        break;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

/* ---- non-fatal assert trap -------------------------------------------------
 * On MCU LV_ASSERT_HANDLER defaults to while(1) and debug CRT assert() pops a
 * modal MessageBox. Neither is acceptable for an interactive PC preview tool:
 * every assertion flavour is logged to assert_report.txt next to the exe with
 * a symbolised backtrace, then either execution continues (STBTT_assert /
 * LV_ASSERT — the failed check already ran, continuing is usually safe) or
 * the process exits quietly with a crash_report (CRT assert -> abort ->
 * SIGABRT). No modal dialog ever blocks the user. */

static char g_assert_path[MAX_PATH];
static volatile LONG g_at_lock;
static int g_at_ready;

/* dedupe: an assert firing in a draw loop would otherwise write MBs/sec */
static const char * g_at_files[64];
static int g_at_lines[64];
static unsigned long g_at_count[64];
static int g_at_n;

static void _at_frames(HANDLE f)
{
    PVOID frames[24];
    char line[512];
    USHORT n = RtlCaptureStackBackTrace(1, 24, frames, NULL);
    HANDLE proc = GetCurrentProcess();
    for(USHORT i = 0; i < n; i++) {
        char symbuf[sizeof(SYMBOL_INFO) + 256];
        SYMBOL_INFO * si = (SYMBOL_INFO *)symbuf;
        memset(symbuf, 0, sizeof(symbuf));
        si->SizeOfStruct = sizeof(SYMBOL_INFO);
        si->MaxNameLen = 255;
        DWORD64 disp = 0;
        const char * name = "?";
        if(SymFromAddr(proc, (DWORD64)frames[i], &disp, si)) name = si->Name;
        char mod[MAX_PATH] = "?";
        HMODULE hm = NULL;
        if(GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              (LPCSTR)frames[i], &hm) && hm) {
            GetModuleFileNameA(hm, mod, sizeof(mod));
            char * base = strrchr(mod, '\\');
            if(base) memmove(mod, base + 1, strlen(base + 1) + 1);
        }
        _snprintf_s(line, sizeof(line), _TRUNCATE, "  %s!%s+0x%llx\r\n",
                    mod, name, (unsigned long long)disp);
        _put(f, line);
    }
}

static HANDLE _at_open(void)
{
    return CreateFileA(g_at_ready ? g_assert_path : "assert_report.txt",
                       FILE_APPEND_DATA, 0, NULL, OPEN_ALWAYS,
                       FILE_ATTRIBUTE_NORMAL, NULL);
}

void ui_assert_trap(const char * file, int line, const char * expr)
{
    while(InterlockedCompareExchange(&g_at_lock, 1, 0)) Sleep(0);
    int idx = -1;
    for(int i = 0; i < g_at_n; i++) {
        if(g_at_files[i] == file && g_at_lines[i] == line) { idx = i; break; }
    }
    unsigned long cnt = 1;
    if(idx >= 0) {
        cnt = ++g_at_count[idx];
    } else if(g_at_n < 64) {
        idx = g_at_n++;
        g_at_files[idx] = file;
        g_at_lines[idx] = line;
        g_at_count[idx] = 1;
    }
    /* first 3 hits of each site, then every 256th — enough evidence, no flood */
    if(cnt <= 3 || (cnt & 0xFF) == 0) {
        HANDLE f = _at_open();
        if(f != INVALID_HANDLE_VALUE) {
            char buf[640];
            _snprintf_s(buf, sizeof(buf), _TRUNCATE,
                        "ASSERT #%lu  %s:%d  %s\r\n", cnt,
                        file ? file : "?", line, expr ? expr : "?");
            _put(f, buf);
            _at_frames(f);
            _put(f, "----\r\n");
            CloseHandle(f);
        }
    }
    g_at_lock = 0;
}

/* CRT assert()/invalid-param report -> log, then let abort() run normally.
 * abort() raises SIGABRT which lands in on_sigabrt below -> crash_report.txt
 * + quiet _exit. The modal dialog is suppressed at two levels: the report
 * hook returns TRUE (handled) and the report modes are redirected away from
 * _CRTDBG_MODE_WNDW. */
/* UCRT assert() calls _wassert() which opens its own MessageBox and bypasses
 * the _CrtDbgReport hook/mode pipeline entirely. A local _wassert definition
 * cannot shadow it (ucrtd.lib carries a real definition -> LNK2005), so the
 * DLL's IAT slot for ucrtbased!_wassert is patched at install time to point
 * here instead: the failing expression is logged, then abort() keeps the
 * fatal semantics — SIGABRT -> crash_report.txt. */
static void __cdecl ui_wassert_trap(const wchar_t * expr, const wchar_t * file,
                                    unsigned line)
{
    HANDLE f = _at_open();
    if(f != INVALID_HANDLE_VALUE) {
        char buf[1024];
        _snprintf_s(buf, sizeof(buf), _TRUNCATE,
                    "CRT assert: %ls  %ls:%u\r\n",
                    expr ? expr : L"?", file ? file : L"?", line);
        _put(f, buf);
        _at_frames(f);
        _put(f, "----\r\n");
        CloseHandle(f);
    }
    _set_error_mode(_OUT_TO_STDERR); /* in case abort() wants a sink too */
    abort();
}

/* Redirect one imported function's IAT slot inside this DLL. Patches every
 * descriptor matching dll_name/func_name so statically-linked objects
 * (lvgl.lib, devcomp) hit the trap too. */
static void patch_iat_import(const char * dll_name, const char * func_name,
                             void * new_fn)
{
    HMODULE self = NULL;
    if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)&patch_iat_import, &self) || !self)
        return;
    BYTE * base = (BYTE *)self;
    IMAGE_DOS_HEADER * dos = (IMAGE_DOS_HEADER *)base;
    if(dos->e_magic != IMAGE_DOS_SIGNATURE) return;
    IMAGE_NT_HEADERS64 * nt = (IMAGE_NT_HEADERS64 *)(base + dos->e_lfanew);
    IMAGE_DATA_DIRECTORY dir =
        nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if(!dir.VirtualAddress) return;
    IMAGE_IMPORT_DESCRIPTOR * d =
        (IMAGE_IMPORT_DESCRIPTOR *)(base + dir.VirtualAddress);
    for(; d->Name; d++) {
        const char * mod = (const char *)(base + d->Name);
        if(_stricmp(mod, dll_name) != 0) continue;
        DWORD thunk_rva = d->OriginalFirstThunk ? d->OriginalFirstThunk
                                                : d->FirstThunk;
        IMAGE_THUNK_DATA64 * names = (IMAGE_THUNK_DATA64 *)(base + thunk_rva);
        IMAGE_THUNK_DATA64 * iat   = (IMAGE_THUNK_DATA64 *)(base + d->FirstThunk);
        for(int i = 0; names[i].u1.AddressOfData; i++) {
            if(names[i].u1.Ordinal & IMAGE_ORDINAL_FLAG64) continue;
            IMAGE_IMPORT_BY_NAME * ibn =
                (IMAGE_IMPORT_BY_NAME *)(base + names[i].u1.AddressOfData);
            if(strcmp((const char *)ibn->Name, func_name) != 0) continue;
            DWORD old;
            if(VirtualProtect(&iat[i].u1.Function, sizeof(void *),
                              PAGE_READWRITE, &old)) {
                iat[i].u1.Function = (ULONG_PTR)new_fn;
                VirtualProtect(&iat[i].u1.Function, sizeof(void *), old, &old);
            }
        }
    }
}

static void on_sigabrt(int sig)
{
    (void)sig;
    HANDLE f = CreateFileA(g_report_path, GENERIC_WRITE, 0, NULL,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if(f != INVALID_HANDLE_VALUE) {
        _put(f, "SIGABRT (assertion/abort) - see assert_report.txt for the failing expression\r\n");
        _put(f, "---- stack ----\r\n");
        _at_frames(f);
        _put(f, "---- end ----\r\n");
        CloseHandle(f);
    }
    _exit(3);
}

#ifdef _DEBUG
static int __cdecl crt_report_hook(int type, char * msg, int * ret)
{
    (void)ret;
    if(type == _CRT_ASSERT || type == _CRT_ERROR) {
        HANDLE f = _at_open();
        if(f != INVALID_HANDLE_VALUE) {
            _put(f, type == _CRT_ASSERT ? "CRT assert:\r\n" : "CRT error:\r\n");
            if(msg) _put(f, msg);
            _put(f, "\r\n");
            _at_frames(f);
            _put(f, "----\r\n");
            CloseHandle(f);
        }
    }
    return TRUE; /* report handled - suppress the default modal dialog */
}

static void __cdecl inv_param_handler(const wchar_t * expr, const wchar_t * func,
                                      const wchar_t * file, unsigned int line,
                                      uintptr_t res)
{
    (void)res;
    HANDLE f = _at_open();
    if(f != INVALID_HANDLE_VALUE) {
        char buf[640];
        _snprintf_s(buf, sizeof(buf), _TRUNCATE,
                    "invalid param: %ls in %ls (%ls:%u)\r\n",
                    expr ? expr : L"?", func ? func : L"?",
                    file ? file : L"?", line);
        _put(f, buf);
        CloseHandle(f);
    }
}
#endif /* _DEBUG */

void crash_guard_install(void)
{
    char exe[MAX_PATH];
    if(GetModuleFileNameA(NULL, exe, sizeof(exe))) {
        char * p = strrchr(exe, '\\');
        if(p) {
            strcpy(p + 1, "crash_report.txt");
            strcpy(g_report_path, exe);
            strcpy(p + 1, "assert_report.txt");
            strcpy(g_assert_path, exe);
            g_at_ready = 1;
        } else {
            strcpy(g_report_path, "crash_report.txt");
            strcpy(g_assert_path, "assert_report.txt");
            g_at_ready = 1;
        }
    } else {
        strcpy(g_report_path, "crash_report.txt");
        strcpy(g_assert_path, "assert_report.txt");
        g_at_ready = 1;
    }
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    SymInitialize(GetCurrentProcess(), NULL, TRUE);
    SetUnhandledExceptionFilter(crash_uef);
    AddVectoredExceptionHandler(1, crash_vectored);
    signal(SIGABRT, on_sigabrt);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    /* UCRT error/assert message sink: stderr, never a MessageBox. Covers the
     * paths our _wassert IAT patch cannot (CRT-internal asserts, invalid-param
     * reports in CRT code that calls __acrt directly). */
    _set_error_mode(_OUT_TO_STDERR);
    patch_iat_import("ucrtbased.dll", "_wassert", (void *)ui_wassert_trap);
    patch_iat_import("ucrtbase.dll",  "_wassert", (void *)ui_wassert_trap);
#ifdef _DEBUG
    /* no _CRTDBG_MODE_WNDW anywhere: assert/error reports go to the debug
     * stream (inert without a debugger) and the hook above logs them. */
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG);
    _CrtSetReportMode(_CRT_ERROR,  _CRTDBG_MODE_DEBUG);
    _CrtSetReportMode(_CRT_WARN,   _CRTDBG_MODE_DEBUG);
    _CrtSetReportHook2(_CRT_RPTHOOK_INSTALL, crt_report_hook);
    _set_invalid_parameter_handler(inv_param_handler);
#endif
}
#endif /* _WIN32 */
