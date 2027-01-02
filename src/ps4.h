/*
 * The PS4 version of the game, running on a PS5.
 *
 * With a PS4 game, a careless look can take down the whole console: following the
 * system's own lists of the game while it loads, or reading memory that the game
 * shares with the graphics chip. So for the PS4 version the loader
 *   - takes the game's memory map from sysctl, which locks it, and the base from that,
 *   - reads nothing that this map doesn't show as plain memory,
 *   - takes the right to read once for many reads, not for every single one,
 *   - never changes the permission of any memory, and only writes as a debugger.
 *
 * Included by main.c.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <sys/sysctl.h>
#include <sys/user.h>

#define PS4_TITLE_ID       "CUSA57548"
#define GRAPHICS_FROM      0x80000000000ULL     /* nothing from here on is for us */
#define PROT_GRAPHICS      0x30
#define MAX_SPANS          65536
#define MAPPED_DIRECTLY    4                    /* kve_type: the game's big blocks of memory */
#define SPANS_GOOD_FOR_MS  2000
#define MOST_REFUSALS      12                   /* lines in the log */

typedef struct {
    uint64_t start, end;
    int      prot, type;
} span_t;

static span_t g_spans[MAX_SPANS];
static size_t g_span_count;
static long   g_spans_from;
static struct {
    uint64_t start;             /* of the piece of memory, or the address itself */
} g_refused[MOST_REFUSALS];
static int    g_refusals;

static int compare_spans(const void *a, const void *b)
{
    const uint64_t x = ((const span_t *)a)->start, y = ((const span_t *)b)->start;
    return x < y ? -1 : x > y;
}

/* The game's memory map, in order. */
static bool read_spans(pid_t pid)
{
    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_VMMAP, pid };
    const size_t needed = offsetof(struct kinfo_vmentry, kve_protection) + sizeof(int);
    size_t size = 0;
    g_span_count = 0;
    g_spans_from = now_ms();
    if (sysctl(mib, 4, NULL, &size, NULL, 0) != 0 || size == 0 || size > 64 * 1024 * 1024)
        return false;
    size += size / 4 + 0x10000;
    uint8_t *buf = malloc(size);
    if (!buf || sysctl(mib, 4, buf, &size, NULL, 0) != 0) {
        free(buf);
        return false;
    }
    bool in_order = true;
    for (size_t at = 0; at + needed <= size && g_span_count < MAX_SPANS;) {
        struct kinfo_vmentry entry;
        memcpy(&entry, buf + at, needed);
        if (entry.kve_structsize < (int)needed)
            break;
        if (entry.kve_end > entry.kve_start) {
            in_order &= g_span_count == 0 || g_spans[g_span_count - 1].start <= entry.kve_start;
            g_spans[g_span_count++] = (span_t){ entry.kve_start, entry.kve_end, entry.kve_protection, entry.kve_type };
        }
        at += (size_t)entry.kve_structsize;
    }
    free(buf);
    if (!in_order)
        qsort(g_spans, g_span_count, sizeof(g_spans[0]), compare_spans);
    return g_span_count > 0;
}

/* The program is the first thing in the game's memory, and starts with its code. */
static uint64_t first_code(void)
{
    for (size_t i = 0; i < g_span_count; i++)
        if (g_spans[i].prot & KVME_PROT_EXEC)
            return g_spans[i].start < GRAPHICS_FROM ? g_spans[i].start : 0;
    return 0;
}

/* Why this is better not read, or NULL. `span` is where it stopped, if that is known. */
static const char *not_safe(uint64_t addr, size_t len, const span_t **span)
{
    *span = NULL;
    if (len == 0 || addr < 0x10000 || addr + len < addr)
        return "not an address";
    if (addr + len > GRAPHICS_FROM)
        return "graphics memory";
    size_t low = 0, high = g_span_count;
    while (low < high) {                /* the first one that ends after addr */
        const size_t mid = low + (high - low) / 2;
        if (g_spans[mid].end <= addr)
            low = mid + 1;
        else
            high = mid;
    }
    for (uint64_t at = addr; at < addr + len; low++) {
        if (low >= g_span_count || g_spans[low].start > at)
            return "not in the memory map";
        const span_t *s = *span = &g_spans[low];
        if (s->prot & PROT_GRAPHICS)
            return "shared with the graphics chip";
        if ((s->prot & KVME_PROT_EXEC) || !(s->prot & KVME_PROT_READ))
            return "code, or not readable";
        if (s->type < 1 || s->type > MAPPED_DIRECTLY ||
            (s->type == MAPPED_DIRECTLY && s->prot != (KVME_PROT_READ | KVME_PROT_WRITE)))
            return "not plain memory";
        at = s->end;
    }
    return NULL;
}

/* ---- reading ------------------------------------------------------------------ */

/* The same system call as the SDK's mdbg_copyout, which changes this program's rights
   before and after every read. Here they stay until rights_back(). */
#define AUTHID_COREDUMP 0x4800000000000006ULL
#ifndef MDBG_CALL
#define MDBG_CALL(cmd, args, res) syscall(573, cmd, args, res)
#endif

static struct {
    bool     is_on;
    uint64_t authid;
    uint8_t  caps[16];
} g_rights;

static bool rights_to_read(void)
{
    uint8_t all[16];
    const pid_t self = getpid();
    if (g_rights.is_on)
        return true;
    memset(all, 0xff, sizeof(all));
    g_rights.authid = kernel_get_ucred_authid(self);
    if (!g_rights.authid || kernel_get_ucred_caps(self, g_rights.caps) != 0)
        return false;
    g_rights.is_on = true;
    return kernel_set_ucred_authid(self, AUTHID_COREDUMP) == 0 && kernel_set_ucred_caps(self, all) == 0;
}

static void rights_back(void)
{
    if (!g_rights.is_on)
        return;
    kernel_set_ucred_authid(getpid(), g_rights.authid);
    kernel_set_ucred_caps(getpid(), g_rights.caps);
    g_rights.is_on = false;
}

static bool quiet_read(pid_t pid, uint64_t addr, void *out, size_t len)
{
    struct { uint64_t type, cmd; } cmd = { 1, 0x12 };
    struct { int32_t pid; uint64_t src, dst, len; } args = { pid, addr, (uint64_t)(uintptr_t)out, len };
    struct { int32_t status; uint64_t len; } res;
    if (!rights_to_read())
        return false;
    do {
        memset(&res, 0, sizeof(res));
        if (MDBG_CALL(&cmd, &args, &res) == -1 || res.len > args.len)
            return false;
        args.src += res.len;
        args.dst += res.len;
        args.len -= res.len;
    } while (res.status != 0 && args.len && res.len);
    return true;
}

/* Asked before every read of a PS4 game. */
static bool may_read(pid_t pid, uint64_t addr, size_t len)
{
    const span_t *span;
    const char *why = not_safe(addr, len, &span);
    /* The game may have got new memory since the last look at the map. */
    if (why && !span && addr >= 0x10000 && addr < GRAPHICS_FROM && now_ms() - g_spans_from > SPANS_GOOD_FOR_MS) {
        if (!read_spans(pid))
            return false;
        why = not_safe(addr, len, &span);
    }
    const uint64_t place = span ? span->start : addr;
    bool is_told = false;
    for (int i = 0; i < g_refusals; i++)
        is_told |= g_refused[i].start == place;
    if (why && !is_told && g_refusals < MOST_REFUSALS) {
        g_refused[g_refusals++].start = place;
        logmsg("not read: 0x%llx, %s (permission 0x%x, type %d)", (unsigned long long)addr, why, span ? span->prot : 0,
               span ? span->type : 0);
    }
    return why == NULL;
}

static bool ps4_read(pid_t pid, intptr_t addr, void *out, size_t len)
{
    return may_read(pid, (uint64_t)addr, len) && quiet_read(pid, (uint64_t)addr, out, len);
}

/* Twice into differently filled memory: a blocked read can say yes and copy nothing. */
static bool ps4_read_twice(pid_t pid, intptr_t addr, void *out, size_t len)
{
    uint8_t again[64];
    if (len > sizeof(again))
        return false;
    memset(out, 0xA5, len);
    memset(again, 0x5A, sizeof(again));
    return ps4_read(pid, addr, out, len) && ps4_read(pid, addr, again, len) && memcmp(out, again, len) == 0;
}
