#ifndef headam_h
#define headam_h 
#include <stdio.h>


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
