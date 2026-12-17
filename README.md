# ShopGame

I am writing a basic shop management game in C that runs in the terminal. Each day, customers visit the shop and make offers on the items — decide which deals to take and grow the business.

## Building
Requires CMake and a C compiler.

    mkdir build
    cd build
    cmake ..
    cmake --build .

## Status
Work in progress — actively being developed.

## Rules
* You start with 200 coins and play for 10 days. The goal is to end with as much money as possible. In further progress, the goal may change.
* Each day, a random number of sellers and customers visit your shop. Sellers offer you items to buy, and customers want to buy items — you can only sell items you have in stock.
* Items come in three rarities — COMMON, UNCOMMON and RARE. Rarer items are worth more.
* The game ends early if you have no money left at the end of a day.


## Roadmap
- [x] Customers visit each day and make offers on items
- [x] Inventory system for each bought or sold item
- [x] Rarity system for each type of item
- [x] Condition system for each type of item
- [ ] Different market values depending on the rarity and condition
- [ ] Character personalization.
- Giving player free space to create their own clerk with their own name, chosen gender,  etc.
- [ ] More days to play. 
- This means more than 10 days with different events/changes occurring during specific days or real life events.
- [ ] Pause system.
- The save and load system will be in this part. For now the save system works only in the very beginning of each day after the first day but it will be fixed to this 'menu' with the load system once it is done.
- [x] Save and load system
- Both save and load systems are in the game now. The game begins with intro texts to ask user either load a game or create a new game.