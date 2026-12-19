#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "HeadAbstractMachine.h"
//********************************************************************************************************************************* */
//---------------------------- LOVnS abstract machine ------------------------------------------------//

//Opens a LOVnS file (mode E if it exists, mode N if it does not exist)
 //returns in *F a pointer to a newly allocated variable of type LOVnS
void LOVnS_open(LOVnS **F, char *fname, char mode){
    // allocate memory for the LOVnS structure
    *F = (LOVnS *)malloc(sizeof(LOVnS));

    // check if memory allocation was successful
    if (*F == NULL) {
        fprintf(stderr, "LOVnS_open: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    // initialize the read and write counters
    (*F)->NumRead = 0;
    (*F)->NumWrite = 0;
     
    if(mode == 'E' || mode == 'e') {
        //opening an existing LOVnS file...
        (*F)->f = fopen(fname, "rb+"); //puts the file cursor at byte 0
        if((*F)->f == NULL) {
            perror("LOVnS_open");
            exit(EXIT_FAILURE);
        }
        //loading header part in main memory (in (*F)->HEADER)
        fread(&((*F)->HEADER), sizeof(LOVnS_header), 1, (*F)->f);
    }
   else{
       //Creating a new LOVnS file...
       (*F)->f = fopen(fname, "wb+"); //puts the file cursor at byte 0
         if((*F)->f == NULL) {
              perror("LOVnS_open");
              exit(EXIT_FAILURE);
         }
      // initializing the header part in main memory (in (*F)->HEADER)
      (*F)->HEADER.head = 1;      // the first allocated empty block
      (*F)->HEADER.nbBlocks = 1;   // initially there is only one block
      (*F)->HEADER.nbRecords = 0; // initially there are no active records
      (*F)->HEADER.newblock = 2;   // the next allocated new block (in case the list of freed blocks is empty)
      (*F)->HEADER.delRecs = 0;     // initially there are no deleted records
      (*F)->HEADER.freeblock = -1; // initially the list of freed blocks is empty

      // writing the header
       fwrite(&((*F)->HEADER), sizeof(LOVnS_header), 1, (*F)->f);
   }
}
 
// Closes a LOVnS file:
// the header is first saved at the beginning of the file (offset 0) and the LOVnS variable is freed
void LOVnS_close(LOVnS *F){
    // saving header part in secondary memory (at the beginning of the stream F->f)
    fseek(F->f, 0L, SEEK_SET); //move file cursor back to the start of the file
    fwrite(&(F->HEADER), sizeof(LOVnS_header), 1, F->f); //overwrite the header in the file with the updated header in memory
    fclose(F->f); //close the file stream
    free(F);
}

// Read block number i into a buffer buf
void LOVnS_readBlock(LOVnS *F, long i, LOVnS_block *buf){
    fseek(F->f, sizeof(LOVnS_header) + (i-1)*sizeof(LOVnS_block), SEEK_SET); //move file cursor to the start of block i
    fread(buf, sizeof(LOVnS_block), 1, F->f); //Copy 1 block from disk into the RAM struct pointed to by buf
    F->NumRead++; //increment the read counter
}

//write the content of the buffer buf into block number i 
void LOVnS_writeBlock(LOVnS *F, long i, LOVnS_block *buf){
    fseek(F->f, sizeof(LOVnS_header) + (i-1)*sizeof(LOVnS_block), SEEK_SET); //move file cursor to the start of block i
    fwrite(buf, sizeof(LOVnS_block), 1, F->f); //Copy 1 block from RAM struct pointed to by buf into the disk
    F->NumWrite++; //increment the write counter
}

//update a field of the file header in RAM
void LOVnS_setHeader(LOVnS *F, char *hname, long val){
    if(strcmp(hname, "head") == 0) { F->HEADER.head = val; return; }
    if(strcmp(hname, "nbBlocks") == 0) { F->HEADER.nbBlocks = val; return; }
    if(strcmp(hname, "nbRecords") == 0) { F->HEADER.nbRecords = val; return; }
    if(strcmp(hname, "newblock") == 0) { F->HEADER.newblock = val; return; }
    if(strcmp(hname, "delRecs") == 0) { F->HEADER.delRecs = val; return; }
    if(strcmp(hname, "freeblock") == 0) { F->HEADER.freeblock = val; return; }
    fprintf(stderr, "LOVnS_setHeader: Unknown headerName: \"%s\"\n", hname);
}

//returns the value of a field of the file header in RAM
long LOVnS_getHeader( LOVnS *F, char *hname){
    if(strcmp(hname, "head") == 0) { return F->HEADER.head; }
    if(strcmp(hname, "nbBlocks") == 0) { return F->HEADER.nbBlocks; }
    if(strcmp(hname, "nbRecords") == 0) { return F->HEADER.nbRecords; }
    if(strcmp(hname, "newblock") == 0) { return F->HEADER.newblock; }
    if(strcmp(hname, "delRecs") == 0) { return F->HEADER.delRecs; }
    if(strcmp(hname, "freeblock") == 0) { return F->HEADER.freeblock; }
    fprintf(stderr, "LOVnS_getHeader: Unknown headerName: \"%s\"\n", hname);
    return -1; //return an invalid value to indicate an error
}

//allocates a new block in the LOVnS file and returns its block number and read it in the buffer buf
long LOVnS_allocBlock(LOVnS *F){
    long i;
    if(F->HEADER.freeblock != -1) {
        //there are free blocks available, allocate from the free list
        i = F->HEADER.freeblock;
        LOVnS_block buf;
        LOVnS_readBlock(F, i, &buf); //read the block to get the next free block
        F->HEADER.freeblock = buf.next; //update the freeblock pointer to the next free block
    } else {
        //no free blocks, allocate a new block at the end of the file
        i = F->HEADER.newblock;
        F->HEADER.newblock++; //increment the number of blocks in the header
    }
    F->HEADER.nbBlocks++; //a new active block is now in use 
    return i;
}
 //frees a block in the LOVnS file, adding it to the free list

void LOVnS_freeBlock(LOVnS *F, long i){
    LOVnS_block buf;
    buf.used = 0; //mark the block as unused
    buf.next = F->HEADER.freeblock; //point to the current head of the free list
    F->HEADER.freeblock = i; //update the head of the free list to this block
    LOVnS_writeBlock(F, i, &buf); //write the block to disk with the updated next pointer
    F->HEADER.nbBlocks--; //decrement the number of active blocks in the header
}

//resets the read and write counters to zero
void LOVnS_resetIO(LOVnS *F){
    F->NumRead = 0;
    F->NumWrite = 0;
}