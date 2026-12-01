#ifndef SDK_SDK_H
#define SDK_SDK_H

#include "common.h"

/* The Sony SDK calls the game's C makes (SIF DMA and RPC, the IOP heap and module loader, the
 * disc and stream reads, file I/O, the sound remote and the cache flush), with the types they
 * take. The SDK itself stays assembly; each prototype and type here is written from the game's
 * calls and the fields they use. */

/* A SIF DMA transfer to the IOP (sceSifDmaData): game_2FC0B0's sound loads and game_3D6B00's
 * stream sends fill one and pass it to sceSifSetDma. */
typedef struct SifDmaData {
    /* 0x00 */ u32 data;
    /* 0x04 */ u32 addr;
    /* 0x08 */ s32 size;
    /* 0x0C */ s32 mode;
} SifDmaData;

/* The disc read mode (sceCdRMode) game_3D6B00 passes to sceCdStStart. */
typedef struct CdReadMode {
    /* 0x00 */ u8 trycount;
    /* 0x01 */ u8 spindlctrl;
    /* 0x02 */ u8 datapattern;
    /* 0x03 */ u8 pad;
} CdReadMode;

/* The disc file record sceCdSearchFile fills (sceCdlFILE, 0x24 bytes; game_2AFC10 and the
 * stream file of game_3D6B00). */
typedef struct CdFile {
    /* 0x00 */ u32 lsn;
    /* 0x04 */ u32 size;
    /* 0x08 */ char name[16];
    /* 0x18 */ u8 date[8];
    /* 0x20 */ u32 flag;
} CdFile;

#ifdef __cplusplus
extern "C" {
#endif

/* SIF: RPC, DMA, the IOP heap and modules. */
s32 sceSifInitRpc(s32 mode);
s32 sceSifCheckStatRpc(void *client);
s32 sceSifCallRpc(void *client, u32 cmd, s32 mode, void *send, s32 sendSize, void *recv, s32 recvSize,
                  void *done, void *arg);
s32 sceSifSetDma(SifDmaData *data, s32 count);
s32 sceSifDmaStat(s32 id);
s32 SifInitIopHeap(void);
void *SifAllocIopHeap(s32 size);
s32 SifIopReboot(const char *image);
s32 SifIopSync(void);
void SifLoadFileExit(void);
int SifLoadModule(const char *path, int arglen, const char *args);

/* The disc: game_2AFC10 passes its loader as sceCdRead's mode (the loader's first bytes, 0, 1
 * and 0, are a CdReadMode). */
s32 sceCdInit(s32 mode);
s32 sceCdMmode(s32 media);
s32 sceCdDiskReady(s32 mode);
s32 sceCdSearchFile(CdFile *file, const char *name);
s32 sceCdRead(u32 lsn, u32 sectors, void *buf, void *mode);
s32 sceCdSync(s32 mode);
s32 sceCdGetError(void);
s32 sceCdStInit(u32 bufmax, u32 bankmax, u32 buffer);
s32 sceCdStStart(u32 lsn, CdReadMode *mode);
s32 sceCdStRead(u32 sectors, void *buffer, u32 mode, u32 *error);
s32 sceCdStStop(void);

/* Host and disc file I/O. */
s32 fioOpen(const char *name, s32 mode);
s32 fioClose(s32 fd);
s32 fioRead(s32 fd, void *buffer, s32 size);
s32 fioLseek(s32 fd, s32 offset, s32 whence);
s32 fioIoctl(s32 fd, s32 request, void *arg);
void fioExit(void);

/* The IOP sound library's remote call. */
s32 sceSdRemote(s32 arg, s32 command, ...);

/* The EE kernel. */
void FlushCache(s32 mode);

#ifdef __cplusplus
}
#endif

#endif
