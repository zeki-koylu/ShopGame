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
    char rarity[10];
}item;
typedef struct {
    int money;
    int dayNo;
    int amountOfAc;
    int amountOfBc;
    int amountOfCc;
    int amountOfAu;
    int amountOfBu;
    int amountOfCu;
    int amountOfAr;
    int amountOfBr;
    int amountOfCr;
}player;

/* A = Watches
 * B = Poke Cards
 * C = Swords */

/*Common = %55
 *Uncommon = %35
 *Rare = %10 */

static item Ac = {1,"Watch",100,"COMMON"};
static item Bc = {2,"Poke Card",300, "COMMON"};
static item Cc = {3, "Sword", 200, "COMMON"};

static item Au = {4,"Watch",250,"UNCOMMON"};
static item Bu = {5,"Poke Card",750, "UNCOMMON"};
static item Cu = {6, "Sword", 450, "UNCOMMON"};

static item Ar = {7,"Watch",500,"RARE"};
static item Br = {8,"Poke Card",1250, "RARE"};
static item Cr = {9, "Sword", 1000, "RARE"};

int amountOfAc = 0, amountOfBc = 0, amountOfCc = 0;
int amountOfAu = 0, amountOfBu = 0, amountOfCu = 0;
int amountOfAr = 0, amountOfBr = 0, amountOfCr = 0;

void saveGame(const player *state) {
    FILE *f = fopen("save.dat","wb");
    if (f) {
        fwrite(state,sizeof(player),1,f);
        fclose(f);
        printf("Your game is successfully saved!\n");
    }
}
bool loadGame(player *state) {
    FILE *f = fopen("save.dat","rb");
    if (!f) {
        return false;
    }
    bool done = fread(state,sizeof(player),1,f) == 1;
    fclose(f);
    return done;
}

int dayOpener(int dayNo, player *state) {
    printf("\nDay %d\n",dayNo);
    if (dayNo != 1) {
        char saveChoice;

        printf("Do you want to save ur game?(Y/N)");
        scanf(" %c",&saveChoice);
        saveChoice = toupper(saveChoice);
        if (saveChoice == 'Y') {
            saveGame(state);
        }
    }
    return 1;
}
int dayCloser(int dayNo) {
    printf("\nDay %d ends.\n",dayNo);
    dayNo += 1;
    return 1;
}

int randomRange(int min, int max) {
    return rand() % (max - min + 1) + min;
}
int rarityBasedRoll() {
    int rarityBasedRoll = randomRange(1,100);
    int itemID;

    if (rarityBasedRoll <= 55) {
        itemID = randomRange(1,3);
    }else if(rarityBasedRoll <= 90) {
        itemID = randomRange(4,6);
    }else {
        itemID = randomRange(7,9);
    }
    return itemID;
}


int sellerOffers(int itemID) {
    char itemName[10];
    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;
    char rarity[10];
    char itemRarity[10];

    switch (itemID) {
        case 1:
            marketAverage = Ac.marketAverage;
            strcpy(itemName, Ac.itemName);
            strcpy(itemRarity, Ac.rarity);
            break;
        case 2:
            marketAverage = Bc.marketAverage;
            strcpy(itemName, Bc.itemName);
            strcpy(itemRarity, Bc.rarity);
            break;
        case 3:
            marketAverage = Cc.marketAverage;
            strcpy(itemName, Cc.itemName);
            strcpy(itemRarity, Cc.rarity);
            break;
        case 4:
            marketAverage = Au.marketAverage;
            strcpy(itemName, Au.itemName);
            strcpy(itemRarity, Au.rarity);
            break;
        case 5:
            marketAverage = Bu.marketAverage;
            strcpy(itemName, Bu.itemName);
            strcpy(itemRarity, Bu.rarity);
            break;
        case 6:
            marketAverage = Cu.marketAverage;
            strcpy(itemName, Cu.itemName);
            strcpy(itemRarity, Cu.rarity);
            break;
        case 7:
            marketAverage = Ar.marketAverage;
            strcpy(itemName, Ar.itemName);
            strcpy(itemRarity, Ar.rarity);
            break;
        case 8:
            marketAverage = Br.marketAverage;
            strcpy(itemName, Br.itemName);
            strcpy(itemRarity, Br.rarity);
            break;
        case 9:
            marketAverage = Cr.marketAverage;
            strcpy(itemName, Cr.itemName);
            strcpy(itemRarity, Cr.rarity);
            break;
    }

    printf("\nItem: %s\n",itemName);
    printf("It is a %s piece. \n",itemRarity);
    printf("I want %d USD for that.\n", marketAverage);
    return marketAverage;
}
int customerOffers(int itemID) {
    char itemName[10];
    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;
    char rarity[10];
    char itemRarity[10];

    switch (itemID) {
        case 1:
            marketAverage = Ac.marketAverage;
            strcpy(itemName, Ac.itemName);
            strcpy(itemRarity, Ac.rarity);
            break;
        case 2:
            marketAverage = Bc.marketAverage;
            strcpy(itemName, Bc.itemName);
            strcpy(itemRarity, Bc.rarity);
            break;
        case 3:
            marketAverage = Cc.marketAverage;
            strcpy(itemName, Cc.itemName);
            strcpy(itemRarity, Cc.rarity);
            break;
        case 4:
            marketAverage = Au.marketAverage;
            strcpy(itemName, Au.itemName);
            strcpy(itemRarity, Au.rarity);
            break;
        case 5:
            marketAverage = Bu.marketAverage;
            strcpy(itemName, Bu.itemName);
            strcpy(itemRarity, Bu.rarity);
            break;
        case 6:
            marketAverage = Cu.marketAverage;
            strcpy(itemName, Cu.itemName);
            strcpy(itemRarity, Cu.rarity);
            break;
        case 7:
            marketAverage = Ar.marketAverage;
            strcpy(itemName, Ar.itemName);
            strcpy(itemRarity, Ar.rarity);
            break;
        case 8:
            marketAverage = Br.marketAverage;
            strcpy(itemName, Br.itemName);
            strcpy(itemRarity, Br.rarity);
            break;
        case 9:
            marketAverage = Cr.marketAverage;
            strcpy(itemName, Cr.itemName);
            strcpy(itemRarity, Cr.rarity);
            break;
    }

    printf("\nItem: %s\n",itemName);
    printf("It is a %s piece. \n",itemRarity);
    printf("I can pay %d USD for that.\n", marketAverage);
    return marketAverage;
}

int negotiation(int upPriceRange, int lowPriceRange, int upClosePriceRange, int lowClosePriceRange, bool isSeller, int money, int marketAverage, int itemID) {

    char playersChoice;
    int playersOffer;

    do {
        printf("Decision(Deal[D], Negotiation[N] or No Offer[R]:\n");
        scanf(" %c", &playersChoice);
        playersChoice = toupper(playersChoice);

        if (playersChoice == 'D') {
            printf("GOOD\n");

            if (isSeller == true) {
                money -= marketAverage;

                switch (itemID) {
                    case 1:
                        amountOfAc += 1;
                        break;
                    case 2:
                        amountOfBc += 1;
                        break;
                    case 3:
                        amountOfCc += 1;
                        break;
                    case 4:
                        amountOfAu += 1;
                        break;
                    case 5:
                        amountOfBu += 1;
                        break;
                    case 6:
                        amountOfCu += 1;
                        break;
                    case 7:
                        amountOfAr += 1;
                        break;
                    case 8:
                        amountOfBr += 1;
                        break;
                    case 9:
                        amountOfCr += 1;
                        break;
                }
            }else{
                int currentItemAmount;
                switch (itemID) {
                    case 1:
                        currentItemAmount = amountOfAc;
                        break;
                    case 2:
                        currentItemAmount = amountOfBc;
                        break;
                    case 3:
                        currentItemAmount = amountOfCc;
                        break;
                    case 4:
                        currentItemAmount = amountOfAu;
                        break;
                    case 5:
                        currentItemAmount = amountOfBu;
                        break;
                    case 6:
                        currentItemAmount = amountOfCu;
                        break;
                    case 7:
                        currentItemAmount = amountOfAr;
                        break;
                    case 8:
                        currentItemAmount = amountOfBr;
                        break;
                    case 9:
                        currentItemAmount = amountOfCr;
                        break;
                }

                if (currentItemAmount == 0) {
                    printf("NO ITEM ON THE STOCK\n");
                }else{
                    money += marketAverage;
                    switch (itemID) {
                        case 1:
                            amountOfAc -= 1;
                            break;
                        case 2:
                            amountOfBc -= 1;
                            break;
                        case 3:
                            amountOfCc -= 1;
                            break;
                        case 4:
                            amountOfAu -= 1;
                            break;
                        case 5:
                            amountOfBu -= 1;
                            break;
                        case 6:
                            amountOfCu -= 1;
                            break;
                        case 7:
                            amountOfAr -= 1;
                            break;
                        case 8:
                            amountOfBr -= 1;
                            break;
                        case 9:
                            amountOfCr -= 1;
                            break;
                    }
                }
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

                    switch (itemID) {
                        case 1:
                            amountOfAc += 1;
                            break;
                        case 2:
                            amountOfBc += 1;
                            break;
                        case 3:
                            amountOfCc += 1;
                            break;
                        case 4:
                            amountOfAu += 1;
                            break;
                        case 5:
                            amountOfBu += 1;
                            break;
                        case 6:
                            amountOfCu += 1;
                            break;
                        case 7:
                            amountOfAr += 1;
                            break;
                        case 8:
                            amountOfBr += 1;
                            break;
                        case 9:
                            amountOfCr += 1;
                            break;
                    }

                }else {

                    int currentItemAmount;
                switch (itemID) {
                    case 1:
                        currentItemAmount = amountOfAc;
                        break;
                    case 2:
                        currentItemAmount = amountOfBc;
                        break;
                    case 3:
                        currentItemAmount = amountOfCc;
                        break;
                    case 4:
                        currentItemAmount = amountOfAu;
                        break;
                    case 5:
                        currentItemAmount = amountOfBu;
                        break;
                    case 6:
                        currentItemAmount = amountOfCu;
                        break;
                    case 7:
                        currentItemAmount = amountOfAr;
                        break;
                    case 8:
                        currentItemAmount = amountOfBr;
                        break;
                    case 9:
                        currentItemAmount = amountOfCr;
                        break;
                }

                if (currentItemAmount == 0) {
                    printf("NO ITEM ON THE STOCK\n");
                }else{
                    money += playersOffer;
                    switch (itemID) {
                        case 1:
                            currentItemAmount = amountOfAc;
                            break;
                        case 2:
                            currentItemAmount = amountOfBc;
                            break;
                        case 3:
                            currentItemAmount = amountOfCc;
                            break;
                        case 4:
                            currentItemAmount = amountOfAu;
                           break;
                        case 5:
                            currentItemAmount = amountOfBu;
                            break;
                        case 6:
                            currentItemAmount = amountOfCu;
                            break;
                        case 7:
                            currentItemAmount = amountOfAr;
                            break;
                        case 8:
                            currentItemAmount = amountOfBr;
                            break;
                        case 9:
                            currentItemAmount = amountOfCr;
                            break;
                    }

                if (currentItemAmount == 0) {
                    printf("NO ITEM ON THE STOCK\n");
                }else{
                    switch (itemID) {
                        case 1:
                            amountOfAc -= 1;
                            break;
                        case 2:
                            amountOfBc -= 1;
                            break;
                        case 3:
                            amountOfCc -= 1;
                            break;
                        case 4:
                            amountOfAu -= 1;
                            break;
                        case 5:
                            amountOfBu -= 1;
                            break;
                        case 6:
                            amountOfCu -= 1;
                            break;
                        case 7:
                            amountOfAr -= 1;
                            break;
                        case 8:
                            amountOfBr -= 1;
                            break;
                        case 9:
                            amountOfCr -= 1;
                            break;
                    }
                }
                }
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

                            switch (itemID) {
                                case 1:
                                    amountOfAc += 1;
                                    break;
                                case 2:
                                    amountOfBc += 1;
                                    break;
                                case 3:
                                    amountOfCc += 1;
                                    break;
                                case 4:
                                    amountOfAu += 1;
                                    break;
                                case 5:
                                    amountOfBu += 1;
                                    break;
                                case 6:
                                    amountOfCu += 1;
                                    break;
                                case 7:
                                    amountOfAr += 1;
                                    break;
                                case 8:
                                    amountOfBr += 1;
                                    break;
                                case 9:
                                    amountOfCr += 1;
                                    break;
                            }
                        }else {
                            money += counterOffer;

                            switch (itemID) {
                                case 1:
                                    amountOfAc -= 1;
                                    break;
                                case 2:
                                    amountOfBc -= 1;
                                    break;
                                case 3:
                                    amountOfCc -= 1;
                                    break;
                                case 4:
                                    amountOfAu -= 1;
                                    break;
                                case 5:
                                    amountOfBu -= 1;
                                    break;
                                case 6:
                                    amountOfCu -= 1;
                                    break;
                                case 7:
                                    amountOfAr -= 1;
                                    break;
                                case 8:
                                    amountOfBr -= 1;
                                    break;
                                case 9:
                                    amountOfCr -= 1;
                                    break;
                            }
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
        int itemID = 0;
        int dayNo = 1;
        int day[10];
        int money = 200;
        player beginning = {200,dayNo,0,0,0,0,0,0,0,0};

        for (dayNo = 1; dayNo <= 10; dayNo++) {
            if (money <= 0) {
                printf("You have lost all of ur money.\n");
                printf("GAME OVER\n");
                return 0;

            }else{
                beginning.dayNo = dayNo;
                beginning.money = money;
                beginning.amountOfAc = amountOfAc;
                beginning.amountOfBc = amountOfBc;
                beginning.amountOfCc = amountOfCc;
                beginning.amountOfAu = amountOfAu;
                beginning.amountOfBu = amountOfBu;
                beginning.amountOfCu = amountOfCu;
                beginning.amountOfAr = amountOfAr;
                beginning.amountOfBr = amountOfBr;
                beginning.amountOfCr = amountOfCr;
                dayOpener(dayNo, &beginning);

                bool isSeller;

                int noOfSellers = randomRange(1, 3);
                int noOfCustomers = randomRange(1, 3);

                for (int sellerNo = 1; sellerNo <= noOfSellers; sellerNo++) {
                    printf("\nSeller No: %d\n", sellerNo);
                    printf("Money: %d\n", money);

                    isSeller = true;
                    itemID = rarityBasedRoll();
                    marketAverage = sellerOffers(itemID);
                    upClosePriceRange  = marketAverage + (marketAverage * 20 / 100);
                    lowClosePriceRange = marketAverage - (marketAverage * 20 / 100);
                    upPriceRange       = marketAverage + (marketAverage * 35 / 100);
                    lowPriceRange      = marketAverage - (marketAverage * 35 / 100);

                    money = negotiation(upPriceRange, lowPriceRange, upClosePriceRange, lowClosePriceRange, isSeller, money, marketAverage, itemID);
                }
                isSeller = false;

                for (int customerNo = 1; customerNo <= noOfCustomers; customerNo++) {
                    printf("\nCustomer No: %d\n", customerNo);
                    printf("Money: %d\n", money);

                    itemID = rarityBasedRoll();
                    marketAverage = customerOffers(itemID);
                    upClosePriceRange  = marketAverage + (marketAverage * 20 / 100);
                    lowClosePriceRange = marketAverage - (marketAverage * 20 / 100);
                    upPriceRange       = marketAverage + (marketAverage * 35 / 100);
                    lowPriceRange      = marketAverage - (marketAverage * 35 / 100);

                    money = negotiation(upPriceRange, lowPriceRange, upClosePriceRange, lowClosePriceRange, isSeller, money, marketAverage, itemID);
                }
                dayCloser(dayNo);
            }
        }
        return 0;
}