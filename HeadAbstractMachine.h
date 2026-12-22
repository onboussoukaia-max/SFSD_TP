#ifndef headam_h
#define headam_h 
#include <stdio.h>
#include <stdint.h>

//---------------------------- LOVnS abstract machine ------------------------------------------------//
//********************************************************************************************************************************* */
#define LOVnS_MaxTab 512    //capacity of the table inside each block
typedef struct LOVnS_blk {
    char tab[LOVnS_MaxTab];  
    int  used;  //number of bytes used in the block
    long next;  //next block address
}LOVnS_block;
   
   //File header structure
   typedef struct LOVnS_file_header {
       long head;  //address of the first block
       long nbBlocks;         //number of blocks
       long nbRecords;      //number of records (active subscriber records)
       long newblock;     //number of the physical block to be allocated 
       long delRecs;     //number of deleted recs
       long freeblock;  //the head of the free blocks list 
   } LOVnS_header;

   //File type definition
   typedef struct LOVnS_file {
        FILE *f; //file pointer
        LOVnS_header HEADER; //file header
        long NumRead; //counter of read operations (disk reads)
        long NumWrite; //counter of write operations (disk writes)
   }LOVnS;

   //functions headers
   // function headers
void LOVnS_open(LOVnS **F,char *fname, char mode);
void LOVnS_close(LOVnS *F);
void LOVnS_readBlock(LOVnS *F, long i, LOVnS_block *buf);
void LOVnS_writeBlock(LOVnS *F, long i, LOVnS_block *buf);
void LOVnS_setHeader(LOVnS *F,  char *hname, long val);
long LOVnS_getHeader(LOVnS *F,  char *hname);
long LOVnS_allocBlock(LOVnS *F);
void LOVnS_freeBlock(LOVnS *F, long i);
void LOVnS_resetIO(LOVnS *F);
   

#endif
//-----------------------------------------------------------------------------------------------------//
//***************************************B+ tree Abstract Machine *********************************** */
//-----------------------------------------------------------------------------------------------------//
#ifndef BPLUSTREE_H
#define BPLUSTREE_H

#ifndef BPT_ORDER
#define BPT_ORDER 16
#endif
#define BPT_BLOCK_SIZE 512
#define BPT_PH         10          /* phoneNum size (bytes, no '\0')   */
#define BPT_NIL        (-1)

/* identifier of a record of Connections.dat */
typedef struct { int32_t blockNum; int32_t offset; } BPT_RID;

/* raw block as stored on disk (exactly 512 bytes) */
typedef struct {
    int32_t type;                  /* 0 internal, 1 leaf, 2 list, 3 free  */
    int32_t aux;                   /* node: number of keys; free: next    */
    unsigned char body[BPT_BLOCK_SIZE - 8];
} BPT_block;

/* header, saved at the beginning of the file */
typedef struct {
    int32_t root;                  /* RootBlockID  (-1 if the tree is empty) */
    int32_t firstLeaf;             /* FirstLeafBlockID                       */
    int32_t nbBlocks;              /* blocks currently in use                */
    int32_t newblock;              /* next never-used block number           */
    int32_t freeblock;             /* head of the list of freed blocks       */
    int32_t freeElem;              /* head of the list of freed list slots   */
    int32_t curListBlock;          /* list block currently being filled      */
    int32_t curListNext;           /* next unused slot in that block         */
} BPT_header;

typedef struct {
    FILE *f;
    BPT_header HEADER;
    long NumRead, NumWrite;        /* disk access counters */
} BPT;

/* ------------------------- abstract machine -------------------------- */
void BPT_open(BPT **F, char *fname, char mode);   /* 'E' existing, else new */
void BPT_close(BPT *F);
void BPT_readBlock(BPT *F, long i, BPT_block *buf);
void BPT_writeBlock(BPT *F, long i, BPT_block *buf);
void BPT_setHeader(BPT *F, char *hname, long val);
long BPT_getHeader(BPT *F, char *hname);
long BPT_allocBlock(BPT *F);
void BPT_freeBlock(BPT *F, long i);
void BPT_resetIO(BPT *F);

/* --------------------------- index operations ------------------------ */
/* phone: string of at most 10 chars (padded / truncated to 10 bytes)      */
int  BPT_search(BPT *F, const char *phone, BPT_RID *out, int max); /* #RIDs found */
void BPT_insert(BPT *F, const char *phone, BPT_RID rid);
int  BPT_delete(BPT *F, const char *phone, BPT_RID rid);           /* 1 if removed */
int  BPT_updateRID(BPT *F, const char *phone, BPT_RID oldRid, BPT_RID newRid);
void BPT_range(BPT *F, const char *lo, const char *hi,
               void (*visit)(const char *phone, BPT_RID rid));
void BPT_dump(BPT *F);

#endif
//-----------------------------------------------------------------------------------------------------//
//***************************************tnof Abstract Machine *********************************** */
//-----------------------------------------------------------------------------------------------------//

#ifndef TNOF_H
#define TNOF_H

#define TnOF_BSIZE 512
typedef struct {
    int32_t nb;                                /* records stored in the block */
    unsigned char tab[TnOF_BSIZE - 4];         /* record area                 */
} TnOF_block;

typedef struct {
    long nbBlocks;                             /* number of blocks (= last block number) */
    long nbRecords;                            /* number of records                     */
} TnOF_header;

typedef struct {
    FILE *f;
    TnOF_header HEADER;
    long NumRead, NumWrite;
} TnOF;

void TnOF_open(TnOF **F, char *fname, char mode);   /* 'E' existing, else new */
void TnOF_close(TnOF *F);
void TnOF_readBlock(TnOF *F, long i, TnOF_block *buf);
void TnOF_writeBlock(TnOF *F, long i, TnOF_block *buf);
void TnOF_setHeader(TnOF *F, char *hname, long val);
long TnOF_getHeader(TnOF *F, char *hname);
long TnOF_allocBlock(TnOF *F);                      /* appends a block at the end */
void TnOF_resetIO(TnOF *F);

#endif



















