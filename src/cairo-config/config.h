/*
 * config.h: the defines cairo 1.18.6's meson build writes for this module's feature set
 * (image, recording, observer, mime, user fonts, PNG, PDF, PostScript, SVG, script and tee
 * surfaces, FreeType and fontconfig fonts; no X11, XCB, Quartz or Win32) with GCC or Clang
 * on macOS or Linux. cairo's sources include it as "config.h"; config.m4 compiles them with
 * this folder first on the include path and without PHP's include paths, so phpize's own
 * config.h never reaches them.
 *
 * Written from `meson setup` of the 1.18.6 tag on macOS 15 (arm64, Homebrew) and Ubuntu
 * 24.04 (x86_64). The defines the two runs disagree on are the ones below that depend on
 * the CPU or the C library; everything else is the same on both.
 */

#ifndef EXT_CAIRO_CONFIG_H
#define EXT_CAIRO_CONFIG_H

/* meson: not ['x86', 'x86_64'].contains(host_machine.cpu_family()) */
#if !defined(__x86_64__) && !defined(__i386__)
#  define ATOMIC_OP_NEEDS_MEMORY_BARRIER 1
#endif

#define CAIRO_HAS_DLSYM 1
#define CAIRO_HAS_PTHREAD 1
#define CAIRO_HAS_REAL_PTHREAD 1

/* pixman >= 0.42.3: the vendored pixman is 0.46.4. */
#define HAS_PIXMAN_GLYPHS 1
#define HAS_PIXMAN_r8g8b8_sRGB 1

#define HAVE_ALARM 1
#define HAVE_ALLOCA_H 1
#define HAVE_C11_ATOMIC_PRIMITIVES 1
#define HAVE_CLOCK_GETTIME 1
#define HAVE_CTIME_R 1
#define HAVE_DRAND48 1
#define HAVE_FCFINI 1
#define HAVE_FCINIT 1
#define HAVE_FCNTL_H 1
#define HAVE_FECLEAREXCEPT 1
#define HAVE_FENV_H 1
#define HAVE_FLOCKFILE 1
#define HAVE_FORK 1

/* FreeType 2.13.2 is the floor config.m4 checks: it has FT_SVG_Document, FT_LOAD_NO_SVG and
 * FT_Get_Color_Glyph_Paint, so meson sets all three on every machine this module builds on. */
#define HAVE_FT_COLR_V1 1
#define HAVE_FT_LOAD_NO_SVG 1
#define HAVE_FT_SVG_DOCUMENT 1

#define HAVE_FUNLOCKFILE 1
#define HAVE_GETLINE 1
#define HAVE_GMTIME_R 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIBGEN_H 1
#define HAVE_LINK 1
#define HAVE_LOCALTIME_R 1
#define HAVE_MKDIR 2
#define HAVE_MMAP 1
#define HAVE_NEWLOCALE 1
#define HAVE_POLL_H 1
#define HAVE_RAISE 1
#define HAVE_SCHED_H 1
#define HAVE_SETJMP_H 1
#define HAVE_SIGNAL_H 1
#define HAVE_STDINT_H 1
#define HAVE_STRNDUP
#define HAVE_STRTOD_L 1
#define HAVE_SYS_IOCTL_H 1
#define HAVE_SYS_MMAN_H 1
#define HAVE_SYS_POLL_H 1
#define HAVE_SYS_SOCKET_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_UN_H 1
#define HAVE_SYS_WAIT_H 1
#define HAVE_TERMIOS_H 1
#define HAVE_TIME_H 1
#define HAVE_UINT64_T 1
#define HAVE_UNISTD_H 1
#define HAVE_WAITPID 1
#define HAVE_ZLIB 1
#define HAVE___UINT128_T 1

/* glibc only. */
#if defined(__linux__)
#  define HAVE_BYTESWAP_H 1
#  define HAVE_FEDISABLEEXCEPT 1
#  define HAVE_FEENABLEEXCEPT 1
#  define HAVE_SCHED_GETAFFINITY 1
#endif

/* macOS only. */
#if defined(__APPLE__)
#  define HAVE_XLOCALE_H 1
#endif

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#  define WORDS_BIGENDIAN 1
#endif
#if defined(__FLOAT_WORD_ORDER__) && __FLOAT_WORD_ORDER__ == __ORDER_BIG_ENDIAN__
#  define FLOAT_WORDS_BIGENDIAN 1
#endif

#define SIZEOF_INT 4
#define SIZEOF_LONG __SIZEOF_LONG__
#define SIZEOF_LONG_LONG 8
#define SIZEOF_SIZE_T __SIZEOF_SIZE_T__
#define SIZEOF_VOID_P __SIZEOF_POINTER__

#define WARN_UNUSED_RESULT __attribute__((__warn_unused_result__))

#endif
