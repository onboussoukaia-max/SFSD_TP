#ifndef headfunctions_h
#define headfunctions_h 
#include "HeadAbstractMachine.h"
//--------------------------------------------Subscribers stucture ------------------------------------------------//
#define MaxName 30
#define MaxAddress 50
typedef struct Subscriber {
    char name[MaxName]; //subscriber name
    char address[MaxAddress]; //subscriber address
    char phoneNum[11]; //subscriber phone number
    int balance; // credit
    char del; //deleted flag (0 = active, 1 = deleted)
} Subscriber;

//functions headers
int LoadSubscriber(Subscriber *sub , char *rec);
int UnloadSubscriber(Subscriber *sub , char *rec);
void generateSubscriber(Subscriber *sub);
#endif