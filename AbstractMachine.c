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

