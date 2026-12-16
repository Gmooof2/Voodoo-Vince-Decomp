/* Public zlib contrib/minizip unzip.c source, altered: declarations in-file, unmatched procs out.
 * unzip.c -- IO on .zip files using zlib
 * Version 0.15 beta, Mar 19th, 1998, Copyright (C) 1998 Gilles Vollant
 */
#include "../../../../include/decomp.h"
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strlen) // retail inlines strlen in unzLocateFile under /O1 /Oy (C0181)
#pragma intrinsic(strcmp) // retail inlines strcmp in unzStringFileNameCompare under /O1 /Oy

typedef unsigned char  Byte;
typedef unsigned int   uInt;
typedef unsigned long  uLong;
typedef Byte           Bytef;
typedef void          *voidpf;
typedef void          *voidp;

typedef voidp unzFile;

#define UNZ_OK          (0)
#define UNZ_PARAMERROR  (-102)
#define UNZ_CRCERROR    (-105)

typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)(voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s { // NAME: proto-pdb:default.pdb
    Bytef    *next_in;                 // 0x00
    uInt     avail_in;                 // 0x04
    uLong    total_in;                 // 0x08
    Bytef    *next_out;                // 0x0C
    uInt     avail_out;                // 0x10
    uLong    total_out;                // 0x14
    char     *msg;                     // 0x18
    struct internal_state *state;      // 0x1C
    alloc_func zalloc;                 // 0x20
    free_func  zfree;                  // 0x24
    voidpf     opaque;                 // 0x28
    int     data_type;                 // 0x2C
    uLong   adler;                     // 0x30
    uLong   reserved;                  // 0x34
} z_stream;
DECOMP_SIZE_ASSERT(z_stream, 0x38);

int inflateEnd(z_stream *z); // NAME: proto-pdb:default.pdb
int inflate(z_stream *z, int f); // NAME: proto-pdb:default.pdb
uLong crc32(uLong crc, const Bytef *buf, uInt len); // NAME: proto-pdb:default.pdb

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_ERRNO        (-1)
#define Z_SYNC_FLUSH    2
void BeepZLIB_Free(void *p); // NAME: proto-pdb:default.pdb

#define TRYFREE(p) BeepZLIB_Free(p)

typedef struct file_in_zip_read_info_s { // NAME: proto-pdb:default.pdb
    char  *read_buffer;                // 0x00
    z_stream stream;                   // 0x04
    uLong pos_in_zipfile;              // 0x3C
    uLong stream_initialised;          // 0x40
    uLong offset_local_extrafield;     // 0x44
    uInt  size_local_extrafield;       // 0x48
    uLong pos_local_extrafield;        // 0x4C
    uLong crc32;                       // 0x50
    uLong crc32_wait;                  // 0x54
    uLong rest_read_compressed;        // 0x58
    uLong rest_read_uncompressed;      // 0x5C
    FILE* file;                        // 0x60
    uLong compression_method;          // 0x64
    uLong byte_before_the_zipfile;     // 0x68
} file_in_zip_read_info_s;
DECOMP_SIZE_ASSERT(file_in_zip_read_info_s, 0x6C);

typedef struct unz_global_info_s { // NAME: proto-pdb:default.pdb
    uLong number_entry;                // 0x00
    uLong size_comment;                // 0x04
} unz_global_info;
DECOMP_SIZE_ASSERT(unz_global_info, 0x8);

typedef struct tm_unz_s { // NAME: proto-pdb:default.pdb
    uInt tm_sec;                       // 0x00
    uInt tm_min;                       // 0x04
    uInt tm_hour;                      // 0x08
    uInt tm_mday;                      // 0x0C
    uInt tm_mon;                       // 0x10
    uInt tm_year;                      // 0x14
} tm_unz;
DECOMP_SIZE_ASSERT(tm_unz, 0x18);

typedef struct unz_file_info_s { // NAME: proto-pdb:default.pdb
    uLong version;                     // 0x00
    uLong version_needed;              // 0x04
    uLong flag;                        // 0x08
    uLong compression_method;          // 0x0C
    uLong dosDate;                     // 0x10
    uLong crc;                         // 0x14
    uLong compressed_size;             // 0x18
    uLong uncompressed_size;           // 0x1C
    uLong size_filename;               // 0x20
    uLong size_file_extra;             // 0x24
    uLong size_file_comment;           // 0x28
    uLong disk_num_start;              // 0x2C
    uLong internal_fa;                 // 0x30
    uLong external_fa;                 // 0x34
    tm_unz tmu_date;                   // 0x38
} unz_file_info;
DECOMP_SIZE_ASSERT(unz_file_info, 0x50);

typedef struct unz_file_info_internal_s { // NAME: proto-pdb:default.pdb
    uLong offset_curfile;              // 0x00
} unz_file_info_internal;
DECOMP_SIZE_ASSERT(unz_file_info_internal, 0x4);

typedef struct unz_s { // NAME: proto-pdb:default.pdb
    FILE* file;                       // 0x00
    unz_global_info gi;               // 0x04
    uLong byte_before_the_zipfile;    // 0x0C
    uLong num_file;                   // 0x10
    uLong pos_in_central_dir;         // 0x14
    uLong current_file_ok;            // 0x18
    uLong central_pos;                // 0x1C
    uLong size_central_dir;           // 0x20
    uLong offset_central_dir;         // 0x24
    unz_file_info cur_file_info;      // 0x28
    unz_file_info_internal cur_file_info_internal; // 0x78
    file_in_zip_read_info_s* pfile_in_zip_read; // 0x7C
} unz_s;
DECOMP_SIZE_ASSERT(unz_s, 0x80);

#define UNZ_END_OF_LIST_OF_FILE (-100)
#define UNZ_EOF         (0)
#define UNZ_ERRNO       (Z_ERRNO)
#define UNZ_BUFSIZE     (16384)
#define SIZECENTRALDIRITEM (0x2e)

#define UNZ_BADZIPFILE  (-103)

// FUNCTION: USA 0x00038711
// NAME: proto-pdb:default.pdb
static int unzlocal_getByte(FILE *fin, int *pi)
{
    unsigned char c;
    // !FAKE: provenance; neutral stand-in for minizip's err; the PDB records no local
    int v0 = fread(&c, 1, 1, fin);
    if (v0 == 1)
    {
        *pi = (int)c;
        return UNZ_OK;
    }
    else
    {
        if (ferror(fin))
            return UNZ_ERRNO;
        else
            return UNZ_EOF;
    }
}

// FUNCTION: USA 0x00038743
// NAME: proto-pdb:default.pdb
static int unzlocal_getShort(FILE *fin, uLong *pX)
{
    // !FAKE: provenance; neutral stand-ins for minizip's x and err; the PDB records no local
    uLong v0;
    int i;
    int v1;

    v1 = unzlocal_getByte(fin, &i);
    v0 = (uLong)i;

    if (v1 == UNZ_OK)
        v1 = unzlocal_getByte(fin, &i);
    v0 += ((uLong)i) << 8;

    if (v1 == UNZ_OK)
        *pX = v0;
    else
        *pX = 0;
    return v1;
}

// FUNCTION: USA 0x0003877D
// NAME: proto-pdb:default.pdb
static int unzlocal_getLong(FILE *fin, uLong *pX)
{
    // !FAKE: provenance; neutral stand-ins for minizip's x and err; the PDB records no local
    uLong v0;
    int i;
    int v1;

    v1 = unzlocal_getByte(fin, &i);
    v0 = (uLong)i;

    if (v1 == UNZ_OK)
        v1 = unzlocal_getByte(fin, &i);
    v0 += ((uLong)i) << 8;

    if (v1 == UNZ_OK)
        v1 = unzlocal_getByte(fin, &i);
    v0 += ((uLong)i) << 16;

    if (v1 == UNZ_OK)
        v1 = unzlocal_getByte(fin, &i);
    v0 += ((uLong)i) << 24;

    if (v1 == UNZ_OK)
        *pX = v0;
    else
        *pX = 0;
    return v1;
}

// FUNCTION: USA 0x000387E3
// NAME: proto-pdb:default.pdb
static int strcmpcasenosensitive_internal(const char *fileName1, const char *fileName2)
{
    for (;;)
    {
        // !FAKE: provenance; neutral stand-ins for minizip's c1 and c2; the PDB records no local
        char v0 = *(fileName1++);
        char v1 = *(fileName2++);
        if ((v0 >= 'a') && (v0 <= 'z'))
            v0 -= 0x20;
        if ((v1 >= 'a') && (v1 <= 'z'))
            v1 -= 0x20;
        if (v0 == '\0')
            return ((v1 == '\0') ? 0 : -1);
        if (v1 == '\0')
            return 1;
        if (v0 < v1)
            return -1;
        if (v0 > v1)
            return 1;
    }
}

// FUNCTION: USA 0x00038821
// NAME: proto-pdb:default.pdb
int unzStringFileNameCompare(const char *fileName1, const char *fileName2, int iCaseSensitivity)
{
    if (iCaseSensitivity == 0)
        iCaseSensitivity = 2;

    if (iCaseSensitivity == 1)
        return strcmp(fileName1, fileName2);

    return strcmpcasenosensitive_internal(fileName1, fileName2);
}

// FUNCTION: USA 0x00038874
// NAME: proto-pdb:default.pdb
static void unzlocal_DosDateToTmuDate(uLong ulDosDate, tm_unz *ptm)
{
    // !FAKE: provenance; neutral stand-in for minizip's uDate; the PDB records no local
    uLong v0;
    v0 = (uLong)(ulDosDate >> 16);
    ptm->tm_mday = (uInt)(v0 & 0x1f);
    ptm->tm_mon = (uInt)((((v0) & 0x1E0) / 0x20) - 1);
    ptm->tm_year = (uInt)(((v0 & 0x0FE00) / 0x0200) + 1980);

    ptm->tm_hour = (uInt)((ulDosDate & 0xF800) / 0x800);
    ptm->tm_min = (uInt)((ulDosDate & 0x7E0) / 0x20);
    ptm->tm_sec = (uInt)(2 * (ulDosDate & 0x1f));
}

// FUNCTION: USA 0x000388BB
// NAME: proto-pdb:default.pdb
static int unzlocal_GetCurrentFileInfoInternal(unzFile file, unz_file_info *pfile_info,
    unz_file_info_internal *pfile_info_internal, char *szFileName, uLong fileNameBufferSize,
    void *extraField, uLong extraFieldBufferSize, char *szComment, uLong commentBufferSize)
{
    // !FAKE: provenance; neutral stand-in for minizip's s; the PDB records no local
    unz_s* v0;
    unz_file_info file_info;
    unz_file_info_internal file_info_internal;
    int err = UNZ_OK;
    uLong uMagic;
    long lSeek = 0;

    if (file == NULL)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    if (fseek(v0->file, v0->pos_in_central_dir + v0->byte_before_the_zipfile, SEEK_SET) != 0)
        err = UNZ_ERRNO;

    if (err == UNZ_OK)
        if (unzlocal_getLong(v0->file, &uMagic) != UNZ_OK)
            err = UNZ_ERRNO;
        else if (uMagic != 0x02014b50)
            err = UNZ_BADZIPFILE;

    if (unzlocal_getShort(v0->file, &file_info.version) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.version_needed) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.flag) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.compression_method) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getLong(v0->file, &file_info.dosDate) != UNZ_OK)
        err = UNZ_ERRNO;

    unzlocal_DosDateToTmuDate(file_info.dosDate, &file_info.tmu_date);

    if (unzlocal_getLong(v0->file, &file_info.crc) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getLong(v0->file, &file_info.compressed_size) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getLong(v0->file, &file_info.uncompressed_size) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.size_filename) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.size_file_extra) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.size_file_comment) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.disk_num_start) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(v0->file, &file_info.internal_fa) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getLong(v0->file, &file_info.external_fa) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getLong(v0->file, &file_info_internal.offset_curfile) != UNZ_OK)
        err = UNZ_ERRNO;

    lSeek += file_info.size_filename;
    if ((err == UNZ_OK) && (szFileName != NULL))
    {
        uLong uSizeRead;
        if (file_info.size_filename < fileNameBufferSize)
        {
            *(szFileName + file_info.size_filename) = '\0';
            uSizeRead = file_info.size_filename;
        }
        else
            uSizeRead = fileNameBufferSize;

        if ((file_info.size_filename > 0) && (fileNameBufferSize > 0))
            if (fread(szFileName, (uInt)uSizeRead, 1, v0->file) != 1)
                err = UNZ_ERRNO;
        lSeek -= uSizeRead;
    }

    if ((err == UNZ_OK) && (extraField != NULL))
    {
        uLong uSizeRead;
        if (file_info.size_file_extra < extraFieldBufferSize)
            uSizeRead = file_info.size_file_extra;
        else
            uSizeRead = extraFieldBufferSize;

        if (lSeek != 0)
            if (fseek(v0->file, lSeek, SEEK_CUR) == 0)
                lSeek = 0;
            else
                err = UNZ_ERRNO;
        if ((file_info.size_file_extra > 0) && (extraFieldBufferSize > 0))
            if (fread(extraField, (uInt)uSizeRead, 1, v0->file) != 1)
                err = UNZ_ERRNO;
        lSeek += file_info.size_file_extra - uSizeRead;
    }
    else
        lSeek += file_info.size_file_extra;

    if ((err == UNZ_OK) && (szComment != NULL))
    {
        uLong uSizeRead;
        if (file_info.size_file_comment < commentBufferSize)
        {
            *(szComment + file_info.size_file_comment) = '\0';
            uSizeRead = file_info.size_file_comment;
        }
        else
            uSizeRead = commentBufferSize;

        if (lSeek != 0)
            if (fseek(v0->file, lSeek, SEEK_CUR) == 0)
                lSeek = 0;
            else
                err = UNZ_ERRNO;
        if ((file_info.size_file_comment > 0) && (commentBufferSize > 0))
            if (fread(szComment, (uInt)uSizeRead, 1, v0->file) != 1)
                err = UNZ_ERRNO;
        lSeek += file_info.size_file_comment - uSizeRead;
    }
    else
        lSeek += file_info.size_file_comment;

    if ((err == UNZ_OK) && (pfile_info != NULL))
        *pfile_info = file_info;

    if ((err == UNZ_OK) && (pfile_info_internal != NULL))
        *pfile_info_internal = file_info_internal;

    return err;
}

// FUNCTION: USA 0x00038B65
// PROTOTYPE: PREVIEW 0x0042725C identical
// NAME: proto-pdb:default.pdb
int unzGetCurrentFileInfo(unzFile file, unz_file_info *pfile_info, char *szFileName, uLong fileNameBufferSize,
    void *extraField, uLong extraFieldBufferSize, char *szComment, uLong commentBufferSize)
{
    return unzlocal_GetCurrentFileInfoInternal(file, pfile_info, NULL, szFileName, fileNameBufferSize,
                                               extraField, extraFieldBufferSize, szComment, commentBufferSize);
}

// FUNCTION: USA 0x00038B8C
// PROTOTYPE: PREVIEW 0x00427283 identical
// NAME: proto-pdb:default.pdb
int unzGoToFirstFile(unzFile file)
{
    // !FAKE: provenance; neutral stand-ins for minizip's err and s; the PDB records no local
    int v1 = UNZ_OK;
    unz_s* v0;
    if (file == NULL)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    v0->pos_in_central_dir = v0->offset_central_dir;
    v0->num_file = 0;
    v1 = unzlocal_GetCurrentFileInfoInternal(file, &v0->cur_file_info, &v0->cur_file_info_internal,
                                             NULL, 0, NULL, 0, NULL, 0);
    v0->current_file_ok = (v1 == UNZ_OK);
    return v1;
}

// FUNCTION: USA 0x00038BCB
// PROTOTYPE: PREVIEW 0x004272C2 identical
// NAME: proto-pdb:default.pdb
int unzGoToNextFile(unzFile file)
{
    // !FAKE: provenance; neutral stand-ins for minizip's s and err; the PDB records no local
    unz_s* v0;
    int v1;
    if (file == NULL)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    if (!v0->current_file_ok)
        return UNZ_END_OF_LIST_OF_FILE;
    if (v0->num_file + 1 == v0->gi.number_entry)
        return UNZ_END_OF_LIST_OF_FILE;
    v0->pos_in_central_dir += SIZECENTRALDIRITEM + v0->cur_file_info.size_filename +
                              v0->cur_file_info.size_file_extra + v0->cur_file_info.size_file_comment;
    v0->num_file++;
    v1 = unzlocal_GetCurrentFileInfoInternal(file, &v0->cur_file_info, &v0->cur_file_info_internal,
                                             NULL, 0, NULL, 0, NULL, 0);
    v0->current_file_ok = (v1 == UNZ_OK);
    return v1;
}

#define UNZ_MAXFILENAMEINZIP (256)

int unzStringFileNameCompare(const char *fileName1, const char *fileName2, int iCaseSensitivity); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x00038C26
// NAME: proto-pdb:default.pdb
int unzLocateFile(unzFile file, const char *szFileName, int iCaseSensitivity)
{
    // !FAKE: provenance; neutral stand-ins for minizip's s and err; the PDB records no local
    unz_s* v0;
    int v1;
    uLong num_fileSaved;
    uLong pos_in_central_dirSaved;
    if (file == NULL)
        return UNZ_PARAMERROR;
    if (strlen(szFileName) >= UNZ_MAXFILENAMEINZIP)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    if (!v0->current_file_ok)
        return UNZ_END_OF_LIST_OF_FILE;
    num_fileSaved = v0->num_file;
    pos_in_central_dirSaved = v0->pos_in_central_dir;
    v1 = unzGoToFirstFile(file);
    while (v1 == UNZ_OK) {
        char szCurrentFileName[UNZ_MAXFILENAMEINZIP + 1];
        unzGetCurrentFileInfo(file, NULL, szCurrentFileName, sizeof(szCurrentFileName) - 1, NULL, 0, NULL, 0);
        if (unzStringFileNameCompare(szCurrentFileName, szFileName, iCaseSensitivity) == 0)
            return UNZ_OK;
        v1 = unzGoToNextFile(file);
    }
    v0->num_file = num_fileSaved;
    v0->pos_in_central_dir = pos_in_central_dirSaved;
    return v1;
}

#define SIZEZIPLOCALHEADER (0x1e)
#define Z_DEFLATED      8

// FUNCTION: USA 0x00038CC6
// NAME: proto-pdb:default.pdb
static int unzlocal_CheckCurrentFileCoherencyHeader(unz_s *s, uInt *piSizeVar,
    uLong *poffset_local_extrafield, uInt *psize_local_extrafield)
{
    uLong uMagic, uData, uFlags;
    uLong size_filename;
    uLong size_extra_field;
    int err = UNZ_OK;

    *piSizeVar = 0;
    *poffset_local_extrafield = 0;
    *psize_local_extrafield = 0;

    if (fseek(s->file, s->cur_file_info_internal.offset_curfile + s->byte_before_the_zipfile, SEEK_SET) != 0)
        return UNZ_ERRNO;

    if (err == UNZ_OK)
        if (unzlocal_getLong(s->file, &uMagic) != UNZ_OK)
            err = UNZ_ERRNO;
        else if (uMagic != 0x04034b50)
            err = UNZ_BADZIPFILE;

    if (unzlocal_getShort(s->file, &uData) != UNZ_OK)
        err = UNZ_ERRNO;
    if (unzlocal_getShort(s->file, &uFlags) != UNZ_OK)
        err = UNZ_ERRNO;

    if (unzlocal_getShort(s->file, &uData) != UNZ_OK)
        err = UNZ_ERRNO;
    else if ((err == UNZ_OK) && (uData != s->cur_file_info.compression_method))
        err = UNZ_BADZIPFILE;

    if ((err == UNZ_OK) && (s->cur_file_info.compression_method != 0) &&
        (s->cur_file_info.compression_method != Z_DEFLATED))
        err = UNZ_BADZIPFILE;

    if (unzlocal_getLong(s->file, &uData) != UNZ_OK) /* date/time */
        err = UNZ_ERRNO;

    if (unzlocal_getLong(s->file, &uData) != UNZ_OK) /* crc */
        err = UNZ_ERRNO;
    else if ((err == UNZ_OK) && (uData != s->cur_file_info.crc) && ((uFlags & 8) == 0))
        err = UNZ_BADZIPFILE;

    if (unzlocal_getLong(s->file, &uData) != UNZ_OK) /* size compr */
        err = UNZ_ERRNO;
    else if ((err == UNZ_OK) && (uData != s->cur_file_info.compressed_size) && ((uFlags & 8) == 0))
        err = UNZ_BADZIPFILE;

    if (unzlocal_getLong(s->file, &uData) != UNZ_OK) /* size uncompr */
        err = UNZ_ERRNO;
    else if ((err == UNZ_OK) && (uData != s->cur_file_info.uncompressed_size) && ((uFlags & 8) == 0))
        err = UNZ_BADZIPFILE;

    if (unzlocal_getShort(s->file, &size_filename) != UNZ_OK)
        err = UNZ_ERRNO;
    else if ((err == UNZ_OK) && (size_filename != s->cur_file_info.size_filename))
        err = UNZ_BADZIPFILE;

    *piSizeVar += (uInt)size_filename;

    if (unzlocal_getShort(s->file, &size_extra_field) != UNZ_OK)
        err = UNZ_ERRNO;
    *poffset_local_extrafield = s->cur_file_info_internal.offset_curfile + SIZEZIPLOCALHEADER + size_filename;
    *psize_local_extrafield = (uInt)size_extra_field;

    *piSizeVar += (uInt)size_extra_field;

    return err;
}

// FUNCTION: USA 0x00038E68
// PROTOTYPE: PREVIEW 0x0042755F identical
// NAME: proto-pdb:default.pdb
int unzReadCurrentFile(unzFile file, voidp buf, unsigned len)
{
    int err = UNZ_OK;
    uInt iRead = 0;
    // !FAKE: provenance; neutral stand-ins for minizip's s and pfile_in_zip_read_info; the PDB records no local
    unz_s* v0;
    file_in_zip_read_info_s* v1;
    if (file == NULL)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    v1 = v0->pfile_in_zip_read;
    if (v1 == NULL)
        return UNZ_PARAMERROR;
    if (v1->read_buffer == NULL)
        return UNZ_END_OF_LIST_OF_FILE;
    if (len == 0)
        return 0;
    v1->stream.next_out = (Bytef*)buf;
    v1->stream.avail_out = (uInt)len;
    if (len > v1->rest_read_uncompressed)
        v1->stream.avail_out = (uInt)v1->rest_read_uncompressed;
    while (v1->stream.avail_out > 0) {
        if (v1->stream.avail_in == 0 && v1->rest_read_compressed > 0) {
            // !FAKE: provenance; neutral stand-in for minizip's uReadThis; the PDB records no local
            uInt v2 = UNZ_BUFSIZE;
            if (v1->rest_read_compressed < v2)
                v2 = (uInt)v1->rest_read_compressed;
            if (v2 == 0)
                return UNZ_EOF;
            if (fseek(v1->file, v1->pos_in_zipfile + v1->byte_before_the_zipfile, SEEK_SET) != 0)
                return UNZ_ERRNO;
            if (fread(v1->read_buffer, v2, 1, v1->file) != 1)
                return UNZ_ERRNO;
            v1->pos_in_zipfile += v2;
            v1->rest_read_compressed -= v2;
            v1->stream.next_in = (Bytef*)v1->read_buffer;
            v1->stream.avail_in = (uInt)v2;
        }
        if (v1->compression_method == 0) {
            // !FAKE: provenance; neutral stand-ins for minizip's uDoCopy and i; the PDB records no local
            uInt v3, v4;
            if (v1->stream.avail_out < v1->stream.avail_in)
                v3 = v1->stream.avail_out;
            else
                v3 = v1->stream.avail_in;
            for (v4 = 0; v4 < v3; v4++)
                *(v1->stream.next_out + v4) = *(v1->stream.next_in + v4);
            v1->crc32 = crc32(v1->crc32, v1->stream.next_out, v3);
            v1->rest_read_uncompressed -= v3;
            v1->stream.avail_in -= v3;
            v1->stream.avail_out -= v3;
            v1->stream.next_out += v3;
            v1->stream.next_in += v3;
            v1->stream.total_out += v3;
            iRead += v3;
        } else {
            // !FAKE: provenance; neutral stand-ins for minizip's uTotalOutBefore, uTotalOutAfter, uOutThis; the PDB records only bufBefore
            uLong v5, v6;
            const Bytef *bufBefore;
            uLong v7;
            int flush = Z_SYNC_FLUSH;
            v5 = v1->stream.total_out;
            bufBefore = v1->stream.next_out;
            err = inflate(&v1->stream, flush);
            v6 = v1->stream.total_out;
            v7 = v6 - v5;
            v1->crc32 = crc32(v1->crc32, bufBefore, (uInt)v7);
            v1->rest_read_uncompressed -= v7;
            iRead += (uInt)(v6 - v5);
            if (err == Z_STREAM_END)
                return (iRead == 0) ? UNZ_EOF : iRead;
            if (err != Z_OK)
                break;
        }
    }
    if (err == Z_OK)
        return iRead;
    return err;
}

// FUNCTION: USA 0x00038FE0
// PROTOTYPE: PREVIEW 0x004276D7 identical
// NAME: proto-pdb:default.pdb
int unzCloseCurrentFile(unzFile file)
{
    // !FAKE: provenance; neutral stand-ins for minizip's err, s and pfile_in_zip_read_info; the PDB records no local
    int v2 = UNZ_OK;
    unz_s* v0;
    file_in_zip_read_info_s* v1;
    if (file == NULL)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    v1 = v0->pfile_in_zip_read;
    if (v1 == NULL)
        return UNZ_PARAMERROR;
    if (v1->rest_read_uncompressed == 0) {
        if (v1->crc32 != v1->crc32_wait)
            v2 = UNZ_CRCERROR;
    }
    TRYFREE(v1->read_buffer);
    v1->read_buffer = NULL;
    if (v1->stream_initialised)
        inflateEnd(&v1->stream);
    v1->stream_initialised = 0;
    TRYFREE(v1);
    v0->pfile_in_zip_read = NULL;
    return v2;
}

// FUNCTION: USA 0x0003903E
// PROTOTYPE: PREVIEW 0x00427735 identical
// NAME: proto-pdb:default.pdb
int unzClose(unzFile file)
{
    // !FAKE: provenance; neutral stand-in for minizip's s; the PDB records no local
    unz_s* v0;
    if (file == NULL)
        return UNZ_PARAMERROR;
    v0 = (unz_s*)file;
    if (v0->pfile_in_zip_read != NULL)
        unzCloseCurrentFile(file);
    fclose(v0->file);
    TRYFREE(v0);
    return UNZ_OK;
}

#define UNZ_INTERNALERROR (-104)
#define MAX_WBITS       15
void *BeepZLIB_Alloc(int bytes, const char *file, int line); // NAME: proto-pdb:default.pdb
int inflateInit2_(z_stream *z, int w, const char *version, int stream_size); // NAME: proto-pdb:default.pdb

// FUNCTION: USA 0x0003906C
// NAME: proto-pdb:default.pdb
int unzOpenCurrentFile(unzFile file)
{
    int err = UNZ_OK;
    // !FAKE: provenance; neutral stand-ins for minizip's Store, s and pfile_in_zip_read_info; the PDB records no local
    int v0;
    uInt iSizeVar;
    unz_s* v1;
    file_in_zip_read_info_s* v2;
    uLong offset_local_extrafield;
    uInt size_local_extrafield;

    if (file == NULL)
        return UNZ_PARAMERROR;
    v1 = (unz_s*)file;
    if (!v1->current_file_ok)
        return UNZ_PARAMERROR;

    if (v1->pfile_in_zip_read != NULL)
        unzCloseCurrentFile(file);

    if (unzlocal_CheckCurrentFileCoherencyHeader(v1, &iSizeVar, &offset_local_extrafield, &size_local_extrafield) != UNZ_OK)
        return UNZ_BADZIPFILE;

    // !FAKE: retail string literal; __FILE__/__LINE__ text; minizip's ALLOC passes the original build's __FILE__/__LINE__, ours differs
    v2 = (file_in_zip_read_info_s*)BeepZLIB_Alloc(sizeof(file_in_zip_read_info_s), "zlib\\unzip.c", 920);
    if (v2 == NULL)
        return UNZ_INTERNALERROR;

    // !FAKE: retail string literal; __FILE__/__LINE__ text; minizip's ALLOC passes the original build's __FILE__/__LINE__, ours differs
    v2->read_buffer = (char*)BeepZLIB_Alloc(UNZ_BUFSIZE, "zlib\\unzip.c", 924);
    v2->offset_local_extrafield = offset_local_extrafield;
    v2->size_local_extrafield = size_local_extrafield;
    v2->pos_local_extrafield = 0;

    if (v2->read_buffer == NULL)
    {
        TRYFREE(v2);
        return UNZ_INTERNALERROR;
    }

    v2->stream_initialised = 0;

    if ((v1->cur_file_info.compression_method != 0) && (v1->cur_file_info.compression_method != Z_DEFLATED))
        err = UNZ_BADZIPFILE;
    v0 = v1->cur_file_info.compression_method == 0;

    v2->crc32_wait = v1->cur_file_info.crc;
    v2->crc32 = 0;
    v2->compression_method = v1->cur_file_info.compression_method;
    v2->file = v1->file;
    v2->byte_before_the_zipfile = v1->byte_before_the_zipfile;

    v2->stream.total_out = 0;

    if (!v0)
    {
        v2->stream.zalloc = (alloc_func)0;
        v2->stream.zfree = (free_func)0;
        v2->stream.opaque = (voidpf)0;

        // !FAKE: retail string literal; zlib.h version text; inflateInit2's macro passes the original build's ZLIB_VERSION "1.1.3"
        // Stands in for: err = inflateInit2(&v2->stream, -MAX_WBITS); no inflateInit2 in the PDB (zlib.h macro)
        err = inflateInit2_(&v2->stream, -MAX_WBITS, "1.1.3", sizeof(z_stream));
        if (err == Z_OK)
            v2->stream_initialised = 1;
    }
    v2->rest_read_compressed = v1->cur_file_info.compressed_size;
    v2->rest_read_uncompressed = v1->cur_file_info.uncompressed_size;

    v2->pos_in_zipfile = v1->cur_file_info_internal.offset_curfile + SIZEZIPLOCALHEADER + iSizeVar;

    v2->stream.avail_in = (uInt)0;

    v1->pfile_in_zip_read = v2;
    return UNZ_OK;
}
