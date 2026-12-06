#include "FEHLCD.h"
#include "FEHUtility.h"
#include <string>
#include "FEHImages.h"
#include <math.h>
#include <cstring>
#include "FEHRandom.h"
#include <time.h>

/*Screen goes from 0-319 in x*/
/*Screen goes from 0-239 in y*/

/*PLOT:
You are fisherman in Lake Erie, who practices safe fishing practices
You must make a set amount of profit everyday to move on. You play for 7 days.

FISH THAT YOU CAN CATCH (Rarer as you go down):
Bluegill: $10 (Keep at 6" or above)
Yellow Perch: $15 (Keep at 7" or above)
Crappie: $20 (Keep at 9" or above)
Channel Catfish: $30 (Keep at 14" or above)
Largemouth Bass:$50 (Keep at 12" or above)
Walleye:$60 (Keep at 15" or above)
Muskie:$150 (Keep at 30" or above)

Fish Catch Percentages:
Bait Level 0:
    Bluegill:50% 
    Perch:30%
    Crappie:20%
Bait Level 1:
    Bluegill:35%
    Perch:28%
    Crappie:22%
    Catfish:15%
Bait Level 2:
    Bluegill:25%
    Perch:22%
    Crappie:18%
    Catfish:15%
    Bass:12%
    Walleye:8%
Bait Level 3:
    Bluegill:24%
    Perch:18%
    Crappie:16%
    Catfish:14%
    Bass:13%
    Walleye:10%
    Muskie:5%


Quota for Each Day:
Day 1: $90
Day 2: $110
Day 3: $130
Day 4: $150
Day 5: $170
Day 6: $190
Day 7: $210

Upgrade Prices:
Bait Level 1:$45
Bait Level 2:$75
Bait Level 3:$120
Hook Level 1:$75
Hook Level 2:$150
Hook Level 3:$240


QTE INFO:
Marker Speed and Green zone Width:
Bluegill & Perch: 200px/s, 70px
Crappie & Catfish: 260px/s, 55px
Bass & Walleye: 330 px/s, 40px
Muskie: 400 px/s, 28px
EACH HOOK UPGRADE ADDS 8 PIXELS TO THE GREEN ZONE
GREEN ZONE WILL BE IN RANDOM PLACE ON THE QTE BAR
*/

// Represents how long a day lasts in the game, in seconds
#define DAY_LENGTH 40

// Color pallete
#define GAME_SKY   0x8FC9D9
#define GAME_WATER 0x276878
#define GAME_PANEL 0x173746
#define GAME_TEXT  0xFFF1D0
#define GAME_GOLD  0xD6AE60
#define GAME_BOAT  0x815236
#define GAME_SHORE 0x547A68
// ------------------------------------ Character Class -----------------------------------------------------------
/**
 * Class to store and update the player's statistics throughout the week.
 */
class Character{
    public:
    Character();
    void setMoney(int x);
    void increaseDayAndQuota();
    void upgradeHook();
    void upgradeBait();
    int getHookLevel();
    int getBaitLevel();
    int getCurrentMoney();
    int getTimeLeft();
    void resetDailyEarnings();
    void setTimeLeft(int);
    void recordFishSale(int);
    void recordFishCaught(float);
    void showTimeLeft();
    int getQuota();
    int getFishCaught();
    int getTotalMoneyCollected();
    float getLargestFish();
    int getDay();

    private:
    int currentMoney;
    int totalMoneyCollected;
    int dailyEarnings;
    int numFishCaught;
    float largestFish;
    int day;
    int quota;
    int hookLevel;
    int baitLevel;
    int timeLeft;
};

/**
 * Constructor for the Character class. 
 * Initialize all variables to 0.
 * Except timeLeft which represents length of a day
 */
Character::Character(){
    currentMoney=0;
    totalMoneyCollected=0;
    numFishCaught=0;
    largestFish=0;
    day=0;
    quota=0;
    hookLevel=0;
    baitLevel=0;
    timeLeft = DAY_LENGTH;
    dailyEarnings = 0;
}
/*
*Returns total amount of money player collected for stats page.
*/

int Character::getTotalMoneyCollected(){
    return totalMoneyCollected;

}

/*
*Returns the quota that is need for current day
*/
int Character::getQuota(){
    return quota;
}

/**
 * Returns the amount of time the player has left before the day is complete. 
 */
int Character::getTimeLeft(){
    return timeLeft;
}

/**
 * Increases timeLeft by x.
 */
void Character::setTimeLeft(int x){
    timeLeft+=x;
}

/**
 * Displays the amount of time left onto the main screen.
 */
void Character::showTimeLeft(){
    LCD.SetFontColor(GAME_SKY);        
    LCD.FillRectangle(150,0,15,10);
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(GAME_PANEL);
    LCD.WriteAt(timeLeft,150,0);
    LCD.SetFontColor(GAME_PANEL);
}

/**
 * Returns the current amount of money the player has.
 */
int Character::getCurrentMoney(){
    return currentMoney;
}

/**
 * Returns the level number of the bait the player has.
 */
int Character::getBaitLevel(){
    return baitLevel;
}

/**
 * Returns the level number of the hook the player has. 
 */
int Character::getHookLevel(){
    return hookLevel;
}

/**
 * Adds the current amount of money by x. Updates the total money statistic.
 */
void Character::setMoney(int x){
    currentMoney+=x;
    if(x>0){
        totalMoneyCollected+=x;
    }

}

/**
 * Resets the dailyEarnings to 0
 */
void Character::resetDailyEarnings() {
    dailyEarnings = 0;
}

/**
 * Increments the day. Updates the quota to match the new day.
 */
void Character::increaseDayAndQuota(){
    day++;
    int quotas[7] = {90, 110, 130, 180, 240,300,370};
    quota = quotas[day-1];
    timeLeft=DAY_LENGTH;
}

/**
 * Upgrade the level of the hook up to 3 levels. 
 */
void Character::upgradeHook(){
    if(hookLevel<3){
        hookLevel++;
    }
}

/**
 * Upgrade the level of the bait up to 3 levels. 
 */
void Character::upgradeBait(){
    if(baitLevel<3){
        baitLevel++;
    }
}

/**
 * Method to update all three Character variables that track earnings: 
 * currentMoney, totalMoneyCollected, dailyEarnings
 */
void Character::recordFishSale(int amount) {
    currentMoney += amount;
    totalMoneyCollected += amount;
    dailyEarnings += amount;
}

/**
 * Method to update all stats related to tracking fish:
 * numFishCaught and largestFish
 */
void Character::recordFishCaught(float length) {
    numFishCaught++;
    if (length > largestFish) {
        largestFish = length;
    }
}

/**
 * Returns the total number of fish the player has caught throughout the game.
 */
int Character::getFishCaught() {
    return numFishCaught;
}

/**
 * Returns the total amount of money the player has earned, disregarding spending.
 */

/**
 * Returns the length of the largest fish the player has caught.
 */
float Character::getLargestFish() {
    return largestFish;
}

/**
 * Returns the day number.
 */
int Character::getDay() {
    return day;
}

// ------------------------------------ Fish Class -----------------------------------------------------------

/**
 * Class to represent each fish and corresponding statistics that the player catches.
 * Author: Punyah
 */
class Fish {
    public: 
    Fish(char speciesName[], float fishLength, int basePrice, float keeperLength, int difficultyTier);
    char* getSpecies();
    float getLength();
    int getPrice();
    float getMinLength();
    int getQTETier();

    private: 
    char species[20];
    float length; 
    int price;
    float minimumLength;
    int qteTier;
};

/**
 * Constructor for the fish class. Initializes all properties of the fish based on the inputed values.
 */
Fish::Fish(char speciesName[], float fishLength, int basePrice, float keeperLength, int difficultyTier) {
    strcpy(species, speciesName);
    length = fishLength;
    price = basePrice;
    minimumLength = keeperLength;
    qteTier = difficultyTier;
}

/**
 * Returns the name of the fish species as a pointer to the character array.
 */
char* Fish::getSpecies() {
    return species;
}

/**
 * Returns the length of the fish.
 */
float Fish::getLength() {
    return length;
}

/**
 * Returns the price of the fish.
 */
int Fish::getPrice() {
    return price;
}

/**
 * Returns the minimum length of the fish species necessary to keep it.
 */
float Fish::getMinLength() {
    return minimumLength;
}

/**
 * Returns the difficulty tier of the fish species, determining how hard it is to catch.
 */
int Fish::getQTETier() {
    return qteTier;
}

// ------------------------------------ Main Screens and Functions ---------------------------------------------

void showMoney(Character);

/**
 * Prints the text on the screen which displays how much money the player currently has.
 * Author: Vince
 */
void showMoney(Character player){
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(GAME_SKY);
    LCD.FillRectangle(280,0,15,10);
    LCD.SetFontColor(GAME_PANEL);
    LCD.WriteAt("Wallet: ",225,0);
    LCD.WriteAt(player.getCurrentMoney(),280,0);
    LCD.SetFontScale(1);
}

void showQuota(Character);

/**
 * Prints the text on the screen which displays the quota for the day and the day number.
 * Authors: Vince and Punyah
 */
void showQuota(Character player){
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(GAME_SKY);
    LCD.FillRectangle(40,0,15,10);
    LCD.SetFontColor(GAME_PANEL);
    LCD.WriteAt("Quota: ",0,0);
    LCD.WriteAt(player.getQuota(),40,0);

    LCD.WriteAt("Day:", 80, 0);
    LCD.WriteAt(player.getDay(), 110, 0);
    LCD.WriteAt("/7", 116, 0);
    LCD.SetFontScale(1);
}

/**
 * Generates one fish using the player's bait level to determine probability.
 * Returns a Fish object with a random length, base price, keeper length, and QTE tier.
 * Author: Punyah
 */
Fish genRandFish(Character& player) {
    int baitLevel = player.getBaitLevel();
    int roll = Random.RandInt() % 100;

    // Columns: Bluegill, Perch, Crappie, Catfish, Bass, Walleye, Muskie.
    int probabilities[4][7] = {
        {50, 30, 20,  0,  0,  0, 0},
        {35, 28, 22, 15,  0,  0, 0},
        {25, 22, 18, 15, 12,  8, 0},
        {24, 18, 16, 14, 13, 10, 5}
    };

    int speciesIndex = 0;
    int cumulative = 0;
    for (int i = 0; i < 7; i++) {
        cumulative += probabilities[baitLevel][i];
        if (roll < cumulative) {
            speciesIndex = i;
            break;
        }
    }

    // Each array uses the same species order as the probability table.
    char names[7][20] = {
        "Bluegill", "Yellow Perch", "Crappie", "Channel Catfish",
        "Largemouth Bass", "Walleye", "Muskie"
    };
    int prices[7] = {10, 15, 20, 30, 50, 60, 150};
    float keeperLengths[7] = {6, 7, 9, 14, 12, 15, 30};
    int tiers[7] = {1, 1, 2, 2, 3, 3, 4};

    // Store length bounds in tenths of an inch (40 = 4 in)
    int minimumTenths[7] = {40, 50, 60, 100, 80, 100, 200};
    int maximumTenths[7] = {100, 120, 150, 240, 220, 280, 450};
    int minimum = minimumTenths[speciesIndex];
    int maximum = maximumTenths[speciesIndex];
    float fishLength =
        (minimum + Random.RandInt() % (maximum - minimum + 1)) / 10.0f;

    return Fish(names[speciesIndex], fishLength, prices[speciesIndex],
                keeperLengths[speciesIndex], tiers[speciesIndex]);
}

/**
 * Method to determine whether the fish caught is of an appropriate length. If not, educate the player on why. 
 * Returns: true if the fish is safe to keep, false otherwise
 * Information sourced from: 
 * https://myfwc.com/fishing/basics/
 * https://wildlife.ca.gov/Conservation/Marine/MLMA/Master-Plan/measures-to-regulate
 * Author: Punyah
 */
bool safeFishing(Fish& fish) {
    // If the fish is above the minimum length, it can be kept.
    if (fish.getLength() >= fish.getMinLength())
    {
        return true;
    }

    FEHIcon::Icon information;
    FEHIcon::Icon closeButton;

    char popupLabel[] = "";
    char closeLabel[] = "X";

    LCD.SetFontScale(0.5);

    // If the fish is too small, explain why in a popup screen. 
    LCD.SetFontColor(GAME_PANEL);
    LCD.FillRectangle(0, 50, 320, 125);

    information.SetProperties(
        popupLabel, 0, 50, 320, 125, GAME_GOLD, GAME_TEXT
    );
    information.Draw();
    LCD.SetFontColor(GAME_TEXT);
    LCD.WriteAt("Fish released", 120, 65);

    LCD.WriteAt("Species:", 5, 78);
    LCD.WriteAt(fish.getSpecies(), 60, 78);

    LCD.WriteAt("Length:", 5, 90);
    LCD.WriteAt(fish.getLength(), 55, 90);
    LCD.WriteAt("in", 100, 90);

    LCD.WriteAt("Game min:", 165, 90);
    LCD.WriteAt(fish.getMinLength(), 225, 90);
    LCD.WriteAt("in", 270, 90);

    LCD.WriteAt("Small fish may not have reproduced yet.", 5, 104);
    LCD.WriteAt("Release them so they can grow and spawn.", 5, 114);
    LCD.WriteAt("This allows fish time to reproduce before", 5, 124);
    LCD.WriteAt("harvest. Size limits might vary by area.", 5, 134);

    LCD.WriteAt("Tap anywhere to continue", 90, 154);

    closeButton.SetProperties(
        closeLabel, 0, 50, 15, 15, GAME_GOLD, GAME_TEXT
    );
    closeButton.Draw();

    int x, y;
    while (LCD.Touch(&x, &y)) {}
    while (!LCD.Touch(&x, &y)) {}
    while (LCD.Touch(&x, &y)) {}

    LCD.SetFontScale(1.0);
    LCD.SetFontColor(WHITE);

    return false;
}


/**
 * Calculates how much money the player earns for the fish caught, based on rarity and proportional to length.
 * Author: Punyah
 */
int calculateMoney(Fish& fish) {
    if (fish.getLength() < fish.getMinLength()) {
        return 0;
    }

    float sizeMult = fish.getLength() / fish.getMinLength();
    float salePrice = fish.getPrice() * sizeMult;
    return floor(salePrice);
}

void showStore(Character& player);

/**
 * Displays the Store page, allowing the user to upgrade bait and hook levels and decreasing money accordingly.
 * Author: Vince
 */
void showStore(Character& player){

    int x, y, notx, noty;
    int hookPrices[] = {45, 75, 120};
    int baitPrices[] = {75, 150, 240};

    char hookLabel[] = "Upgrade Hook";
    char baitLabel[] = "Upgrade Bait";
    char continueLabel[] = "Continue";

    LCD.SetBackgroundColor(GAME_PANEL);
    LCD.Clear();
    LCD.SetFontScale(1.0);
    LCD.SetFontColor(GAME_TEXT);
    LCD.WriteAt("Store:", 0, 0);

    LCD.SetFontScale(0.5);
    LCD.WriteAt("Money: $", 225, 0);
    LCD.WriteAt(player.getCurrentMoney(), 280, 0);

    FEHIcon::Icon hook;
    hook.SetProperties(hookLabel, 0, 50, 80, 40, GAME_GOLD, GAME_TEXT);
    LCD.SetFontColor(GAME_WATER);
    LCD.FillRectangle(0, 50, 80, 40);
    hook.Draw();

    FEHIcon::Icon bait;
    bait.SetProperties(baitLabel, 0, 150, 80, 40, GAME_GOLD, GAME_TEXT);
    LCD.SetFontColor(GAME_WATER);
    LCD.FillRectangle(0, 150, 80, 40);
    bait.Draw();

    LCD.WriteAt("This upgrade makes it easier to", 90, 50);
    LCD.WriteAt("catch fish.", 90, 60);
    LCD.WriteAt("This upgrade allows you to catch", 90, 150);
    LCD.WriteAt("rarer fish.", 90, 160);

    LCD.WriteAt("Current Level:", 0, 90);
    LCD.WriteAt(player.getHookLevel(), 0, 100);
    LCD.WriteAt("Current Level:", 0, 190);
    LCD.WriteAt(player.getBaitLevel(), 0, 200);

    // Only read a price when another upgrade is available.
    if (player.getHookLevel() < 3)
    {
        LCD.WriteAt("$", 30, 50);
        LCD.WriteAt(hookPrices[player.getHookLevel()], 37, 50);
    }
    else
    {
        LCD.WriteAt("MAX", 32, 50);
    }

    if (player.getBaitLevel() < 3)
    {
        LCD.WriteAt("$", 30, 150);
        LCD.WriteAt(baitPrices[player.getBaitLevel()], 37, 150);
    }
    else
    {
        LCD.WriteAt("MAX", 32, 150);
    }

    FEHIcon::Icon continueButton;
    continueButton.SetProperties(
        continueLabel, 270, 200, 50, 30, GAME_GOLD, GAME_TEXT
    );
    LCD.SetFontColor(GAME_WATER);
    LCD.FillRectangle(270, 200, 50, 30);
    continueButton.Draw();

    // Release any touch left over from the previous screen.
    while (LCD.Touch(&notx, &noty)) {}

    while (true)
    {
        while (!LCD.Touch(&notx, &noty)) {}
        while (LCD.Touch(&x, &y)) {}

        if (hook.Pressed(x, y, 1) && player.getHookLevel() < 3 && player.getCurrentMoney() >= hookPrices[player.getHookLevel()])
        {
            // Decrease money based on the current upgrade price.
            LCD.SetFontColor(GAME_PANEL);
            LCD.WriteAt(player.getCurrentMoney(), 280, 0);
            player.setMoney(-hookPrices[player.getHookLevel()]);
            LCD.SetFontColor(GAME_TEXT);
            LCD.WriteAt(player.getCurrentMoney(), 280, 0);

            // Erase the old level and price before upgrading.
            LCD.SetFontColor(GAME_PANEL);
            LCD.WriteAt(player.getHookLevel(), 0, 100);

            LCD.SetFontColor(GAME_WATER);
            LCD.WriteAt(hookPrices[player.getHookLevel()], 37, 50);

            player.upgradeHook();

            LCD.SetFontColor(GAME_GOLD);
            LCD.WriteAt(player.getHookLevel(), 0, 100);

            if (player.getHookLevel() < 3)
            {
                LCD.WriteAt(hookPrices[player.getHookLevel()], 37, 50);
            }
            else
            {
                LCD.SetFontColor(GAME_WATER);
                LCD.WriteAt("$", 30, 50);
                LCD.SetFontColor(GAME_GOLD);
                LCD.WriteAt("MAX", 32, 50);
            }
        }

        if (bait.Pressed(x, y, 1) && player.getBaitLevel() < 3 && player.getCurrentMoney() >= baitPrices[player.getBaitLevel()])
        {
            // Decrease money based on the current upgrade price.
            LCD.SetFontColor(GAME_PANEL);
            LCD.WriteAt(player.getCurrentMoney(), 280, 0);
            player.setMoney(-baitPrices[player.getBaitLevel()]);
            LCD.SetFontColor(GAME_TEXT);
            LCD.WriteAt(player.getCurrentMoney(), 280, 0);

            // Erase the old level and price before upgrading.
            LCD.SetFontColor(GAME_WATER);
            LCD.WriteAt(baitPrices[player.getBaitLevel()], 37, 150);

            LCD.SetFontColor(GAME_PANEL);
            LCD.WriteAt(player.getBaitLevel(), 0, 200);

            player.upgradeBait();

            LCD.SetFontColor(GAME_GOLD);
            LCD.WriteAt(player.getBaitLevel(), 0, 200);

            if (player.getBaitLevel() < 3)
            {
                LCD.WriteAt(baitPrices[player.getBaitLevel()], 37, 150);
            }
            else
            {
                LCD.SetFontColor(GAME_WATER);
                LCD.WriteAt("$", 30, 150);
                LCD.SetFontColor(GAME_GOLD);
                LCD.WriteAt("MAX", 32, 150);
            }
        }

        if (continueButton.Pressed(x, y, 1))
        {
            break;
        }
    }

    LCD.SetFontScale(1.0);
    LCD.SetFontColor(GAME_TEXT);
}

void lakeScene();

/**
 * Displays the main gameplay screen with a lake, boat, player, fishing rod, and statistics. 
 * Author: Vince
 */
void lakeScene(){
    // Sky
    LCD.SetFontColor(GAME_SKY);
    LCD.FillRectangle(0, 0, 320, 120);

    // Water
    LCD.SetFontColor(GAME_WATER);
    LCD.FillRectangle(0, 120, 320, 120);
    

    // Clouds
    LCD.SetFontColor(GAME_TEXT);
    LCD.FillCircle(45, 45, 9);
    LCD.FillCircle(57, 40, 12);
    LCD.FillCircle(71, 45, 9);
    LCD.FillRectangle(45, 45, 26, 9);

    LCD.FillCircle(125, 30, 7);
    LCD.FillCircle(135, 26, 9);
    LCD.FillCircle(147, 30, 7);
    LCD.FillRectangle(125, 30, 22, 7);

    //Shore
    LCD.SetFontColor(GAME_SHORE);

    for (int x = 0; x < 320; x++)
    {
        int shoreTop = 113 + (int)(3 * sin(x * 0.04));
        LCD.DrawVerticalLine(x, shoreTop, 119);
    }

    // Water ripples
    LCD.SetFontColor(LCD.ScaleColor(GAME_WATER, 1.25f));
    LCD.DrawHorizontalLine(145, 25, 40);
    LCD.DrawHorizontalLine(160, 95, 117);
    LCD.DrawHorizontalLine(143, 150, 163);
    LCD.DrawHorizontalLine(155, 270, 290);
    LCD.DrawHorizontalLine(190, 40, 65);
    LCD.DrawHorizontalLine(200, 180, 198);
    LCD.DrawHorizontalLine(210, 280, 293);

    // Fisherman
    static FEHImage fisherman("fisherman.png");
    fisherman.Draw(210, 85);

   //This creates the trapezoid that is the boat
    LCD.SetFontColor(GAME_BOAT);
    for (int i = 110; i <= 130; i++){
        int left  = 180 + (i - 110) / 2;   
        int right = 280 - (i - 110) / 2; 
        LCD.DrawHorizontalLine(i, left, right);
    }

    // Fishing rod
    LCD.SetFontColor(LCD.ScaleColor(GAME_BOAT,0.6f));
    LCD.DrawLine(220,110,200,85);
    LCD.SetFontColor(BLACK);
}

/**
 * Updates the remaining time in the day based on when the day will end, rounding up.
 * Author: Punyah
 */
void updateDayClock(Character& player, double dayDeadLine) {
    int remaining = ceil(dayDeadLine - TimeNow());

    if (remaining < 0) {
        remaining = 0;
    }
    player.setTimeLeft(remaining - player.getTimeLeft());

}

/**
 * Displays the qte game which allows the player to catch or not catch a particular fish if they succeed in the game.
 * dayDeadline = time when the day ends
 * Returns: true if the player catches the fish, false otherwise
 * Author: Punyah
 */
bool qteFun(Fish& fish, Character& player, double dayDeadline){
    LCD.SetFontColor(WHITE);
    LCD.FillRectangle(5,225,310,10);

    // Return false if the day has already ended 
    if (TimeNow() >= dayDeadline)
    {
        return false;
    }

    /**
     * Each species of fish is placed into four difficulty levels, or "tiers" for the qte
     * Rarer fish have shorter ranges and faster speeds
     * Tier 1: Bluegill, Perch - speed 200, width 70
     * Tier 2: Crappie, Catfish - speed 260, width 55
     * Tier 3: Bass, Walleye - speed 330, width 30
     * Tier 4: Muskie - speed 400, width 28
     */
    int speeds[4] = {200, 260, 330, 400}; // in pixels/s
    int widths[4] = {70, 55, 40, 28};

    // Determine width of the safe zone based on the fish type and hook level
    int qteIndex = fish.getQTETier() - 1;
    int speed = speeds[qteIndex];
    int width = widths[qteIndex] + (8 * player.getHookLevel());
    
    int barX = 6;
    int barY = 226;
    int barWidth = 308;
    int barHeight = 8; 

    int barRight = barX + barWidth - 1;

    int targetX = barX + Random.RandInt() % (barWidth - width + 1);
    float markerX = barX;
    int direction = 1;

    int x,y;

    bool wasPressed = LCD.Touch(&x, &y);

    // Get start time for qte
    double startTime = TimeNow();
    double previousTime = TimeNow();

    // Display qte bar for 10s then close
    while (TimeNow() - startTime < 10.0 && TimeNow() < dayDeadline) {
        double currentTime = TimeNow();
        double elapsed = currentTime - previousTime;
        previousTime = currentTime;

        // Set position of cursor, oscillating back and forth between the edges of the screen
        markerX += direction * speed * elapsed;
        if (markerX >= barRight)
        {
            markerX = barRight;
            direction = -1;
        }
        else if (markerX <= barX)
        {
            markerX = barX;
            direction = 1;
        }

        // Erase the previous cursor by redrawing the qte bar 
        LCD.SetFontColor(RED);
        LCD.FillRectangle(barX, barY, barWidth, barHeight);

        // Draw the safe zone
        LCD.SetFontColor(GREEN);
        LCD.FillRectangle(targetX, barY, width, barHeight);

        int markerPixel = floor(markerX);

        LCD.SetFontColor(WHITE);
        LCD.DrawVerticalLine(
            markerPixel,
            barY,
            barY + barHeight - 1
        );

        // Touch also updates the simulator display.
        updateDayClock(player, dayDeadline);
        player.showTimeLeft();

        bool pressed = LCD.Touch(&x, &y);

        if (TimeNow() >= dayDeadline)
        {
            return false;
        }

        bool newPress = pressed && !wasPressed;
        wasPressed = pressed;

        if (newPress)
        {
            return markerPixel >= targetX
                && markerPixel < targetX + width;
        }
    }
    return false;


}

void mainMenu(Character& player);

/**
 * Displays the main menu with 4 options: play, stats, credits, and instructions
 * Author: Vince
 */
void mainMenu(Character& player){
    int x,y,notx,noty;

    //Creates icon array that make up the main menu of the game.
    static FEHImage background("mainBackground.png");
    FEHIcon::Icon menu[4];
    char menulabels[4][20]={"START","STATS","INSTRUCTIONS","CREDITS"};
    while(1){
        LCD.SetBackgroundColor(BLACK);
        LCD.Clear();
        background.Draw(0,0);

        // Title
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(20, 28, 280, 45);

        LCD.SetFontColor(GAME_GOLD);
        LCD.DrawRectangle(20, 28, 280, 45);

        LCD.SetFontScale(1.5);
        LCD.SetFontColor(GAME_TEXT);
        LCD.WriteAt("7 Days At Erie", 30, 40);

        LCD.SetFontScale(1.0);
        LCD.SetFontColor(GAME_WATER);
        LCD.FillRectangle(5, 120, 155, 45);    // Start
        LCD.FillRectangle(160, 120, 155, 45);  // Stats
        LCD.FillRectangle(5, 165, 155, 45);    // Instructions
        LCD.FillRectangle(160, 165, 155, 45);  // Credits
        FEHIcon::DrawIconArray(menu, 2, 2, 120, 30, 5, 5, menulabels, GAME_GOLD, GAME_TEXT);
        while(1){  
            while(!LCD.Touch(&notx,&noty)){};  
            while(LCD.Touch(&x,&y)){};  
            if(menu[0].Pressed(x,y,1)){
                // Go back to main if user decides to start the game.
                return;
            }else if(menu[1].Pressed(x,y,0)) {
                // Statistics button
                LCD.SetBackgroundColor(GAME_PANEL);
                LCD.Clear();
                LCD.SetFontColor(GAME_TEXT);

                LCD.SetFontScale(1.0);
                LCD.WriteAt("Game statistics", 70, 15);

                LCD.SetFontScale(0.5);
                LCD.WriteAt("Current / most recent game", 15, 45);

                LCD.WriteAt("Fish landed:", 15, 75);
                LCD.WriteAt(player.getFishCaught(), 180, 75);

                LCD.WriteAt("Total earned: $", 15, 95);
                LCD.WriteAt(player.getTotalMoneyCollected(), 180, 95);

                LCD.WriteAt("Largest fish:", 15, 115);
                LCD.WriteAt(player.getLargestFish(), 180, 115);
                LCD.WriteAt("inches", 230, 115);

                LCD.WriteAt("Wallet: $", 15, 135);
                LCD.WriteAt(player.getCurrentMoney(), 180, 135);

                LCD.SetFontScale(1.0);

                char returnLabel[] = "RETURN";
                FEHIcon::Icon returnButton;

                returnButton.SetProperties(
                    returnLabel, 230, 180, 90, 60, GAME_GOLD, GAME_TEXT
                );
                LCD.SetFontColor(GAME_WATER);
                LCD.FillRectangle(230, 180, 90, 60);
                returnButton.Draw();
                do
                {
                    while (!LCD.Touch(&x, &y)) {}
                    while (LCD.Touch(&x, &y)) {}
                }
                while (!returnButton.Pressed(x, y, 1));
                LCD.SetFontColor(GAME_TEXT);
                break;

            }else if(menu[2].Pressed(x,y,0)){
                /*Instructions button*/
                LCD.SetBackgroundColor(GAME_PANEL);
                LCD.Clear();
                LCD.SetFontColor(GAME_TEXT);
                LCD.WriteRC("How to fish:",0,1);
                LCD.SetFontScale(0.5);
                LCD.WriteAt("Click at a point in the water to cast your line.",10,20);
                LCD.WriteAt("When you get a bite, click on the screen when the",10,40);
                LCD.WriteAt("white indicator is in the green section.",10,50);
                LCD.WriteAt("After the day ends, you can buy upgrades to help",10,70);
                LCD.WriteAt("you catch more fish.",10,80);
                LCD.WriteAt("Each day's quota is paid from your wallet.",10,100);
                LCD.WriteAt("Leftover money carries into the next day.",10,110);
                LCD.WriteAt("If the fish is too small, you're not allowed", 10, 130);
                LCD.WriteAt("to keep it!", 10, 140);
                LCD.WriteAt("Information screens pause the timer.", 10, 160);
                LCD.WriteAt("Complete 7 days to win the game.", 10, 180);
                LCD.SetFontScale(1.0);

                char returnLabel[] = "RETURN";
                FEHIcon::Icon returnButton;

                returnButton.SetProperties(
                    returnLabel, 230, 180, 90, 60, GAME_GOLD, GAME_TEXT
                );
                LCD.SetFontColor(GAME_WATER);
                LCD.FillRectangle(230, 180, 90, 60);
                returnButton.Draw();
                do
                {
                    while (!LCD.Touch(&x, &y)) {}
                    while (LCD.Touch(&x, &y)) {}
                }
                while (!returnButton.Pressed(x, y, 1));
                LCD.SetFontColor(GAME_TEXT);
                break;

            }else if(menu[3].Pressed(x,y,0)){
                /*Credits button*/
                LCD.SetBackgroundColor(GAME_PANEL);
                LCD.Clear();
                LCD.SetFontScale(0.5);
                LCD.SetFontColor(GAME_TEXT);
                LCD.WriteRC("Made by:",0,0);
                LCD.WriteRC("Punyah Gupta and Vincent Vigliotti",1,0);

                LCD.SetFontScale(1.0);

                char returnLabel[] = "RETURN";
                FEHIcon::Icon returnButton;

                returnButton.SetProperties(
                    returnLabel, 230, 180, 90, 60, GAME_GOLD, GAME_TEXT
                );
                LCD.SetFontColor(GAME_WATER);
                LCD.FillRectangle(230, 180, 90, 60);
                returnButton.Draw();
                do
                {
                    while (!LCD.Touch(&x, &y)) {}
                    while (LCD.Touch(&x, &y)) {}
                }
                while (!returnButton.Pressed(x, y, 1));
                LCD.SetFontColor(GAME_TEXT);
                break;
            }
        
        }
    }
}

void speciesInfo(Fish fish);

/**
 * Displays information about each fish species when caught
 * Author: Vince
 * Information from Ohio Department of Natural Resources
 * https://ohiodnr.gov/discover-and-learn/animals/fish
 */
void speciesInfo(Fish fish){
    int x,y,notx,noty;
    char species[20];
    strcpy(species,fish.getSpecies());
    FEHIcon::Icon information;
    FEHIcon::Icon closeButton;
    LCD.SetFontScale(0.5);
    if(strcmp(species,"Bluegill")==0){
        //53 Max characters
        //Prolly do 50
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You Caught a Bluegill!",70,65);
        LCD.WriteAt("Bluegill are one of the most common fish in Ohio",5,75);
        LCD.WriteAt("and live in almost every lake, pond, and stream in",5,85);
        LCD.WriteAt("the state. In Lake Erie, they stick to shallow,",5,95);
        LCD.WriteAt("weedy bays, harbors, and marshes near shore. Males",5,105);
        LCD.WriteAt("build round nests in groups and guard the eggs",5,115);
        LCD.WriteAt("until they hatch.",5,125);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
        }

    } else if(strcmp(species,"Yellow Perch")==0) {
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You Caught a Yellow Perch!",50,65);
        LCD.WriteAt("Yellow perch are one of Lake Erie's most popular",5,75);
        LCD.WriteAt("fish, easy to spot by their yellow sides and dark",5,85);
        LCD.WriteAt("vertical bars. They swim in large schools, so",5,95);
        LCD.WriteAt("where you catch one, there are usually more",5,105);
        LCD.WriteAt("nearby. Lake Erie perch are famous for fish fries",5,115);
        LCD.WriteAt("along the Ohio shore.",5,125);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
    }

    }else if(strcmp(species,"Crappie")==0){
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You caught a Crappie!",70,65);
        LCD.WriteAt("Ohio has two kinds of crappie, black and white,",5,75);
        LCD.WriteAt("and both live in Lake Erie's bays and harbors.",5,85);
        LCD.WriteAt("They gather around underwater cover like fallen",5,95);
        LCD.WriteAt("trees and docks. Crappie are most active at dawn",5,105);
        LCD.WriteAt("and dusk, when they feed on small fish.",5,115);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
    }

    }else if(strcmp(species,"Channel Catfish")==0){
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You Caught a Catfish!",60,65);
        LCD.WriteAt("Channel catfish have taste buds all over their",5,75);
        LCD.WriteAt("bodies, which helps them find food in dark, muddy",5,85);
        LCD.WriteAt("water. You can tell them apart from other catfish",5,95);
        LCD.WriteAt("by their deeply forked tail. They are common in",5,105);
        LCD.WriteAt("Lake Erie's western basin and the rivers that flow",5,115);
        LCD.WriteAt("into it.",5,125);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
    }

    }else if(strcmp(species,"Largemouth Bass")==0){
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You caught a Bass!",75,65);
        LCD.WriteAt("Largemouth bass are top predators that hide in",5,75);
        LCD.WriteAt("weeds and ambush their prey. You can identify one",5,85);
        LCD.WriteAt("by its upper jaw, which reaches past the back of",5,95);
        LCD.WriteAt("its eye. In Lake Erie, they live in warm, weedy",5,105);
        LCD.WriteAt("bays and marshes near shore.",5,115);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
    }

    }else if(strcmp(species,"Walleye")==0){
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You Caught a Walleye!",60,65);
        LCD.WriteAt("Lake Erie has one of the best walleye fisheries in",5,75);
        LCD.WriteAt("the world. Walleye have shiny, reflective eyes",5,85);
        LCD.WriteAt("that help them hunt in dim light, so they feed",5,95);
        LCD.WriteAt("most at dawn, dusk, and night. Each spring, huge",5,105);
        LCD.WriteAt("numbers swim up rivers like the Maumee and",5,115);
        LCD.WriteAt("Sandusky to spawn.",5,125);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
    }

    }else if(strcmp(species,"Muskie")==0){
        LCD.SetFontColor(GAME_PANEL);
        LCD.FillRectangle(0,50,320,125);
        LCD.SetFontColor(GAME_TEXT);
        information.SetProperties("",0,50,320,125,GAME_GOLD,GAME_TEXT);
        LCD.WriteAt("You Caught a Muskie!",20,65);
        LCD.WriteAt("Muskellunge are native to Lake Erie but are rare",5,75);
        LCD.WriteAt("there today. They are the largest member of the",5,85);
        LCD.WriteAt("pike family and can grow over four feet long.",5,95);
        LCD.WriteAt("Anglers call them the fish of 10,000 casts because",5,105);
        LCD.WriteAt("they are so hard to catch.",5,115);
        closeButton.SetProperties("X",0,50,15,15,GAME_GOLD,GAME_TEXT);
        information.Draw();
        closeButton.Draw();
        LCD.SetFontScale(1);
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){}; 
        if(closeButton.Pressed(x,y,1)){
            lakeScene();
    }
    }
}


void castLine(int,int);

/**
 * Draws a line into the water to the location the player clicks (x, y) representing a line cast.
 * Author: Vince
 */
void castLine(int endx, int endy){
    LCD.SetFontColor(BLACK);
    int startx=200,starty=85;
    float t=0.0;
    int vx=(endx-startx),vy=(endy-starty-(0.5)*(300));
    int x=0,y=0,prevx=startx,prevy=starty;
    for(int i=0;i<=25.0;i++){
        t=i/25.0;
        x=(vx)*t+startx;
        y=(vy)*t+(0.5)*(300)*pow(t,2)+starty;
        LCD.DrawLine(prevx,prevy,x,y);
        prevx=x;
        prevy=y;
        Sleep(1);
    }
    LCD.SetFontColor(RED);
    LCD.DrawPixel(endx,endy);
    LCD.SetFontColor(BLACK);

}

void fishingLoop(Character& player);

/**
 * Runs an entire day of fishing (cast the line, catch the fish, and sell it) until timer runs out
 * Authors: Vince and Punyah
 */
void fishingLoop(Character& player){
    double dayDeadline = TimeNow() + player.getTimeLeft();

    int x,y;
    bool wasPressed = LCD.Touch(&x,&y);

    // Set up the screen, including lake, boat, timer, and money stats
    lakeScene();
    showMoney(player);
    showQuota(player);
    player.showTimeLeft();
    
    while (TimeNow() < dayDeadline) {
        updateDayClock(player, dayDeadline);
        player.showTimeLeft();

        bool pressed = LCD.Touch(&x, &y);
        bool newPress = pressed && !wasPressed;
        wasPressed = pressed;

        // Allow player to cast into the water, skipping to the next iteration of the loop if player did not press or its 
        // outside of the dimensions
        if (!newPress || x < 0 || x > 319 || y < 131 || y > 239) {
            continue;
        }
        castLine(x,y);

        if (TimeNow() >= dayDeadline) {
            break;
        }

        // Wait 1 second after casting before getting a bite
        double biteTime = TimeNow() + 1.0;
        while (TimeNow() < biteTime && TimeNow() < dayDeadline)
        {
            updateDayClock(player, dayDeadline);
            player.showTimeLeft();
            LCD.Update();
        }
        if(TimeNow() >= dayDeadline) break;

        // Generate a fish and determine if caught
        Fish fish = genRandFish(player);
        bool caught = qteFun(fish, player, dayDeadline);

        if (caught) {
            // If the fish is caught, update stats and display fish information to player, while pausing the timer 
            player.recordFishCaught(fish.getLength());
            double pauseStart = TimeNow();

            while (LCD.Touch(&x, &y)) {}
            speciesInfo(fish);

            // Determine if the fish is safe to keep, displaying safe fishing practices if not
            bool canKeep = safeFishing(fish);
            
            // Update day timer with time spent reading
            dayDeadline += TimeNow() - pauseStart;

            // If the fish is safe to keep, update stats
            if (canKeep) {
                int price = calculateMoney(fish);
                player.recordFishSale(price);
            }
        } else {
            // If the fish was not caught, notify the player the fish escaped.

            if (TimeNow() >= dayDeadline) {
                break;
            }

            // Display failure message for half a second 
            LCD.SetFontScale(0.5);
            LCD.SetFontColor(GAME_TEXT);
            LCD.WriteAt("The fish escaped!", 105, 150);
            double msgTime = TimeNow() + 0.5;

            while (TimeNow() < msgTime && TimeNow() < dayDeadline) {
                updateDayClock(player, dayDeadline);
                player.showTimeLeft();
                LCD.Update();
            }
            
        }

        // Reset screen for player after a full fish catch event
        lakeScene();
        showMoney(player);
        showQuota(player);

        updateDayClock(player, dayDeadline);
        player.showTimeLeft();

        wasPressed = LCD.Touch(&x, &y);
    }

    updateDayClock(player, dayDeadline);
    player.showTimeLeft();
    LCD.Update();
}


/**
 * The main method. Displays the main menu, then runs the game for a duration of 7 days, exiting if the player loses.
 * Authors: Vince and Punyah 
 */
int main() {
    Character player;

    while (true) {

        // Display main menu until user decides to start the game
        mainMenu(player);

        player = Character();
        // Run for 7 days
        for (int i = 1; i <= 7; i++) {
            player.increaseDayAndQuota();
            player.resetDailyEarnings();

            fishingLoop(player);

            LCD.SetBackgroundColor(BLACK);
            LCD.Clear();
            LCD.SetFontScale(1.0);
            LCD.SetFontColor(WHITE);

            if (player.getCurrentMoney() < player.getQuota()) {
                LCD.WriteAt("Quota missed!!", 80, 40);
                LCD.WriteAt("You lose!!!", 100, 70);
                break;
            }

            // Subtract quota from total money
            player.setMoney(-player.getQuota());
            
            if (i ==7) {
                LCD.WriteAt("All 7 days complete!", 30, 40);
                LCD.WriteAt("You win!", 110, 70);
                break;
            }
            showStore(player);
        }

        LCD.SetFontScale(0.5);
        LCD.SetFontColor(WHITE);
        LCD.WriteAt("Tap to return to the menu", 80, 140);

        int x, y;

        // Release any previous touch
        while (LCD.Touch(&x, &y)) {}
        while (!LCD.Touch(&x, &y)) {}
        while (LCD.Touch(&x, &y)) {}

        // Now goes back to main menu.
    }
    return 0;
}
