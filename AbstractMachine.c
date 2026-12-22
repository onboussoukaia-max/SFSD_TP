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

//********************************************************************************************************************************* */
//---------------------------- B+tree abstract machine ------------------------------------------------//


#define NIL        BPT_NIL
#define PH         BPT_PH
#define ORDER      BPT_ORDER
#define BSZ        BPT_BLOCK_SIZE
#define BODY_SZ    (BPT_BLOCK_SIZE - 8)

#define INT_MAXK   (ORDER - 1)               /* 15 keys max (internal)   */
#define LEAF_MAXE  ORDER                     /* 16 entries max (leaf)    */
#define INT_MINK   ((ORDER + 1) / 2 - 1)     /* 7                        */
#define LEAF_MINE  (LEAF_MAXE / 2)           /* 8                        */

#define T_INT  0
#define T_LEAF 1
#define T_LIST 2
#define T_FREE 3

#define SLOT_SZ    12                        /* RID(8) + NextListID(4)   */
#define LIST_SLOTS (BODY_SZ / SLOT_SZ)       /* 42                       */
#define LID_SHIFT  64                        /* ListID = block*64 + slot */

_Static_assert(ORDER >= 4, "BPT_ORDER must be >= 4");
_Static_assert(sizeof(BPT_block) == BPT_BLOCK_SIZE, "block must be 512 bytes");
_Static_assert(4 + LEAF_MAXE * (PH + 8) <= BODY_SZ, "leaf node exceeds block");
_Static_assert(4 + INT_MAXK * (PH + 4) <= BODY_SZ, "internal node exceeds block");

/* In-memory node (one extra slot lets a node overflow just before a split) */
typedef struct {
    int     isLeaf;
    int32_t n;
    int32_t nextLeaf;
    char    keys[ORDER + 1][PH];
    int32_t head[ORDER + 1];        /* leaf: HeadListID */
    int32_t tail[ORDER + 1];        /* leaf: TailListID */
    int32_t child[ORDER + 2];       /* internal: n+1 child block numbers */
} Node;

#define MINN(nd)   ((nd)->isLeaf ? LEAF_MINE : INT_MINK)
#define KCMP(a, b) memcmp((a), (b), PH)
#define KCPY(d, s) memcpy((d), (s), PH)

/* ********************************************************************** */
/*                        BPT abstract machine                            */
/* ********************************************************************** */

/* Opens a BPT file (mode 'E' if it exists, otherwise a new one is created) */
void BPT_open(BPT **F, char *fname, char mode) {
    *F = (BPT *)malloc(sizeof(BPT));
    if (*F == NULL) {
        fprintf(stderr, "BPT_open: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    (*F)->NumRead = 0;
    (*F)->NumWrite = 0;

    if (mode == 'E' || mode == 'e') {
        (*F)->f = fopen(fname, "rb+");
        if ((*F)->f == NULL) { perror("BPT_open"); exit(EXIT_FAILURE); }
        if (fread(&((*F)->HEADER), sizeof(BPT_header), 1, (*F)->f) != 1) {
            fprintf(stderr, "BPT_open: cannot read header\n");
            exit(EXIT_FAILURE);
        }
    } else {
        (*F)->f = fopen(fname, "wb+");
        if ((*F)->f == NULL) { perror("BPT_open"); exit(EXIT_FAILURE); }
        (*F)->HEADER.root = NIL;           /* empty tree */
        (*F)->HEADER.firstLeaf = NIL;
        (*F)->HEADER.nbBlocks = 0;
        (*F)->HEADER.newblock = 1;         /* blocks are numbered from 1 */
        (*F)->HEADER.freeblock = NIL;
        (*F)->HEADER.freeElem = NIL;
        (*F)->HEADER.curListBlock = NIL;
        (*F)->HEADER.curListNext = 0;
        fwrite(&((*F)->HEADER), sizeof(BPT_header), 1, (*F)->f);
    }
}

/* Saves the header at the beginning of the file, closes it, frees F */
void BPT_close(BPT *F) {
    fseek(F->f, 0L, SEEK_SET);
    fwrite(&(F->HEADER), sizeof(BPT_header), 1, F->f);
    fclose(F->f);
    free(F);
}

/* Reads block number i into buf */
void BPT_readBlock(BPT *F, long i, BPT_block *buf) {
    fseek(F->f, sizeof(BPT_header) + (i - 1) * sizeof(BPT_block), SEEK_SET);
    if (fread(buf, sizeof(BPT_block), 1, F->f) != 1) {
        fprintf(stderr, "BPT_readBlock: cannot read block %ld\n", i);
        exit(EXIT_FAILURE);
    }
    F->NumRead++;
}

/* Writes buf into block number i */
void BPT_writeBlock(BPT *F, long i, BPT_block *buf) {
    fseek(F->f, sizeof(BPT_header) + (i - 1) * sizeof(BPT_block), SEEK_SET);
    fwrite(buf, sizeof(BPT_block), 1, F->f);
    F->NumWrite++;
}

/* Updates a field of the header (in RAM) */
void BPT_setHeader(BPT *F, char *hname, long val) {
    if (strcmp(hname, "root") == 0)         { F->HEADER.root = (int32_t)val; return; }
    if (strcmp(hname, "firstLeaf") == 0)    { F->HEADER.firstLeaf = (int32_t)val; return; }
    if (strcmp(hname, "nbBlocks") == 0)     { F->HEADER.nbBlocks = (int32_t)val; return; }
    if (strcmp(hname, "newblock") == 0)     { F->HEADER.newblock = (int32_t)val; return; }
    if (strcmp(hname, "freeblock") == 0)    { F->HEADER.freeblock = (int32_t)val; return; }
    if (strcmp(hname, "freeElem") == 0)     { F->HEADER.freeElem = (int32_t)val; return; }
    if (strcmp(hname, "curListBlock") == 0) { F->HEADER.curListBlock = (int32_t)val; return; }
    if (strcmp(hname, "curListNext") == 0)  { F->HEADER.curListNext = (int32_t)val; return; }
    fprintf(stderr, "BPT_setHeader: Unknown headerName: \"%s\"\n", hname);
}

/* Returns a field of the header (from RAM) */
long BPT_getHeader(BPT *F, char *hname) {
    if (strcmp(hname, "root") == 0)         return F->HEADER.root;
    if (strcmp(hname, "firstLeaf") == 0)    return F->HEADER.firstLeaf;
    if (strcmp(hname, "nbBlocks") == 0)     return F->HEADER.nbBlocks;
    if (strcmp(hname, "newblock") == 0)     return F->HEADER.newblock;
    if (strcmp(hname, "freeblock") == 0)    return F->HEADER.freeblock;
    if (strcmp(hname, "freeElem") == 0)     return F->HEADER.freeElem;
    if (strcmp(hname, "curListBlock") == 0) return F->HEADER.curListBlock;
    if (strcmp(hname, "curListNext") == 0)  return F->HEADER.curListNext;
    fprintf(stderr, "BPT_getHeader: Unknown headerName: \"%s\"\n", hname);
    return -1;
}

/* Allocates a block (reuses a freed one if any) and returns its number */
long BPT_allocBlock(BPT *F) {
    long i;
    if (F->HEADER.freeblock != NIL) {
        BPT_block buf;
        i = F->HEADER.freeblock;
        BPT_readBlock(F, i, &buf);
        F->HEADER.freeblock = buf.aux;          /* next free block */
    } else {
        i = F->HEADER.newblock;
        F->HEADER.newblock++;
    }
    F->HEADER.nbBlocks++;
    return i;
}

/* Frees block i: it is added to the list of freed blocks */
void BPT_freeBlock(BPT *F, long i) {
    BPT_block buf;
    memset(&buf, 0, sizeof buf);
    buf.type = T_FREE;
    buf.aux = F->HEADER.freeblock;
    F->HEADER.freeblock = (int32_t)i;
    BPT_writeBlock(F, i, &buf);
    F->HEADER.nbBlocks--;
}

void BPT_resetIO(BPT *F) { F->NumRead = 0; F->NumWrite = 0; }

/* ********************************************************************** */
/*                 node <-> block conversion (512 bytes)                  */
/* ********************************************************************** */
/* internal : [P0][K1][P1] ... [Kn][Pn]               (<= 214 bytes)
 * leaf     : [NextLeaf] n x [phoneNum|Head|Tail]     (<= 292 bytes)       */
static void packNode(const Node *nd, BPT_block *blk) {
    unsigned char *p = blk->body;
    memset(blk, 0, sizeof *blk);
    blk->type = nd->isLeaf ? T_LEAF : T_INT;
    blk->aux = nd->n;
    if (nd->isLeaf) {
        memcpy(p, &nd->nextLeaf, 4); p += 4;
        for (int i = 0; i < nd->n; i++) {
            memcpy(p, nd->keys[i], PH); p += PH;
            memcpy(p, &nd->head[i], 4); p += 4;
            memcpy(p, &nd->tail[i], 4); p += 4;
        }
    } else {
        memcpy(p, &nd->child[0], 4); p += 4;
        for (int i = 0; i < nd->n; i++) {
            memcpy(p, nd->keys[i], PH);      p += PH;
            memcpy(p, &nd->child[i + 1], 4); p += 4;
        }
    }
}
static void unpackNode(Node *nd, const BPT_block *blk) {
    const unsigned char *p = blk->body;
    memset(nd, 0, sizeof *nd);
    nd->isLeaf = (blk->type == T_LEAF);
    nd->n = blk->aux;
    if (nd->isLeaf) {
        memcpy(&nd->nextLeaf, p, 4); p += 4;
        for (int i = 0; i < nd->n; i++) {
            memcpy(nd->keys[i], p, PH); p += PH;
            memcpy(&nd->head[i], p, 4); p += 4;
            memcpy(&nd->tail[i], p, 4); p += 4;
        }
    } else {
        memcpy(&nd->child[0], p, 4); p += 4;
        for (int i = 0; i < nd->n; i++) {
            memcpy(nd->keys[i], p, PH);      p += PH;
            memcpy(&nd->child[i + 1], p, 4); p += 4;
        }
    }
}
static void readNode(BPT *F, int32_t b, Node *nd) {
    BPT_block blk; BPT_readBlock(F, b, &blk); unpackNode(nd, &blk);
}
static void writeNode(BPT *F, int32_t b, const Node *nd) {
    BPT_block blk; packNode(nd, &blk); BPT_writeBlock(F, b, &blk);
}

/* ********************************************************************** */
/*                     linked lists of RIDs (12 bytes)                    */
/* ********************************************************************** */
static void readElem(BPT *F, int32_t id, BPT_RID *rid, int32_t *next) {
    BPT_block blk;
    BPT_readBlock(F, id / LID_SHIFT, &blk);
    const unsigned char *p = blk.body + (id % LID_SHIFT) * SLOT_SZ;
    memcpy(rid, p, 8); memcpy(next, p + 8, 4);
}
static void writeElem(BPT *F, int32_t id, BPT_RID rid, int32_t next) {
    BPT_block blk;
    BPT_readBlock(F, id / LID_SHIFT, &blk);
    unsigned char *p = blk.body + (id % LID_SHIFT) * SLOT_SZ;
    memcpy(p, &rid, 8); memcpy(p + 8, &next, 4);
    BPT_writeBlock(F, id / LID_SHIFT, &blk);
}
static int32_t allocElem(BPT *F) {
    if (F->HEADER.freeElem != NIL) {                 /* reuse a freed slot */
        BPT_RID r; int32_t nx, id = F->HEADER.freeElem;
        readElem(F, id, &r, &nx);
        F->HEADER.freeElem = nx;
        return id;
    }
    if (F->HEADER.curListBlock == NIL || F->HEADER.curListNext >= LIST_SLOTS) {
        BPT_block blk;
        memset(&blk, 0, sizeof blk);
        blk.type = T_LIST;
        F->HEADER.curListBlock = (int32_t)BPT_allocBlock(F);
        F->HEADER.curListNext = 0;
        BPT_writeBlock(F, F->HEADER.curListBlock, &blk);
    }
    return F->HEADER.curListBlock * LID_SHIFT + F->HEADER.curListNext++;
}
static void freeElem(BPT *F, int32_t id) {
    BPT_RID z = { 0, 0 };
    writeElem(F, id, z, F->HEADER.freeElem);
    F->HEADER.freeElem = id;
}
/* appends at the END of the list; Head / Tail updated when necessary */
static void listAppend(BPT *F, int32_t *head, int32_t *tail, BPT_RID rid) {
    int32_t id = allocElem(F);
    writeElem(F, id, rid, NIL);
    if (*head == NIL) { *head = *tail = id; }
    else {
        BPT_RID r; int32_t nx;
        readElem(F, *tail, &r, &nx);
        writeElem(F, *tail, r, id);
        *tail = id;
    }
}
/* removes one RID from the list; returns 1 if found */
static int listRemove(BPT *F, int32_t *head, int32_t *tail, BPT_RID rid) {
    int32_t prev = NIL, cur = *head;
    while (cur != NIL) {
        BPT_RID r; int32_t nx;
        readElem(F, cur, &r, &nx);
        if (r.blockNum == rid.blockNum && r.offset == rid.offset) {
            if (prev == NIL) *head = nx;
            else { BPT_RID pr; int32_t pn; readElem(F, prev, &pr, &pn); writeElem(F, prev, pr, nx); }
            if (cur == *tail) *tail = prev;
            freeElem(F, cur);
            return 1;
        }
        prev = cur; cur = nx;
    }
    return 0;
}

/* ********************************************************************** */
/*                               search                                   */
/* ********************************************************************** */
static void normKey(char out[PH], const char *s) {     /* pad / truncate to 10 */
    size_t l = strlen(s);
    memset(out, 0, PH); memcpy(out, s, l < PH ? l : PH);
}
static int childIndex(const Node *nd, const char *key) {
    int i = 0;
    while (i < nd->n && KCMP(key, nd->keys[i]) >= 0) i++;
    return i;
}
static int leafPos(const Node *nd, const char *key) {            /* lower bound */
    int i = 0;
    while (i < nd->n && KCMP(nd->keys[i], key) < 0) i++;
    return i;
}
static int32_t findLeaf(BPT *F, const char *key, Node *leaf) {
    int32_t b = F->HEADER.root;
    if (b == NIL) return NIL;
    readNode(F, b, leaf);
    while (!leaf->isLeaf) { b = leaf->child[childIndex(leaf, key)]; readNode(F, b, leaf); }
    return b;
}

/* Fills out[] with up to max RIDs of the phone number; returns their count */
int BPT_search(BPT *F, const char *phone, BPT_RID *out, int max) {
    char key[PH]; Node lf; int cnt = 0;
    normKey(key, phone);
    if (findLeaf(F, key, &lf) == NIL) return 0;
    int p = leafPos(&lf, key);
    if (p >= lf.n || KCMP(lf.keys[p], key) != 0) return 0;
    for (int32_t c = lf.head[p]; c != NIL && cnt < max; ) {
        BPT_RID r; int32_t nx; readElem(F, c, &r, &nx);
        out[cnt++] = r; c = nx;
    }
    return cnt;
}

/* Range search lo <= phoneNum <= hi through the chained leaves */
void BPT_range(BPT *F, const char *lo_, const char *hi_,
               void (*visit)(const char *phone, BPT_RID rid)) {
    char lo[PH], hi[PH]; Node lf;
    normKey(lo, lo_); normKey(hi, hi_);
    if (findLeaf(F, lo, &lf) == NIL) return;
    for (;;) {
        for (int i = leafPos(&lf, lo); i < lf.n; i++) {
            if (KCMP(lf.keys[i], hi) > 0) return;
            char ph[PH + 1]; memcpy(ph, lf.keys[i], PH); ph[PH] = 0;
            for (int32_t c = lf.head[i]; c != NIL; ) {
                BPT_RID r; int32_t nx; readElem(F, c, &r, &nx);
                visit(ph, r); c = nx;
            }
        }
        if (lf.nextLeaf == NIL) return;
        readNode(F, lf.nextLeaf, &lf);
        memset(lo, 0, PH);
    }
}

/* ********************************************************************** */
/*                              insertion                                 */
/* ********************************************************************** */
typedef struct { int split; char key[PH]; int32_t right; } Split;

static void insRec(BPT *F, int32_t b, const char *key, BPT_RID rid, Split *s) {
    Node nd; readNode(F, b, &nd);
    s->split = 0;

    if (nd.isLeaf) {
        int pos = leafPos(&nd, key);
        if (pos < nd.n && KCMP(nd.keys[pos], key) == 0) {        /* Case 1: exists */
            listAppend(F, &nd.head[pos], &nd.tail[pos], rid);
            writeNode(F, b, &nd);
            return;
        }
        for (int j = nd.n; j > pos; j--) {                       /* Case 2: new key */
            KCPY(nd.keys[j], nd.keys[j - 1]);
            nd.head[j] = nd.head[j - 1]; nd.tail[j] = nd.tail[j - 1];
        }
        KCPY(nd.keys[pos], key);
        nd.head[pos] = nd.tail[pos] = NIL;
        listAppend(F, &nd.head[pos], &nd.tail[pos], rid);
        nd.n++;
        if (nd.n <= LEAF_MAXE) { writeNode(F, b, &nd); return; }

        Node r; memset(&r, 0, sizeof r);                         /* leaf split */
        int keep = (nd.n + 1) / 2;
        r.isLeaf = 1; r.n = nd.n - keep;
        for (int j = 0; j < r.n; j++) {
            KCPY(r.keys[j], nd.keys[keep + j]);
            r.head[j] = nd.head[keep + j]; r.tail[j] = nd.tail[keep + j];
        }
        nd.n = keep;
        int32_t rb = (int32_t)BPT_allocBlock(F);
        r.nextLeaf = nd.nextLeaf; nd.nextLeaf = rb;
        writeNode(F, b, &nd); writeNode(F, rb, &r);
        s->split = 1; KCPY(s->key, r.keys[0]); s->right = rb;
        return;
    }

    int i = childIndex(&nd, key);                                /* internal node */
    Split cs;
    insRec(F, nd.child[i], key, rid, &cs);
    if (!cs.split) return;

    for (int j = nd.n; j > i; j--) KCPY(nd.keys[j], nd.keys[j - 1]);
    for (int j = nd.n + 1; j > i + 1; j--) nd.child[j] = nd.child[j - 1];
    KCPY(nd.keys[i], cs.key); nd.child[i + 1] = cs.right;
    nd.n++;
    if (nd.n <= INT_MAXK) { writeNode(F, b, &nd); return; }

    Node r; memset(&r, 0, sizeof r);                             /* internal split */
    int mid = nd.n / 2;
    r.isLeaf = 0; r.n = nd.n - mid - 1;
    for (int j = 0; j < r.n; j++) KCPY(r.keys[j], nd.keys[mid + 1 + j]);
    for (int j = 0; j <= r.n; j++) r.child[j] = nd.child[mid + 1 + j];
    KCPY(s->key, nd.keys[mid]);                                  /* middle key goes up */
    nd.n = mid;
    int32_t rb = (int32_t)BPT_allocBlock(F);
    writeNode(F, b, &nd); writeNode(F, rb, &r);
    s->split = 1; s->right = rb;
}

/* Inserts the pair (phone, rid) in the index */
void BPT_insert(BPT *F, const char *phone, BPT_RID rid) {
    char key[PH]; normKey(key, phone);
    if (F->HEADER.root == NIL) {                     /* first key: root = leaf */
        Node nd; memset(&nd, 0, sizeof nd);
        int32_t b = (int32_t)BPT_allocBlock(F);
        nd.isLeaf = 1; nd.n = 1; nd.nextLeaf = NIL;
        KCPY(nd.keys[0], key); nd.head[0] = nd.tail[0] = NIL;
        listAppend(F, &nd.head[0], &nd.tail[0], rid);
        writeNode(F, b, &nd);
        F->HEADER.root = F->HEADER.firstLeaf = b;
    } else {
        Split s;
        insRec(F, F->HEADER.root, key, rid, &s);
        if (s.split) {                               /* root split: new root */
            Node nr; memset(&nr, 0, sizeof nr);
            int32_t nb = (int32_t)BPT_allocBlock(F);
            nr.isLeaf = 0; nr.n = 1; nr.nextLeaf = NIL;
            KCPY(nr.keys[0], s.key);
            nr.child[0] = F->HEADER.root; nr.child[1] = s.right;
            writeNode(F, nb, &nr);
            F->HEADER.root = nb;
        }
    }
}

/* ********************************************************************** */
/*                               deletion                                 */
/* ********************************************************************** */
/* merges child li+1 of p into child li (separator p->keys[li]) */
static void mergeChildren(BPT *F, Node *p, int li) {
    Node a, b;
    int32_t ab = p->child[li], bb = p->child[li + 1];
    readNode(F, ab, &a); readNode(F, bb, &b);
    if (a.isLeaf) {
        for (int j = 0; j < b.n; j++) {
            KCPY(a.keys[a.n + j], b.keys[j]);
            a.head[a.n + j] = b.head[j]; a.tail[a.n + j] = b.tail[j];
        }
        a.n += b.n; a.nextLeaf = b.nextLeaf;
    } else {
        KCPY(a.keys[a.n], p->keys[li]);
        for (int j = 0; j < b.n; j++) KCPY(a.keys[a.n + 1 + j], b.keys[j]);
        for (int j = 0; j <= b.n; j++) a.child[a.n + 1 + j] = b.child[j];
        a.n += b.n + 1;
    }
    writeNode(F, ab, &a);
    BPT_freeBlock(F, bb);
    for (int j = li; j < p->n - 1; j++) KCPY(p->keys[j], p->keys[j + 1]);
    for (int j = li + 1; j < p->n; j++) p->child[j] = p->child[j + 1];
    p->n--;
}

/* child i of p is underfull: redistribution from a sibling, else merging */
static void fixChild(BPT *F, Node *p, int i) {
    Node c, sib;
    int32_t cb = p->child[i];
    readNode(F, cb, &c);

    if (i > 0) {                                     /* borrow from left sibling */
        int32_t lb = p->child[i - 1];
        readNode(F, lb, &sib);
        if (sib.n > MINN(&sib)) {
            if (c.isLeaf) {
                for (int j = c.n; j > 0; j--) {
                    KCPY(c.keys[j], c.keys[j - 1]);
                    c.head[j] = c.head[j - 1]; c.tail[j] = c.tail[j - 1];
                }
                KCPY(c.keys[0], sib.keys[sib.n - 1]);
                c.head[0] = sib.head[sib.n - 1]; c.tail[0] = sib.tail[sib.n - 1];
                sib.n--; c.n++;
                KCPY(p->keys[i - 1], c.keys[0]);
            } else {
                for (int j = c.n; j > 0; j--) KCPY(c.keys[j], c.keys[j - 1]);
                for (int j = c.n + 1; j > 0; j--) c.child[j] = c.child[j - 1];
                KCPY(c.keys[0], p->keys[i - 1]);
                c.child[0] = sib.child[sib.n];
                KCPY(p->keys[i - 1], sib.keys[sib.n - 1]);
                sib.n--; c.n++;
            }
            writeNode(F, lb, &sib); writeNode(F, cb, &c);
            return;
        }
    }
    if (i < p->n) {                                  /* borrow from right sibling */
        int32_t rb = p->child[i + 1];
        readNode(F, rb, &sib);
        if (sib.n > MINN(&sib)) {
            if (c.isLeaf) {
                KCPY(c.keys[c.n], sib.keys[0]);
                c.head[c.n] = sib.head[0]; c.tail[c.n] = sib.tail[0];
                c.n++;
                for (int j = 0; j < sib.n - 1; j++) {
                    KCPY(sib.keys[j], sib.keys[j + 1]);
                    sib.head[j] = sib.head[j + 1]; sib.tail[j] = sib.tail[j + 1];
                }
                sib.n--;
                KCPY(p->keys[i], sib.keys[0]);
            } else {
                KCPY(c.keys[c.n], p->keys[i]);
                c.child[c.n + 1] = sib.child[0];
                c.n++;
                KCPY(p->keys[i], sib.keys[0]);
                for (int j = 0; j < sib.n - 1; j++) KCPY(sib.keys[j], sib.keys[j + 1]);
                for (int j = 0; j < sib.n; j++) sib.child[j] = sib.child[j + 1];
                sib.n--;
            }
            writeNode(F, rb, &sib); writeNode(F, cb, &c);
            return;
        }
    }
    if (i > 0) mergeChildren(F, p, i - 1);           /* merge with left sibling  */
    else       mergeChildren(F, p, i);               /* merge with right sibling */
}

/* returns 1 if node b is underfull afterwards; *found = 1 if the RID was removed */
static int delRec(BPT *F, int32_t b, const char *key, BPT_RID rid, int *found) {
    Node nd; readNode(F, b, &nd);
    *found = 0;
    if (nd.isLeaf) {
        int pos = leafPos(&nd, key);
        if (pos >= nd.n || KCMP(nd.keys[pos], key) != 0) return 0;
        if (!listRemove(F, &nd.head[pos], &nd.tail[pos], rid)) return 0;
        *found = 1;
        if (nd.head[pos] == NIL) {                   /* list empty: remove the key */
            for (int j = pos; j < nd.n - 1; j++) {
                KCPY(nd.keys[j], nd.keys[j + 1]);
                nd.head[j] = nd.head[j + 1]; nd.tail[j] = nd.tail[j + 1];
            }
            nd.n--;
        }
        writeNode(F, b, &nd);
        return nd.n < MINN(&nd);
    }
    int i = childIndex(&nd, key);
    int under = delRec(F, nd.child[i], key, rid, found);
    if (!*found) return 0;
    if (under) { fixChild(F, &nd, i); writeNode(F, b, &nd); }
    return nd.n < MINN(&nd);
}

/* Removes (phone, rid) from the index; returns 1 if it existed */
int BPT_delete(BPT *F, const char *phone, BPT_RID rid) {
    int found = 0; char key[PH]; normKey(key, phone);
    if (F->HEADER.root == NIL) return 0;
    delRec(F, F->HEADER.root, key, rid, &found);
    if (found) {
        Node r; readNode(F, F->HEADER.root, &r);
        if (r.n == 0) {                              /* root became empty */
            int32_t old = F->HEADER.root;
            if (r.isLeaf) F->HEADER.root = F->HEADER.firstLeaf = NIL;
            else          F->HEADER.root = r.child[0];   /* tree gets shorter */
            BPT_freeBlock(F, old);
        }
    }
    return found;
}

/* A record moved in Connections.dat: replaces its old RID by the new one */
int BPT_updateRID(BPT *F, const char *phone, BPT_RID oldRid, BPT_RID newRid) {
    char key[PH]; Node lf; normKey(key, phone);
    if (findLeaf(F, key, &lf) == NIL) return 0;
    int p = leafPos(&lf, key);
    if (p >= lf.n || KCMP(lf.keys[p], key) != 0) return 0;
    for (int32_t c = lf.head[p]; c != NIL; ) {
        BPT_RID r; int32_t nx; readElem(F, c, &r, &nx);
        if (r.blockNum == oldRid.blockNum && r.offset == oldRid.offset) {
            writeElem(F, c, newRid, nx);
            return 1;
        }
        c = nx;
    }
    return 0;
}

/* ********************************************************************** */
/*                                debug                                   */
/* ********************************************************************** */
static void dumpRec(BPT *F, int32_t b, int depth) {
    Node nd; readNode(F, b, &nd);
    printf("%*s[blk %d %s n=%d] ", depth * 4, "", b, nd.isLeaf ? "leaf" : "int ", nd.n);
    for (int i = 0; i < nd.n; i++) printf("%.10s ", nd.keys[i]);
    printf("\n");
    if (!nd.isLeaf) for (int i = 0; i <= nd.n; i++) dumpRec(F, nd.child[i], depth + 1);
}
void BPT_dump(BPT *F) {
    printf("root=%d firstLeaf=%d nbBlocks=%d\n",
           F->HEADER.root, F->HEADER.firstLeaf, F->HEADER.nbBlocks);
    if (F->HEADER.root != NIL) dumpRec(F, F->HEADER.root, 0);
}
//********************************************************************************************************************************* */
//---------------------------- Tnof abstract machine ------------------------------------------------//


void TnOF_open(TnOF **F, char *fname, char mode) {
    *F = (TnOF *)malloc(sizeof(TnOF));
    if (*F == NULL) { fprintf(stderr, "TnOF_open: Memory allocation failed\n"); exit(EXIT_FAILURE); }
    (*F)->NumRead = 0; (*F)->NumWrite = 0;

    if (mode == 'E' || mode == 'e') {
        (*F)->f = fopen(fname, "rb+");
        if ((*F)->f == NULL) { perror("TnOF_open"); exit(EXIT_FAILURE); }
        if (fread(&((*F)->HEADER), sizeof(TnOF_header), 1, (*F)->f) != 1) {
            fprintf(stderr, "TnOF_open: cannot read header\n"); exit(EXIT_FAILURE);
        }
    } else {
        (*F)->f = fopen(fname, "wb+");
        if ((*F)->f == NULL) { perror("TnOF_open"); exit(EXIT_FAILURE); }
        (*F)->HEADER.nbBlocks = 0;
        (*F)->HEADER.nbRecords = 0;
        fwrite(&((*F)->HEADER), sizeof(TnOF_header), 1, (*F)->f);
    }
}

void TnOF_close(TnOF *F) {
    fseek(F->f, 0L, SEEK_SET);
    fwrite(&(F->HEADER), sizeof(TnOF_header), 1, F->f);
    fclose(F->f);
    free(F);
}

void TnOF_readBlock(TnOF *F, long i, TnOF_block *buf) {
    fseek(F->f, sizeof(TnOF_header) + (i - 1) * sizeof(TnOF_block), SEEK_SET);
    if (fread(buf, sizeof(TnOF_block), 1, F->f) != 1) {
        fprintf(stderr, "TnOF_readBlock: cannot read block %ld\n", i); exit(EXIT_FAILURE);
    }
    F->NumRead++;
}

void TnOF_writeBlock(TnOF *F, long i, TnOF_block *buf) {
    fseek(F->f, sizeof(TnOF_header) + (i - 1) * sizeof(TnOF_block), SEEK_SET);
    fwrite(buf, sizeof(TnOF_block), 1, F->f);
    F->NumWrite++;
}

void TnOF_setHeader(TnOF *F, char *hname, long val) {
    if (strcmp(hname, "nbBlocks") == 0)  { F->HEADER.nbBlocks = val; return; }
    if (strcmp(hname, "nbRecords") == 0) { F->HEADER.nbRecords = val; return; }
    fprintf(stderr, "TnOF_setHeader: Unknown headerName: \"%s\"\n", hname);
}

long TnOF_getHeader(TnOF *F, char *hname) {
    if (strcmp(hname, "nbBlocks") == 0)  return F->HEADER.nbBlocks;
    if (strcmp(hname, "nbRecords") == 0) return F->HEADER.nbRecords;
    fprintf(stderr, "TnOF_getHeader: Unknown headerName: \"%s\"\n", hname);
    return -1;
}

/* a new block is always added at the end of the file */
long TnOF_allocBlock(TnOF *F) { return ++F->HEADER.nbBlocks; }

void TnOF_resetIO(TnOF *F) { F->NumRead = 0; F->NumWrite = 0; }
