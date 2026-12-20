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
 