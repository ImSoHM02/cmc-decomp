/* Minimal C library declarations for the imported C libraries (zlib, libpng). */
#ifndef _TIME_H
#define _TIME_H

typedef long time_t;

struct tm {
    int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst;
};

struct tm *gmtime(const time_t *t);
time_t time(time_t *t);

#endif
