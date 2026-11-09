#ifndef ALCHEMY_IGREPORT_H
#define ALCHEMY_IGREPORT_H

/* Alchemy's warning report: prints the formatted message and returns the answer given to it. */
extern "C" int func_00167BD0(const char* format, ...);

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

#endif
