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
