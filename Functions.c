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
// Generates N unique subscribers, sorts them in RAM, and bulk load into  LOVnS file with a bulk loading factor =75%
void bulkLoadSubscribers(char *filename, int N)
{
    LOVnS *F;
    LOVnS_block buf;
    Subscriber *tab;
    char rec_str[LOVnS_MaxTab]; //record in string format
    int limit = (int)(LOVnS_MaxTab * 0.75); // 384 bytes (75% of 512)
    int k, j, rec_len;
    long currBlk, nextBlk;

    // create an empty file if N <= 0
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

    //open a new LOVnS file and pack records into blocks filled up to 75%
    LOVnS_open(&F, filename, 'N');

    currBlk = LOVnS_getHeader(F, "head"); // block 1 is already allocated by LOVnS_open
    buf.used = 0;
    buf.next = -1;

    for (k = 0; k < N; k++) {
        rec_len = LoadSubscriber(&tab[k], rec_str);

        //if adding this record passes 75%, save the current block and open a new one
        if (buf.used + rec_len > limit && buf.used > 0) {
            nextBlk = LOVnS_allocBlock(F);
            buf.next = nextBlk;                  // link current block to the next block
            LOVnS_writeBlock(F, currBlk, &buf);  // flush current block to disk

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

    //write the very last block (it is still sitting in RAM)
    buf.next = -1;
    LOVnS_writeBlock(F, currBlk, &buf);

    // Update the file header
    LOVnS_setHeader(F, "nbRecords", N);
    LOVnS_setHeader(F, "delRecs", 0);

    //close the file and throw away the temporary RAM bucket
    LOVnS_close(F);
    free(tab);
}

//****************************************************************************************** */
//***************************************************************************************** */
// Displays the file header, every block, and all subscribers inside a LOVnS file
void displayFile(char *filename)
{
    LOVnS *F;
    LOVnS_block buf;
    Subscriber sub;
    long currBlk;
    int pos, rec_len;

    LOVnS_open(&F, filename, 'E'); // open existing file

    // 1. Print file header info
    printf("\n==================== FILE HEADER ====================\n");
    printf("Head block      : %ld\n", LOVnS_getHeader(F, "head"));
    printf("Number of blocks: %ld\n", LOVnS_getHeader(F, "nbBlocks"));
    printf("Active records  : %ld\n", LOVnS_getHeader(F, "nbRecords"));
    printf("Deleted records : %ld\n", LOVnS_getHeader(F, "delRecs"));
    printf("Next new block  : %ld\n", LOVnS_getHeader(F, "newblock"));
    printf("Free blocks head: %ld\n", LOVnS_getHeader(F, "freeblock"));
    printf("=====================================================\n");

    // 2. Walk through the linked list of blocks
    currBlk = LOVnS_getHeader(F, "head");

    while (currBlk != -1) {
        LOVnS_readBlock(F, currBlk, &buf);

        printf("\n--- Block %ld (used: %d / %d bytes | next: %ld) ---\n",
               currBlk, buf.used, LOVnS_MaxTab, buf.next);

        if (buf.used == 0) {
            printf("  (empty block)\n");
        }

        // Unpack records one by one inside buf.tab
        pos = 0;
        while (pos < buf.used) {
            rec_len = UnloadSubscriber(&sub, &buf.tab[pos]);

            // Safety check so a corrupted record doesn't cause an infinite loop
            if (rec_len <= 0) {
                printf("  [Error: invalid record length at byte %d]\n", pos);
                break;
            }

            printf("  [del=%d] %s | %4d DA | %-20s | %s\n",
                   sub.del, sub.phoneNum, sub.balance, sub.name, sub.address);

            pos += rec_len; // jump to the start of the next record
        }

        currBlk = buf.next; // move to the next block in the chain
    }

    printf("\nTotal disk reads: %ld\n", F->NumRead);
    LOVnS_close(F);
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



