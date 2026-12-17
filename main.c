#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

typedef struct {
    int itemID;
    char itemName[10];
    int marketAverage;
}item;

typedef struct {
    bool common;
    bool uncommon;
    bool rare;
}rarity;

typedef struct {
    int money;
    int dayNo;
    int amountOfA;
    int amountOfB;
    int amountOfC;
}player;

/* A = Watches
 * B = Poke Cards
 * C = Swords */

/*Common = %55
 *Uncommon = %35
 *Rare = %10 */

static item A = {1,"Watch",100,};
static item B = {2,"Poke Card",300, };
static item C = {3, "Sword", 200, };

int amountOfA = 0, amountOfB = 0, amountOfC = 0;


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

int intro(player *state) {
    char decisionIntro[10];

    printf("Welcome to the Shop Game!\n\n");

    do{
        printf("To load a game, type: LOAD\nTo start a new game, type: PLAY\n");
        printf(">> ");
        scanf("%9s", decisionIntro);
        while (getchar() != '\n');

        for (int i = 0; decisionIntro[i] != '\0'; i++) {
            decisionIntro[i] = toupper(decisionIntro[i]);
        }

        if (strcmp(decisionIntro, "LOAD") == 0) {
            if (loadGame(state)) {
                printf("The game is successfully loaded.\nDay: %d\n Money: %d", state->dayNo, state->money);
                sleep(3);
                return 1;
            }else {
                printf("No game file found.\n");
            }
        }else if(strcmp(decisionIntro, "PLAY") == 0) {
            return 0;
        }
    }while (1);
}

int dayOpener(int dayNo, player *state) {
    printf("\nDay %d\n",dayNo);
    if (dayNo != 1) {
        char saveChoice;

        printf("Do you want to save ur game?(Y/N)");
        scanf(" %c",&saveChoice);
        while (getchar() != '\n');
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
rarity rarityBasedRoll() {
    rarity itemRarity;
    int roll = randomRange(1, 100);

    if (roll <= 55) {
        itemRarity.common = 1;
        itemRarity.uncommon = itemRarity.rare = 0;
    } else if (roll <= 90) {
        itemRarity.uncommon = 1;
        itemRarity.common = itemRarity.rare = 0;
    } else {
        itemRarity.rare = 1;
        itemRarity.common = itemRarity.uncommon = 0;
    }
    return itemRarity;
}

int marketAverageDecider( int itemID, rarity itemRarity,int multiplier) {
    int marketAverage;

    if (itemID == 1) {
        marketAverage = A.marketAverage * multiplier;
    }else if (itemID == 2) {
        marketAverage = B.marketAverage * multiplier;
    }else if (itemID == 3) {
        marketAverage = C.marketAverage * multiplier;
    }
    return marketAverage;
}

int sellerOffers(int itemID, rarity itemRarity) {
    char itemName[10];
    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;

    if (itemRarity.common) {
        marketAverage = marketAverageDecider(itemID, itemRarity, 1);
    } else if (itemRarity.uncommon) {
        marketAverage = marketAverageDecider(itemID, itemRarity, randomRange(2, 3));
    } else {
        marketAverage = marketAverageDecider(itemID, itemRarity, randomRange(3, 4));
    }

    if (itemID == 1) {
        strcpy(itemName, A.itemName);
    }else if (itemID == 2) {
        strcpy(itemName, B.itemName);
    }else if (itemID == 3) {
        strcpy(itemName, C.itemName);
    }

    printf("\nItem: %s\n",itemName);

    if (itemRarity.common) {
        printf("It is a COMMON piece.\n");
    }else if (itemRarity.uncommon) {
        printf("It is an UNCOMMON piece.\n");
    }else if (itemRarity.rare) {
        printf("It is a RARE piece.\n");
    }

    printf("I want %d USD for that.\n", marketAverage);
    return marketAverage;
}
int customerOffers(int itemID, rarity itemRarity) {
    char itemName[10];
    int upClosePriceRange;
    int lowClosePriceRange;
    int upPriceRange;
    int lowPriceRange;
    int marketAverage;
    char rarity[10];

    if (itemRarity.common) {
        marketAverage = marketAverageDecider(itemID, itemRarity, 1);
    } else if (itemRarity.uncommon) {
        marketAverage = marketAverageDecider(itemID, itemRarity, randomRange(2, 3));
    } else {
        marketAverage = marketAverageDecider(itemID, itemRarity, randomRange(3, 4));
    }

    if (itemID == 1) {
        strcpy(itemName, A.itemName);
    }else if (itemID == 2) {
        strcpy(itemName, B.itemName);
    }else if (itemID == 3) {
        strcpy(itemName, C.itemName);
    }

    printf("\nItem: %s\n",itemName);

    if (itemRarity.common) {
        printf("It is a COMMON piece.\n");
    }else if (itemRarity.uncommon) {
        printf("It is an UNCOMMON piece.\n");
    }else if (itemRarity.rare) {
        printf("It is a RARE piece.\n");
    }

    printf("I can pay %d USD for that.\n", marketAverage);
    return marketAverage;
}

int negotiation(int upPriceRange, int lowPriceRange, int upClosePriceRange, int lowClosePriceRange, bool isSeller, int money, int marketAverage, int itemID, item inventory) {

    char playersChoice;
    int playersOffer;

    do {
        printf("Decision(Deal[D], Negotiation[N] or No Offer[R]:\n");
        scanf(" %c", &playersChoice);
        while (getchar() != '\n');
        playersChoice = toupper(playersChoice);

        if (playersChoice == 'D') {
            printf("GOOD\n");

            if (isSeller == true) {
                if (money < marketAverage) {
                    printf("You don't have enough money!\n");
                    return money;
                }
                money -= marketAverage;

                switch (itemID) {
                    case 1:
                        amountOfA += 1;
                        break;
                    case 2:
                        amountOfB += 1;
                        break;
                    case 3:
                        amountOfC += 1;
                        break;
                }
            }else{
                int currentItemAmount;
                switch (itemID) {
                    case 1:
                        currentItemAmount = amountOfA;
                        break;
                    case 2:
                        currentItemAmount = amountOfB;
                        break;
                    case 3:
                        currentItemAmount = amountOfC;
                        break;
                }

                if (currentItemAmount == 0) {
                    printf("NO ITEM ON THE STOCK\n");
                }else{
                    money += marketAverage;
                    switch (itemID) {
                        case 1:
                            amountOfA -= 1;
                            break;
                        case 2:
                            amountOfB -= 1;
                            break;
                        case 3:
                            amountOfC -= 1;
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

            if (scanf(" %d", &playersOffer) != 1) {
                while (getchar() != '\n');
                printf("Please enter a number.\n");
                continue;
            }

            while (getchar() != '\n');

            if (playersOffer <= upClosePriceRange && playersOffer >= lowClosePriceRange) {
                printf("DEAL");

                if (isSeller == true) {
                    if (money < playersOffer) {
                        printf("You don't have enough money!\n");
                        return money;
                    }
                    money -= playersOffer;

                    switch (itemID) {
                        case 1:
                            amountOfA += 1;
                            break;
                        case 2:
                            amountOfB += 1;
                            break;
                        case 3:
                            amountOfC += 1;
                            break;
                    }

                }else {
                    int currentItemAmount;

                switch (itemID) {
                    case 1:
                        currentItemAmount = amountOfA;
                        break;
                    case 2:
                        currentItemAmount = amountOfB;
                        break;
                    case 3:
                        currentItemAmount = amountOfC;
                        break;
                }

                if (currentItemAmount == 0) {
                    printf("NO ITEM ON THE STOCK\n");
                }else{
                    money += playersOffer;
                    switch (itemID) {
                        case 1:
                            currentItemAmount = amountOfA;
                            break;
                        case 2:
                            currentItemAmount = amountOfB;
                            break;
                        case 3:
                            currentItemAmount = amountOfC;
                            break;
                    }

                if (currentItemAmount == 0) {
                    printf("NO ITEM ON THE STOCK\n");
                }else{
                    switch (itemID) {
                        case 1:
                            amountOfA -= 1;
                            break;
                        case 2:
                            amountOfB -= 1;
                            break;
                        case 3:
                            amountOfC -= 1;
                            break;
                    }
                }
                }
                }
                return money;
            }else if (playersOffer <= upPriceRange && playersOffer >= lowPriceRange) {
                int counterOffer;

                if (isSeller) {
                    counterOffer = playersOffer + 10;
                } else {
                    counterOffer = playersOffer - 10;
                }

                printf("IDK, MAYBE %d? [Y/N]", counterOffer);
                scanf(" %c", &playersChoice);
                while (getchar() != '\n');
                playersChoice = toupper(playersChoice);
                switch (playersChoice) {
                    case 'Y':
                        printf("GOOD");
                        if (isSeller == true) {
                            if (money < counterOffer) {
                                printf("You don't have enough money!\n");
                                return money;
                            }

                            money -= counterOffer;

                            switch (itemID) {
                                case 1:
                                    amountOfA += 1;
                                    break;
                                case 2:
                                    amountOfB += 1;
                                    break;
                                case 3:
                                    amountOfC += 1;
                                    break;
                            }
                        }else {
                            int currentItemAmount = 0;

                            switch (itemID) {
                                case 1:
                                    currentItemAmount = amountOfA;
                                    break;
                                case 2:
                                    currentItemAmount = amountOfB;
                                    break;
                                case 3:
                                    currentItemAmount = amountOfC;
                                    break;
                            }

                            if (currentItemAmount == 0) {
                                printf("NO ITEM ON THE STOCK\n");
                                return money;
                            }
                            money += counterOffer;

                            switch (itemID) {
                                case 1:
                                    amountOfA -= 1;
                                    break;
                                case 2:
                                    amountOfB -= 1;
                                    break;
                                case 3:
                                    amountOfC -= 1;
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
        player beginning = {200,dayNo,0,0,0};
        rarity itemRarity;
        item inventory;
        itemRarity.common = itemRarity.uncommon = itemRarity.rare = 0;
        intro(&beginning);

        for (dayNo = 1; dayNo <= 10; dayNo++) {
            if (money <= 0 && amountOfA + amountOfB + amountOfC == 0) {
                printf("You have lost all of ur money.\n");
                printf("GAME OVER\n");
                return 0;

            }else{
                beginning.dayNo = dayNo;
                beginning.money = money;
                beginning.amountOfA = amountOfA;
                beginning.amountOfB = amountOfB;
                beginning.amountOfC = amountOfC;
                dayOpener(dayNo, &beginning);

                bool isSeller;

                int noOfSellers = randomRange(1, 3);
                int noOfCustomers = randomRange(1, 3);

                for (int sellerNo = 1; sellerNo <= noOfSellers; sellerNo++) {
                    printf("\nSeller No: %d\n", sellerNo);
                    printf("Money: %d\n", money);

                    isSeller = true;
                    itemRarity = rarityBasedRoll();
                    itemID = randomRange(1, 3);
                    marketAverage = sellerOffers(itemID, itemRarity);
                    upClosePriceRange  = marketAverage + (marketAverage * 20 / 100);
                    lowClosePriceRange = marketAverage - (marketAverage * 20 / 100);
                    upPriceRange       = marketAverage + (marketAverage * 35 / 100);
                    lowPriceRange      = marketAverage - (marketAverage * 35 / 100);

                    money = negotiation(upPriceRange, lowPriceRange, upClosePriceRange, lowClosePriceRange, isSeller, money, marketAverage, itemID, inventory);
                }
                isSeller = false;

                for (int customerNo = 1; customerNo <= noOfCustomers; customerNo++) {
                    printf("\nCustomer No: %d\n", customerNo);
                    printf("Money: %d\n", money);

                    itemRarity = rarityBasedRoll();
                    itemID = randomRange(1, 3);
                    marketAverage = customerOffers(itemID, itemRarity);
                    upClosePriceRange  = marketAverage + (marketAverage * 20 / 100);
                    lowClosePriceRange = marketAverage - (marketAverage * 20 / 100);
                    upPriceRange       = marketAverage + (marketAverage * 35 / 100);
                    lowPriceRange      = marketAverage - (marketAverage * 35 / 100);

                    money = negotiation(upPriceRange, lowPriceRange, upClosePriceRange, lowClosePriceRange, isSeller, money, marketAverage, itemID, inventory);
                }
                dayCloser(dayNo);
            }
        }
        return 0;
}