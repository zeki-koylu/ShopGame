#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int itemID;
    char itemName[10];
    int marketAverage;
}item;
typedef struct {
    int money;
    int amountOfWatches;
    int amountOfPokeCard;
    int amountOfSwords;
}player;

item A = {1,"Watch",100};
item B = {2,"Poke Card",300};
item C = {3, "Sword", 200};

int dayOpener(int dayNo) {
    printf("\nDay %d\n",dayNo);
}
int dayCloser(int dayNo) {
    printf("\nDay %d ends.\n",dayNo);
    dayNo += 1;
}

int randomRange(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int sellerOffers(int playersOffer) {
    int itemID;
    char itemName[10];
    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;

    itemID = randomRange(1, 3);

    switch (itemID) {
        case 1:
            marketAverage = A.marketAverage;
            strcpy(itemName, A.itemName);
            break;
        case 2:
            marketAverage = B.marketAverage;
            strcpy(itemName, B.itemName);
            break;
        case 3:
            marketAverage = C.marketAverage;
            strcpy(itemName, C.itemName);
            break;
    }

    printf("\nItem: %s\n",itemName);
    printf("I want %d USD for that.\n", marketAverage);
    return marketAverage;
}

int customerOffers(int playersOffer) {
    int itemID;
    char itemName[10];
    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;

    itemID = randomRange(1, 3);

    switch (itemID) {
        case 1:
            marketAverage = A.marketAverage;
            strcpy(itemName, A.itemName);
            break;
        case 2:
            marketAverage = B.marketAverage;
            strcpy(itemName, B.itemName);
            break;
        case 3:
            marketAverage = C.marketAverage;
            strcpy(itemName, C.itemName);
            break;
    }

    printf("\nItem: %s\n",itemName);
    printf("I can pay %d USD for that.\n", marketAverage);
    return marketAverage;
}

int negotiation(int upPriceRange, int lowPriceRange, int upClosePriceRange, int lowClosePriceRange, bool isSeller, int money, int marketAverage) {

    char playersChoice;
    int playersOffer;

    do {
        printf("Decision(Deal[D], Negotiation[N] or No Offer[R]:\n");
        scanf(" %c", &playersChoice);
        playersChoice = toupper(playersChoice);

        if (playersChoice == 'D') {
            printf("GOOD");

            if (isSeller == true) {
                money -= marketAverage;
            }else {
                money += marketAverage;
            }

            return money;
        }else if (playersChoice == 'R') {
            printf("BAD");
            return money;
        }else if (playersChoice == 'N') {
            printf("What is ur offer?\n");
            scanf(" %d", &playersOffer);

            if (playersOffer <= upClosePriceRange && playersOffer >= lowClosePriceRange) {
                printf("DEAL");

                if (isSeller == true) {
                    money -= playersOffer;
                }else {
                    money += playersOffer;
                }

                return money;
            }else if (playersOffer <= upPriceRange && playersOffer >= lowPriceRange) {
                int counterOffer = isSeller ? playersOffer + 10 : playersOffer - 10;
                printf("IDK, MAYBE %d? [Y/N]", counterOffer);
                scanf(" %c", &playersChoice);
                playersChoice = toupper(playersChoice);
                switch (playersChoice) {
                    case 'Y':
                        printf("GOOD");

                        if (isSeller == true) {
                            money -= counterOffer;
                        }else {
                            money += counterOffer;
                        }

                        return money;
                    case 'N':
                        printf("BAD");
                        return money;
                    default:
                        printf("INVALID \n");
                        break;
                }

            }else{
                printf("NO DEAL");
                return money;
            }
        }else {
            printf("INVALID\n");
        }
    }while (1);
}

int main(void) {
    srand(time(NULL));

    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;
    int dayNo = 1;
    int day[10];
    int money = 200;

    dayOpener(dayNo);

    bool isSeller;
    player beginning = {200,0,0,0};

    int noOfSellers = randomRange(1, 3);
    int noOfCustomers = randomRange(1, 3);

    for (int sellerno = 1; sellerno <= noOfSellers; sellerno++) {
        printf("\n\n\nSeller No: %d\n", sellerno);
        printf("Money: %d\n", money);
        isSeller = true;

        marketAverage = sellerOffers(100);
        upClosePriceRange  = marketAverage + (marketAverage * 20 / 100);
        lowClosePriceRange = marketAverage - (marketAverage * 20 / 100);
        upPriceRange       = marketAverage + (marketAverage * 35 / 100);
        lowPriceRange      = marketAverage - (marketAverage * 35 / 100);

        money = negotiation(upPriceRange, lowPriceRange, upClosePriceRange, lowClosePriceRange, isSeller, money, marketAverage);
    }
    isSeller = false;

    for (int customerNo = 1; customerNo <= noOfCustomers; customerNo++) {
        printf("\n\n\nCustomer No: %d\n", customerNo);
        printf("Money: %d\n", money);

        marketAverage = customerOffers(100);
        upClosePriceRange  = marketAverage + (marketAverage * 20 / 100);
        lowClosePriceRange = marketAverage - (marketAverage * 20 / 100);
        upPriceRange       = marketAverage + (marketAverage * 35 / 100);
        lowPriceRange      = marketAverage - (marketAverage * 35 / 100);

        money = negotiation(upPriceRange, lowPriceRange, upClosePriceRange, lowClosePriceRange, isSeller, money, marketAverage);
    }
    dayCloser(dayNo);

    return 0;
}