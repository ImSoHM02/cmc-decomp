#ifndef ALCHEMY_IGREPORT_H
#define ALCHEMY_IGREPORT_H

/* Alchemy's reports. Each formats its message and passes it with its level (1, 2, 4 or 6) to the
   installed report handler (func_00167ED0, handler pointer D_003F0400), returning the handler's
   answer; every level is answered the same way. */
extern "C" int func_00167BD0(const char* format, ...); /* level 4: warning */
extern "C" int func_00167D20(const char* format, ...); /* level 2: failure, e.g. an external entry that failed to load */

extern "C" int func_00167CB0(const char* format, ...); /* level 1 (game-engine.md, alch226), e.g. the arena pool state allocation failing */ /* hand: alch371 */

/* Answers of the warning report. */
#define IG_REPORT_BREAK 1  /* stop in the debugger */
#define IG_REPORT_IGNORE 2 /* ignore this warning from now on */

/* The debug break an IG_REPORT_BREAK answer asks for. It is compiled out of this build. */
#define IG_DEBUG_BREAK()

/* Reports a warning unless the site has been told to ignore it. `ignore` is the site's own flag; an
   IG_REPORT_IGNORE answer sets it. The rest of the arguments are the format and its values. */
#define IG_REPORT_WARNING(ignore, ...)                     \
    if (!(ignore)) {                                       \
        int answer_ = func_00167BD0(__VA_ARGS__);          \
        if (answer_ == IG_REPORT_BREAK) {                  \
            IG_DEBUG_BREAK();                              \
        } else if (answer_ == IG_REPORT_IGNORE) {          \
            ignore = true;                                 \
        }                                                  \
    }

/* The same for a level-2 failure report. */
#define IG_REPORT_FAILURE(ignore, ...)                     \
    if (!(ignore)) {                                       \
        int answer_ = func_00167D20(__VA_ARGS__);          \
        if (answer_ == IG_REPORT_BREAK) {                  \
            IG_DEBUG_BREAK();                              \
        } else if (answer_ == IG_REPORT_IGNORE) {          \
            ignore = true;                                 \
        }                                                  \
    }

/* The same for func_00167CB0's report (hand: alch371; igArenaMemoryPool::vfunc168). */
#define IG_REPORT_ERROR(ignore, ...)                       \
    if (!(ignore)) {                                       \
        int answer_ = func_00167CB0(__VA_ARGS__);          \
        if (answer_ == IG_REPORT_BREAK) {                  \
            IG_DEBUG_BREAK();                              \
        } else if (answer_ == IG_REPORT_IGNORE) {          \
            ignore = true;                                 \
        }                                                  \
    }

#endif
