#ifndef headfunctions_h
#define headfunctions_h 
#include "HeadAbstractMachine.h"
#include <stdint.h>
#include <stdbool.h>
//--------------------------------------------Subscribers stucture ------------------------------------------------//
#define MaxName 30
#define MaxAddress 50
typedef struct Subscriber {
    char name[MaxName]; //subscriber name
    char address[MaxAddress]; //subscriber address
    char phoneNum[11]; //subscriber phone number
    int balance; // credit
    char del; //deleted flag 
} Subscriber;
//=================================================================================
//===============================subscribers indexes structures====================================================
//1 entry per block (largest key,block @)
typedef struct {
    char max_phoneNum[11]; //largest phoneNum in the block
    long blk;             // block number in the LOVnS file
} Idx1_entry;

//dynamic sparse (clustered) index table in RAM
typedef struct {
    Idx1_entry *tab; // dynamic array 
    int nbEntries;   // current number of entries (same as number of blocks)
    int capacity;    // current allocated size of tab
} Idx1_num;

//helper functions for dynamic Idx1_num
void initIdx1_num(Idx1_num *idx);
void growIdx1(Idx1_num *idx);
void freeIdx1_num(Idx1_num *idx);
//==================================================================================


//functions headers
int LoadSubscriber(Subscriber *sub , char *rec);
int UnloadSubscriber(Subscriber *sub , char *rec);
void generateSubscriber(Subscriber *sub);
bool phoneExists(Subscriber tab[], int count, char *phoneNum);
void quickSort(Subscriber tab[], int left, int right);
void bulkLoadSubscribers(char *filename, int N, Idx1_num *idx);
void displayFile(char *filename);
#endif
//--------------------------------------------connexions stucture ------------------------------------------------//
#ifndef CONNECTIONS_H
#define CONNECTIONS_H

typedef struct {
    int64_t timestamp;       /* time of the connection (e.g. Unix time)   */
    char    phoneNum[11];    /* 10 digits + '\0'                          */
    float   x, y;            /* position of the device                    */
    int32_t stID;            /* identifier of the station                 */
} Connection;

#define CONN_RECSZ 30        /* 8 + 10 + 4 + 4 + 4 bytes on disk          */
#define CONN_BF    ((TnOF_BSIZE - 4) / CONN_RECSZ)   /* 16 records / block */

typedef struct {
    TnOF *data;              /* Connections.dat */
    BPT  *idx;               /* Idx4_num.dat    */
} ConnFile;

/* mode 'N' creates both files, 'E' opens existing ones */
void    Conn_open(ConnFile **C, char *dataName, char *idxName, char mode);
void    Conn_close(ConnFile *C);

BPT_RID Conn_insert(ConnFile *C, const Connection *rec);
/* indexed search : all records of a phone number (returns how many, <= max) */
int     Conn_searchByPhone(ConnFile *C, const char *phone, Connection *out, int max);
/* sequential search (no index), used to compare the number of disk accesses */
int     Conn_seqSearch(ConnFile *C, const char *phone, Connection *out, int max);
/* deletes the record (phone, timestamp); returns 1 if it existed.
 * The last record of the file fills the hole and its RID is updated in the index. */
int     Conn_delete(ConnFile *C, const char *phone, int64_t timestamp);
/* rebuilds Idx4_num by scanning Connections.dat */
void    Conn_rebuildIndex(ConnFile *C, char *idxName);

void    Conn_print(const Connection *r);
void    Conn_resetIO(ConnFile *C);

#endif