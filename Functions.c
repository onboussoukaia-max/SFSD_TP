#include <stdio.h>
#include "HeadFunctions.h"
#include <string.h>
#include <stdlib.h>
//********************************************************************************************************************************* */
//----------------------------- Subscribers funcions -------------------------------------------------

//converts a subscriber record into a string record and returns its length 

int LoadSubscriber(Subscriber *sub , char *rec){
    char temp[256];
    int reclen = 0;
    sprintf(temp,"%d|%s|%d|%s|%s|",sub->del,sub->phoneNum,sub->balance,sub->name,sub->address); // sprintf prints into temp instead of screen
    reclen = strlen(temp)+3;  // 3 additional bytes for the length of the rec
    sprintf(rec,"%03d%s",reclen,temp); // force length on 3 digits and add it to the start of the rec
    return reclen;
}

//********************************************************************************************************************************* */

//converts a string record into a subscriber record and returns its length
int UnloadSubscriber(Subscriber *sub , char *rec){
    char len[4];
    char bal[20];
    int reclen;
    int i, j;

    // read the 3 digits length 
   len[0] = rec[0];
   len[1] = rec[1];
   len[2] = rec[2];
   len[3] = '\0';
   reclen = atoi(len);  //convert string to int

   //read the del flag and convert it to int using ASCII value of '0' (which is 48). This way, '0' becomes 0 and '1' becomes 1.

   sub->del = rec[3] - '0';

   i = 5; // phoneNum always starts at index 5
   j = 0;

 while (rec[i] != '|') {  //read phoneNum until '|'
   sub->phoneNum[j] = rec[i];
   i++;
    j++;
}

sub->phoneNum[j] = '\0'; // adding null terminator
i++; // skip  '|'
//read balance until '|' then convert string to int
j = 0;
while (rec[i] != '|') {
   bal[j] = rec[i];
   i++;
   j++;

}

bal[j] = '\0'; //neccessary so atoi doesn't crash
sub->balance = atoi(bal); // convert string to int
i++; // skip  '|'

//Read name until '|'
j = 0;
while (rec[i] != '|') {
  sub->name[j] = rec[i];
  i++;
  j++;

}

sub->name[j] = '\0';

i++; // skip the '|'

//read address until '|'
j = 0;

while (rec[i] != '|') {

   sub->address[j] = rec[i];
    i++;
  j++;

}
sub->address[j] = '\0';
return reclen;

}
 //********************************************************************************************************************************* */
 
// Generates one random subscriber
void generateSubscriber(Subscriber *sub)
{
    char *first_names[] = {
        "Amine", "Yasmine", "Karim", "Lina", "Youssef",
        "Sara", "Mehdi", "Ines", "Rayan", "Meriem",
        "Walid", "Manel","Fateh", "Sofiane", "Nour", "Bilal",
        "Amina", "Tarek", "Chaima", "Adel", "Rania",
        "Hichem", "Imane", "Nabil", "Kenza", "Oussama","Sirine","Nibras",
        "Samir","Mohamed","Salim","Hiba","imed","Abdollah"
    };

    char *last_names[] = {
        "Benali", "Mansouri", "Boudiaf", "Khelifi", "Brahimi",
        "Ziani", "Hamidi", "Saadi", "Belkacem", "Rahmani",
        "Meziane", "Toumi", "Kaci", "Haddad", "Ferhat",
        "Cherif", "Bensaid","Kadri","Mokrani", "Djebbar", "Ait Ali",
        "Zerrouki", "Bouzid", "Gacem", "Slimani", "Lounis","Larbi","Bensalem","Boudjemaa","Bensalah","Bouazza","Benkhelifa","Bensaoula"
        
    };

    char *streets[] = {
        "Rue Didouche", "Rue Ben Mhidi", "Hai El Yasmine",
        "Cite 1000 Logts", "Bd Amirouche", "Rue des Freres",
        "Cite des Oliviers", "Hai Es-Salam", "Rue de la Gare",
        "Cite El Amal", "Rue Pasteur", "Hai El Badr",
        "Avenue ALN", "Cite Universitaire", "Rue Hassiba"
    };

    char *cities[] = {
        "Algiers", "Oran", "Constantine", "Setif", "Blida",
        "Annaba", "Bejaia", "Tlemcen", "Batna", "Tizi Ouzou",
        "Tipaza", "Boumerdes", "Chlef", "Skikda", "Jijel",
        "Mostaganem", "Biskra", "Msila", "Medea", "Bouira","Djelfa","Tiaret","Laghouat","El Oued","Ghardaia","Ouargla","Tamanrasset","Illizi","Adrar"
        
    };

   sub->del = 0; //not deleted

    //randomize a  phone number starting with 05 or 06 or 07 and followed by 8 random digits
    // since the random can't generate an 8 digits number directly, we will generate 2 four digits numbers and concatenate them 
    sprintf(sub->phoneNum,"0%d%04d%04d", 5 + rand() % 3, rand() % 10000, rand() % 10000); //5 + rand() % 3 gives 5 or 6 or 7 the algerian mobile prefixes

    //generating a random balance
    sub->balance = rand() % 5001; // the remainder is between 0 and 5000(included)

    //random full name (34 x 33 = 1122 combinations)
 sprintf(sub->name, "%s %s", first_names[rand() % 34], last_names[rand() % 33]);  // we divided by the number of elements to avoid getting out of bounds 

    //random full address (15 x 29 = 435 combinations)
      sprintf(sub->address, "%s, %s", streets[rand() % 15], cities[rand() % 29]);
}

//***************************************************************************** */
// a function the checks if a phone number is already generated and exists in the array of generated subscribers
bool phoneExists(Subscriber tab[], int count, char *phoneNum)
{
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(tab[i].phoneNum, phoneNum) == 0) {
            return true; // duplicate found
        }
    }

    return false; // unique, safe to use
}

//****************************************************************************************** */
//sorts tab of subscribers using recursive quick sort method in ascending order by phoneNum
void quickSort(Subscriber tab[], int left, int right)
{
    int i = left;
    int j = right;
    Subscriber pivot = tab[(left + right) / 2]; // pick the middle subscriber as pivot
    Subscriber temp;

    if (left >= right) {
        return; //sorted 
    }

    while (i <= j) {
        // increment i right until we find a phoneNum >= pivot
        while (strcmp(tab[i].phoneNum, pivot.phoneNum) < 0) {
            i++;
        }

        //decrement j until we find a phoneNum <= pivot
        while (strcmp(tab[j].phoneNum, pivot.phoneNum) > 0) {
            j--;
        }

        //swap subscribers and carry on
        if (i <= j) {
            temp = tab[i];
            tab[i] = tab[j];
            tab[j] = temp;
            i++;
            j--;
        }
    }

    // Sort the left nand the right halves
    if (left < j) {
        quickSort(tab, left, j);
    }
    if (i < right) {
        quickSort(tab, i, right);
    }
}

//***************************************************************************************** */
//***************************************************************************************** */
//generates N unique subscribers, sorts them in RAM, and bulk load into  LOVnS file with a bulk loading factor =75%
//also fills the primary sparse index Idx1_num at the same time
void bulkLoadSubscribers(char *filename, int N, Idx1_num *idx)
{
    LOVnS *F;
    LOVnS_block buf;
    Subscriber *tab;
    char rec_str[LOVnS_MaxTab]; //record in string format
    int limit = (int)(LOVnS_MaxTab * 0.75); // 384 bytes (75% of 512)
    int k, j, rec_len;
    long currBlk, nextBlk;

    idx->nbEntries = 0; // start with an empty index

    //create an empty file if N <= 0
    if (N <= 0) {
        LOVnS_open(&F, filename, 'N');
        buf.used = 0;
        buf.next = -1;
        LOVnS_writeBlock(F, LOVnS_getHeader(F, "head"), &buf);
        LOVnS_close(F);
        return;
    }

    //allocate the temporary array "tab" of subscribers in RAM
    tab = (Subscriber *)malloc(N * sizeof(Subscriber));
    if (tab == NULL) {
        printf("Error: memory allocation failed.\n");
        return;
    }

    //fill the tab with N unique random subscribers
    for (k = 0; k < N; k++) {
        do {
            generateSubscriber(&tab[k]);
        } while (phoneExists(tab, k, tab[k].phoneNum));
    }

    quickSort(tab, 0, N - 1); //sort it by phoneNum

    //Open a new LOVnS file and pack records into blocks filled up to 75%
    LOVnS_open(&F, filename, 'N');

    currBlk = LOVnS_getHeader(F, "head"); // block 1 is already allocated by LOVnS_open
    buf.used = 0;
    buf.next = -1;

    for (k = 0; k < N; k++) {
        rec_len = LoadSubscriber(&tab[k], rec_str);

        // If adding this record passes 75%, save the current block and open a new one
        if (buf.used + rec_len > limit && buf.used > 0) {
            //save the finished block in Idx1_num (tab[k - 1] is the largest key in it)
            strcpy(idx->tab[idx->nbEntries].max_phoneNum, tab[k - 1].phoneNum);
            idx->tab[idx->nbEntries].blk = currBlk;
            idx->nbEntries++;

            nextBlk = LOVnS_allocBlock(F);
            buf.next = nextBlk;                  //link current block to the next block
            LOVnS_writeBlock(F, currBlk, &buf);  //flush current block to disk

            currBlk = nextBlk;                   // move to the new block
            buf.used = 0;
            buf.next = -1;
        }
        //copy the record string byte by byte into buf.tab
        for (j = 0; j < rec_len; j++) {
            buf.tab[buf.used] = rec_str[j];
            buf.used++;
        }
    }
       //write the  last block (it is still sitting in RAM)
    buf.next = -1;
    LOVnS_writeBlock(F, currBlk, &buf);

    //save the last block in Idx1_num (the last record is the block is the largest key in the whole file)
    strcpy(idx->tab[idx->nbEntries].max_phoneNum, tab[N - 1].phoneNum);
    idx->tab[idx->nbEntries].blk = currBlk;
    idx->nbEntries++;

     //update the file header
    LOVnS_setHeader(F, "nbRecords", N);
    LOVnS_setHeader(F, "delRecs", 0);

       //display disk I/O cost
    printf("Bulk load I/O -> Reads: %ld | Writes: %ld\n", F->NumRead, F->NumWrite);

    // Close the file and free tab
    LOVnS_close(F);
    free(tab);
}







//************************************************************************************************** */
//----------------------------- connexions funcions -------------------------------------------------

#define MAXRID 4096     /* max records sharing one phone number handled at once */

/* ---------- fixed-length record <-> bytes (30 bytes, no padding) ---------- */
static void packRec(const Connection *r, unsigned char *p) {
    memcpy(p, &r->timestamp, 8); p += 8;
    memcpy(p, r->phoneNum, 10);  p += 10;
    memcpy(p, &r->x, 4);         p += 4;
    memcpy(p, &r->y, 4);         p += 4;
    memcpy(p, &r->stID, 4);
}
static void unpackRec(Connection *r, const unsigned char *p) {
    memcpy(&r->timestamp, p, 8); p += 8;
    memcpy(r->phoneNum, p, 10); r->phoneNum[10] = '\0'; p += 10;
    memcpy(&r->x, p, 4);         p += 4;
    memcpy(&r->y, p, 4);         p += 4;
    memcpy(&r->stID, p, 4);
}

/* ------------------------------ open / close ------------------------------ */
void Conn_open(ConnFile **C, char *dataName, char *idxName, char mode) {
    *C = (ConnFile *)malloc(sizeof(ConnFile));
    if (*C == NULL) { fprintf(stderr, "Conn_open: Memory allocation failed\n"); exit(EXIT_FAILURE); }
    TnOF_open(&(*C)->data, dataName, mode);
    BPT_open(&(*C)->idx, idxName, mode);
}
void Conn_close(ConnFile *C) {
    TnOF_close(C->data);
    BPT_close(C->idx);
    free(C);
}
void Conn_resetIO(ConnFile *C) { TnOF_resetIO(C->data); BPT_resetIO(C->idx); }

/* --------------------------------- insert --------------------------------- */
/* The record is appended in the last block (unordered file), then its RID
 * is added to the B+ Tree under its phone number. */
BPT_RID Conn_insert(ConnFile *C, const Connection *rec) {
    TnOF *F = C->data;
    TnOF_block b;
    long L = F->HEADER.nbBlocks;

    if (L == 0) {                                   /* empty file */
        L = TnOF_allocBlock(F);
        memset(&b, 0, sizeof b);
    } else {
        TnOF_readBlock(F, L, &b);
        if (b.nb >= CONN_BF) {                      /* last block is full */
            L = TnOF_allocBlock(F);
            memset(&b, 0, sizeof b);
        }
    }
    int pos = b.nb;
    packRec(rec, b.tab + pos * CONN_RECSZ);
    b.nb++;
    TnOF_writeBlock(F, L, &b);
    F->HEADER.nbRecords++;

    BPT_RID rid = { (int32_t)L, (int32_t)pos };
    BPT_insert(C->idx, rec->phoneNum, rid);
    return rid;
}

/* --------------------------- search with the index ------------------------- */
int Conn_searchByPhone(ConnFile *C, const char *phone, Connection *out, int max) {
    BPT_RID *rids = (BPT_RID *)malloc(MAXRID * sizeof(BPT_RID));
    int n = BPT_search(C->idx, phone, rids, MAXRID);
    if (n > max) n = max;
    for (int k = 0; k < n; k++) {
        TnOF_block b;
        TnOF_readBlock(C->data, rids[k].blockNum, &b);
        unpackRec(&out[k], b.tab + rids[k].offset * CONN_RECSZ);
    }
    free(rids);
    return n;
}

/* --------------------------------- delete ---------------------------------- */
int Conn_delete(ConnFile *C, const char *phone, int64_t timestamp) {
    TnOF *F = C->data;
    BPT_RID *rids = (BPT_RID *)malloc(MAXRID * sizeof(BPT_RID));
    int n = BPT_search(C->idx, phone, rids, MAXRID);
    TnOF_block b;
    int found = -1;

    /* 1. locate the record (phone, timestamp) among the RIDs of the phone */
    for (int k = 0; k < n && found < 0; k++) {
        Connection r;
        TnOF_readBlock(F, rids[k].blockNum, &b);
        unpackRec(&r, b.tab + rids[k].offset * CONN_RECSZ);
        if (r.timestamp == timestamp) found = k;
    }
    if (found < 0) { free(rids); return 0; }
    BPT_RID rid = rids[found];
    free(rids);

    /* 2. remove its RID from the index */
    BPT_delete(C->idx, phone, rid);

    /* 3. fill the hole with the LAST record of the file (file stays compact) */
    long L = F->HEADER.nbBlocks;
    TnOF_block bl, bh;
    TnOF_readBlock(F, L, &bl);
    int lastPos = bl.nb - 1;

    if (!(rid.blockNum == L && rid.offset == lastPos)) {
        Connection last;
        unpackRec(&last, bl.tab + lastPos * CONN_RECSZ);
        if (rid.blockNum == L) {                       /* hole in the last block */
            memcpy(bl.tab + rid.offset * CONN_RECSZ, bl.tab + lastPos * CONN_RECSZ, CONN_RECSZ);
        } else {
            TnOF_readBlock(F, rid.blockNum, &bh);
            memcpy(bh.tab + rid.offset * CONN_RECSZ, bl.tab + lastPos * CONN_RECSZ, CONN_RECSZ);
            TnOF_writeBlock(F, rid.blockNum, &bh);
        }
        /* the moved record has a new RID: update the index */
        BPT_RID oldRid = { (int32_t)L, (int32_t)lastPos };
        BPT_updateRID(C->idx, last.phoneNum, oldRid, rid);
    }
    bl.nb--;
    if (bl.nb == 0) F->HEADER.nbBlocks--;              /* last block disappears */
    else            TnOF_writeBlock(F, L, &bl);
    F->HEADER.nbRecords--;
    return 1;
}

//********************************************************************************************************************************* */
//----------------------------- Stations functions (TOF file on top of TnOF) ----------------------------------

/* ---------- fixed-length record <-> bytes (20 bytes) ---------- */
static void packStation(const Station *s, unsigned char *p) {
    memcpy(p, &s->stID, 4);           p += 4;
    memcpy(p, &s->x, 4);              p += 4;
    memcpy(p, &s->y, 4);              p += 4;
    memcpy(p, &s->coverageRadius, 4); p += 4;
    memcpy(p, &s->maxcapacity, 4);
}
static void unpackStation(Station *s, const unsigned char *p) {
    memcpy(&s->stID, p, 4);           p += 4;
    memcpy(&s->x, p, 4);              p += 4;
    memcpy(&s->y, p, 4);              p += 4;
    memcpy(&s->coverageRadius, p, 4); p += 4;
    memcpy(&s->maxcapacity, p, 4);
}

/* ------------------------------ open / close ------------------------------ */
void Station_open(TnOF **F, char *fname, char mode) { TnOF_open(F, fname, mode); }
void Station_close(TnOF *F)                          { TnOF_close(F); }

/* ------------------------------ binary search ----------------------------- */
int Station_search(TnOF *F, int32_t stID, Station *out, long *recIdx) {
    long lo = 0, hi = F->HEADER.nbRecords - 1;
    long cur = -1;                                   /* block held in buf */
    TnOF_block b;
    while (lo <= hi) {
        long mid = (lo + hi) / 2;
        long blk = mid / STATION_BF + 1;
        int  pos = (int)(mid % STATION_BF);
        if (blk != cur) { TnOF_readBlock(F, blk, &b); cur = blk; }
        Station s;
        unpackStation(&s, b.tab + pos * STATION_RECSZ);
        if (s.stID == stID) {
            if (out) *out = s;
            if (recIdx) *recIdx = mid;
            return 1;
        }
        if (s.stID < stID) lo = mid + 1; else hi = mid - 1;
    }
    if (recIdx) *recIdx = lo;                        /* insertion rank */
    return 0;
}

/* -------------------------------- insertion ------------------------------- */
int Station_insert(TnOF *F, const Station *s) {
    long idx;
    if (Station_search(F, s->stID, NULL, &idx)) return 0;   /* stID already exists */

    long L = F->HEADER.nbBlocks;
    long blk = idx / STATION_BF + 1;
    int  start = (int)(idx % STATION_BF);
    Station carry = *s;

    /* shift the records of the blocks blk..L one position to the right:
     * the last record of a full block moves to the beginning of the next one */
    for (long j = blk; j <= L; j++) {
        TnOF_block b;
        TnOF_readBlock(F, j, &b);
        int full = (b.nb == STATION_BF);
        int cnt = b.nb;
        Station overflow;
        if (full) {
            unpackStation(&overflow, b.tab + (STATION_BF - 1) * STATION_RECSZ);
            cnt = STATION_BF - 1;                           /* last one is carried over */
        }
        memmove(b.tab + (start + 1) * STATION_RECSZ,
                b.tab + start * STATION_RECSZ,
                (size_t)(cnt - start) * STATION_RECSZ);
        packStation(&carry, b.tab + start * STATION_RECSZ);
        if (!full) {                                        /* room found: done */
            b.nb++;
            TnOF_writeBlock(F, j, &b);
            F->HEADER.nbRecords++;
            return 1;
        }
        TnOF_writeBlock(F, j, &b);
        carry = overflow;
        start = 0;
    }
    /* every block was full (or the file is empty): add a new block at the end */
    TnOF_block nb;
    memset(&nb, 0, sizeof nb);
    long nbk = TnOF_allocBlock(F);
    packStation(&carry, nb.tab);
    nb.nb = 1;
    TnOF_writeBlock(F, nbk, &nb);
    F->HEADER.nbRecords++;
    return 1;
}

/* -------------------------------- deletion -------------------------------- */
int Station_delete(TnOF *F, int32_t stID) {
    long idx;
    if (!Station_search(F, stID, NULL, &idx)) return 0;

    long L = F->HEADER.nbBlocks;
    long j = idx / STATION_BF + 1;
    int  start = (int)(idx % STATION_BF);
    TnOF_block b;
    TnOF_readBlock(F, j, &b);

    /* shift the following records one position to the left:
     * the first record of the next block fills the hole left at the end */
    for (;;) {
        memmove(b.tab + start * STATION_RECSZ,
                b.tab + (start + 1) * STATION_RECSZ,
                (size_t)(b.nb - start - 1) * STATION_RECSZ);
        if (j < L) {
            TnOF_block nxt;
            TnOF_readBlock(F, j + 1, &nxt);
            memcpy(b.tab + (b.nb - 1) * STATION_RECSZ, nxt.tab, STATION_RECSZ);
            TnOF_writeBlock(F, j, &b);
            b = nxt; j++; start = 0;
        } else {
            b.nb--;
            if (b.nb == 0) F->HEADER.nbBlocks--;            /* last block disappears */
            else           TnOF_writeBlock(F, j, &b);
            break;
        }
    }
    F->HEADER.nbRecords--;
    return 1;
}

void Station_print(const Station *s) {
    printf("stID=%d pos=(%d,%d) radius=%d maxcap=%d\n",
           s->stID, s->x, s->y, s->coverageRadius, s->maxcapacity);
}


