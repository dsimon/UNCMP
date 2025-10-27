/*******************************************************************
* UNCMP - compat.h
*
* Compatibility layer for porting DOS code to POSIX/Linux systems.
* Provides replacements for DOS-specific functions and structures.
*
* Created for Linux port (2025)
*******************************************************************/

#ifndef COMPAT_H
#define COMPAT_H

#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

/* DOS date/time conversion functions */
unsigned short dos_getdate(time_t unixtime);
unsigned short dos_gettime(time_t unixtime);
time_t dos_to_unixtime(unsigned short dosdate, unsigned short dostime);

/* String manipulation - DOS had strupr() as a standard function */
char *strupr(char *str);

/* File information structure that mimics DOS findfirst/findnext */
struct file_info {
    char name[256];
    mode_t mode;
    time_t mtime;
    unsigned short wr_date;  /* DOS format date */
    unsigned short wr_time;  /* DOS format time */
};

/* File finding - replacement for DOS _dos_findfirst/findfirst */
int compat_stat_file(const char *path, struct file_info *info);

/* Set file modification time - replacement for _dos_setftime */
int compat_set_file_time(const char *path, unsigned short dosdate, unsigned short dostime);

#endif /* COMPAT_H */
