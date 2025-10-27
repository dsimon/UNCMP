/*******************************************************************
* UNCMP - compat.c
*
* Compatibility layer implementation for porting DOS code to
* POSIX/Linux systems.
*
* Created for Linux port (2025)
*******************************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <utime.h>
#include "compat.h"

/*
 * Convert DOS date format to individual components
 * DOS date format: bits 0-4=day, 5-8=month, 9-15=year (relative to 1980)
 */
void dos_decode_date(unsigned short dosdate, int *year, int *month, int *day) {
    *day = dosdate & 0x1F;
    *month = (dosdate >> 5) & 0x0F;
    *year = ((dosdate >> 9) & 0x7F) + 1980;
}

/*
 * Convert DOS time format to individual components
 * DOS time format: bits 0-4=seconds/2, 5-10=minutes, 11-15=hours
 */
void dos_decode_time(unsigned short dostime, int *hour, int *min, int *sec) {
    *sec = (dostime & 0x1F) * 2;
    *min = (dostime >> 5) & 0x3F;
    *hour = (dostime >> 11) & 0x1F;
}

/*
 * Convert Unix time_t to DOS date format
 */
unsigned short dos_getdate(time_t unixtime) {
    struct tm *tm = localtime(&unixtime);
    if (!tm) return 0;

    int year = tm->tm_year + 1900;
    int month = tm->tm_mon + 1;
    int day = tm->tm_mday;

    if (year < 1980) year = 1980;
    if (year > 2107) year = 2107;

    return (unsigned short)(((year - 1980) << 9) | (month << 5) | day);
}

/*
 * Convert Unix time_t to DOS time format
 */
unsigned short dos_gettime(time_t unixtime) {
    struct tm *tm = localtime(&unixtime);
    if (!tm) return 0;

    int hour = tm->tm_hour;
    int min = tm->tm_min;
    int sec = tm->tm_sec / 2;  /* DOS stores seconds/2 */

    return (unsigned short)((hour << 11) | (min << 5) | sec);
}

/*
 * Convert DOS date/time to Unix timestamp
 */
time_t dos_to_unixtime(unsigned short dosdate, unsigned short dostime) {
    struct tm tm = {0};
    int year, month, day, hour, min, sec;

    dos_decode_date(dosdate, &year, &month, &day);
    dos_decode_time(dostime, &hour, &min, &sec);

    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = min;
    tm.tm_sec = sec;
    tm.tm_isdst = -1;  /* Let mktime() determine DST */

    return mktime(&tm);
}

/*
 * Convert string to uppercase (DOS had this as a standard function)
 */
char *strupr(char *str) {
    char *p = str;
    while (*p) {
        *p = toupper((unsigned char)*p);
        p++;
    }
    return str;
}

/*
 * Get file information - replacement for DOS _dos_findfirst/findfirst
 * Returns 0 if file exists, -1 if not
 */
int compat_stat_file(const char *path, struct file_info *info) {
    struct stat st;

    if (stat(path, &st) != 0) {
        return -1;  /* File not found */
    }

    /* Fill in the file_info structure */
    strncpy(info->name, path, sizeof(info->name) - 1);
    info->name[sizeof(info->name) - 1] = '\0';
    info->mode = st.st_mode;
    info->mtime = st.st_mtime;

    /* Convert Unix timestamp to DOS date/time format */
    info->wr_date = dos_getdate(st.st_mtime);
    info->wr_time = dos_gettime(st.st_mtime);

    return 0;  /* Success */
}

/*
 * Set file modification time - replacement for _dos_setftime
 */
int compat_set_file_time(const char *path, unsigned short dosdate, unsigned short dostime) {
    time_t mtime = dos_to_unixtime(dosdate, dostime);
    struct utimbuf times;

    times.actime = mtime;   /* Access time */
    times.modtime = mtime;  /* Modification time */

    return utime(path, &times);
}
