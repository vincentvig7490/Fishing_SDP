#include "FEHLCD.h"
#include "FEHUtility.h"
#include <string>
#include "FEHImages.h"
/*Screen goes from 0-319 in x*/
/*Screen goes from 0-239 in y*/

/*PLOT:
You are fisherman in Lake Erie, who practices safe fishing practices
You must make a set amount of profit everyday to move on. You play for 7 days.

FISH THAT YOU CAN CATCH (Rarer as you go down):
Bluegill: $10 (Keep at 6" or above)
Yellow Perch: $15 (Keep at 7" or above)
Crappie: $20 (Keep at 9" or above)
Chanell Catfish: $30 (Keep at 14" or above)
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
Day 1: $20
Day 2: $25
Day 3: $35
Day 4: $45
Day 5: $55
Day 6: $75
Day 7: $95

Upgrade Prices:
Bait Level 1:$25
Bait Level 2:$50
Bait Level 3:$80
Hook Level 1:$15
Hook Level 2:$25
Hook Level 3:$40

*/


// ------------------------------------ Character Class -----------------------------------------------------------
/**
 * Class to store and update the player's statistics throughout the week.
 */
class Character{
    public:
    Character();
    void setMoney(int x);
    void setFishCaught();
    void increaseDayAndQuota();
    void upgradeHook();
    void upgradeBait();
    int getHookLevel();
    int getBaitLevel();
    int getCurrentMoney();

    private:
    int currentMoney;
    int totalMoneyCollected;
    int numFishCaught;
    float largestFish;
    int day;
    int quota;
    int hookLevel;
    int baitLevel;
};

/**
 * Constructor for the Character class. 
 * Start player with $200 and initialize all other variables to 0.
 */
Character::Character(){
    currentMoney=200;
    totalMoneyCollected=0;
    numFishCaught=0;
    largestFish=0;
    day=0;
    quota=0;
    hookLevel=0;
    baitLevel=0;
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
 * Increments the fish caught statistic.
 */
void Character::setFishCaught(){
    numFishCaught++;
}

/**
 * Increments the day. Updates the quota to match the new day.
 */
void Character::increaseDayAndQuota(){
    day++;
    int quotas[7] = {20, 25, 35, 55, 75, 95};
    quota = quotas[day-1];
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

// ------------------------------------ Fish Class -----------------------------------------------------------
class Fish {
    public: 
    Fish(Character);
    char getSpecies();
    float getRarity();
    float getLength();
    int getPrice();

    private: 
    char species[20];
    float rarity;
    float length; 
    int price;
};

// ------------------------------------ Main Screens -----------------------------------------------------------

void showStore(Character);

/**
 * Displays the Store page, allowing the user to upgrade bait and hook levels and decreasing money accordingly.
 */
void showStore(Character player){
    int x,y,notx,noty;
    int hookPrices[]={15,25,40};
    int baitPrices[]={25,50,80};
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.WriteAt("Store:",0,0);
    LCD.SetFontScale(0.5);
    LCD.WriteAt("Money: $",225,0);
    LCD.WriteAt(player.getCurrentMoney(),280,0);
    FEHIcon::Icon hook;
    hook.SetProperties("Upgrade Hook",0,50,80,40,BLUE,GREEN);
    hook.Draw();
    FEHIcon::Icon bait;
    bait.SetProperties("Upgrade Bait",0,150,80,40,BLUE,GREEN);
    bait.Draw();
    LCD.WriteAt("This upgrade allows you to catch",90,50);
    LCD.WriteAt("fish easier",90,60);
    LCD.WriteAt("This upgrade allows you to catch",90,150);
    LCD.WriteAt("rarer fish easier",90,160);
    LCD.WriteAt("Current Level:",0,90);
    LCD.WriteAt(player.getHookLevel(),0,100);
    LCD.WriteAt("Current Level:",0,190);
    LCD.WriteAt(player.getBaitLevel(),0,200);
    LCD.WriteAt("$",30,50);
    LCD.WriteAt(hookPrices[player.getHookLevel()],37,50);
    LCD.WriteAt("$",30,150);
    LCD.WriteAt(baitPrices[player.getBaitLevel()],37,150);
    
    while(1){
        while(!LCD.Touch(&notx,&noty)){};  
        while(LCD.Touch(&x,&y)){};
        if((hook.Pressed(x,y,1))&&(player.getCurrentMoney()>=hookPrices[player.getHookLevel()])&&(player.getHookLevel()<3)){
            //Decrease money based off upgrade
            LCD.SetFontColor(BLACK);
            LCD.WriteAt(player.getCurrentMoney(),280,0);
            player.setMoney(-1*(hookPrices[player.getHookLevel()]));
            LCD.SetFontColor(WHITE);
            LCD.WriteAt(player.getCurrentMoney(),280,0);
            //Increase hook level based of upgrade
            LCD.SetFontColor(BLACK);
            LCD.WriteAt(player.getHookLevel(),0,100);
            LCD.WriteAt(hookPrices[player.getHookLevel()],37,50);
            LCD.SetFontColor(GREEN);
            player.upgradeHook();
            LCD.WriteAt(player.getHookLevel(),0,100);
            if(player.getHookLevel()<3){
                LCD.WriteAt(hookPrices[player.getHookLevel()],37,50);
            }else{
                LCD.SetFontColor(BLACK);
                LCD.WriteAt("$",30,50);
                LCD.SetFontColor(GREEN);
                LCD.WriteAt("MAX",32,50);
            }

        }
        if((bait.Pressed(x,y,1))&&(player.getCurrentMoney()>=baitPrices[player.getBaitLevel()])&&(player.getBaitLevel()<3)){
            LCD.SetFontColor(BLACK);
            LCD.WriteAt(player.getCurrentMoney(),280,0);
            LCD.SetFontColor(WHITE);
            player.setMoney(-1*(baitPrices[player.getBaitLevel()]));
            LCD.WriteAt(player.getCurrentMoney(),280,0);
            LCD.SetFontColor(BLACK);
            LCD.WriteAt(baitPrices[player.getBaitLevel()],37,150);
            LCD.WriteAt(player.getBaitLevel(),0,200);
            LCD.SetFontColor(GREEN);
            player.upgradeBait();
            LCD.WriteAt(player.getBaitLevel(),0,200);
            if(player.getBaitLevel()<3){
                LCD.WriteAt(baitPrices[player.getBaitLevel()],37,150);
            }else{
                LCD.SetFontColor(BLACK);
                LCD.WriteAt("$",30,150);
                LCD.SetFontColor(GREEN);
                LCD.WriteAt("MAX",32,150);
            }
        }
    }
}


void lakeScene();

void lakeScene(){
    LCD.SetFontColor(LCD.ScaleColor(BLUE,1.2f));
    LCD.FillRectangle(0, 0, 320, 120);
    LCD.SetFontColor(LCD.ScaleColor(BLUE, 0.4f));
    LCD.FillRectangle(0, 120, 320, 120);
    
    LCD.SetFontColor(LCD.ScaleColor(YELLOW,0.8f));
    LCD.DrawRectangle(220,85,20,25);
    LCD.FillRectangle(220,85,20,25);
    LCD.SetFontColor(LCD.ScaleColor(YELLOW,0.3f));

   //This creates the trapezoid that is the boat
    LCD.SetFontColor(LCD.ScaleColor(BROWN,0.3f));
    for (int i = 110; i <= 130; i++){
        int left  = 180 + (i - 110) / 2;   
        int right = 280 - (i - 110) / 2; 
        LCD.DrawHorizontalLine(i, left, right);
    }


}

void mainMenu();

void mainMenu(){
    int x,y,notx,noty;
    int returnx,returny;
    //Creates icon array that make up the main menu of the game.
    FEHImage background;
    background.Open("mainBackground.png");
    FEHIcon::Icon menu[4];
    FEHIcon::Icon returnmenu[1];
    char menulabels[4][20]={"START","STATS","INSTRUCTIONS","CREDITS"};
    char returnbutton[1][20]={"RETURN"};
    while(1){
        LCD.SetBackgroundColor(BLACK);
        LCD.Clear();
        background.Draw(0,0);
        LCD.SetFontScale(1.5);
        LCD.WriteAt("7 Days At Erie",30,40);
        LCD.SetFontScale(1.0);
        FEHIcon::DrawIconArray(menu, 2, 2, 120, 30, 5, 5, menulabels, BLUE, WHITE);
        while(1){  
            while(!LCD.Touch(&notx,&noty)){};  
            while(LCD.Touch(&x,&y)){};  
            if(menu[0].Pressed(x,y,0)){
                LCD.SetBackgroundColor(BLACK);
                LCD.Clear();
                LCD.WriteRC("Play game Here",0,0);
                FEHIcon::DrawIconArray(returnmenu,1,1,180,0,230,0,returnbutton,BLUE,GREEN);
                while(!LCD.Touch(&notx,&noty)){};  
                while(LCD.Touch(&x,&y)){}; 
                if(returnmenu[0].Pressed(x,y,0)){
                    break;
                }
            }else if(menu[1].Pressed(x,y,0)){
                LCD.SetBackgroundColor(BLACK);
                LCD.Clear();
                LCD.WriteRC("Number of Fish caught: xx",0,0);
                LCD.WriteRC("Total Money gathered: xx",1,0);
                LCD.WriteRC("Biggest Fish Caugth: xx",2,0);
                FEHIcon::DrawIconArray(returnmenu,1,1,0,300,230,0,returnbutton,BLUE,GREEN);
                FEHIcon::DrawIconArray(returnmenu,1,1,180,0,230,0,returnbutton,BLUE,GREEN);
                while(!LCD.Touch(&notx,&noty)){};  
                while(LCD.Touch(&x,&y)){}; 
                if(returnmenu[0].Pressed(x,y,0)){
                    break;
                }

            }else if(menu[2].Pressed(x,y,0)){
                /*Instructions button*/
                LCD.SetBackgroundColor(BLACK);
                LCD.Clear();
                LCD.WriteRC("How to fish:",0,0);
                LCD.SetFontScale(0.5);
                LCD.WriteAt("Click at a point in the water to cast your line.",10,20);
                LCD.WriteAt("When you get a bite, click on the screen when the",10,40);
                LCD.WriteAt("white indicator is in the green section.",10,50);
                LCD.WriteAt("After the day ends, you can buy upgrades to help",10,70);
                LCD.WriteAt("you catch more fish.",10,80);
                LCD.WriteAt("Make sure you still have enough money for the",10,100);
                LCD.WriteAt("days quota or you will fail.",10,110);
                LCD.SetFontScale(1);
                FEHIcon::DrawIconArray(returnmenu,1,1,0,300,230,0,returnbutton,BLUE,GREEN);
                FEHIcon::DrawIconArray(returnmenu,1,1,180,0,230,0,returnbutton,BLUE,GREEN);
                while(!LCD.Touch(&notx,&noty)){};  
                while(LCD.Touch(&x,&y)){}; 
                if(returnmenu[0].Pressed(x,y,0)){
                    break;
                }
            }else if(menu[3].Pressed(x,y,0)){
                /*Credits button*/
                LCD.SetBackgroundColor(BLACK);
                LCD.Clear();
                LCD.SetFontScale(0.5);
                LCD.WriteRC("Made by:",0,0);
                LCD.WriteRC("Punyah Gupta and Vincent Vigliotti",1,0);
                LCD.SetFontScale(1.0);
                FEHIcon::DrawIconArray(returnmenu,1,1,0,300,230,0,returnbutton,BLUE,GREEN);
                FEHIcon::DrawIconArray(returnmenu,1,1,180,0,230,0,returnbutton,BLUE,GREEN);
                while(!LCD.Touch(&notx,&noty)){};  
                while(LCD.Touch(&x,&y)){}; 
                if(returnmenu[0].Pressed(x,y,0)){
                    break;
                }
            }
        
        }
    }
}

void speciesInfo();

void speciesInfo(){
    char species[20];
    strcpy(species,"Bluegill");
    FEHIcon::Icon information;
    FEHIcon::Icon closeButton;
    if(strcmp(species,"Bluegill")){
        //53 Max characters
        //Prolly do 50
    LCD.SetFontScale(0.5);
    information.SetProperties("",0,50,320,125,GREEN,WHITE);
    LCD.WriteAt("Bluegill sunfish appear throughout the state",0,65);
    LCD.WriteAt("in nearly every body of water.",0,75);
    LCD.WriteAt("They are most abundant in clear lakes and",0,85);
    LCD.WriteAt("ponds that have some rooted aquatic vegetation",0,95);
    LCD.WriteAt("They are usually not the dominant sunfish",0,105);
    LCD.WriteAt("species in most streams but do make up a portion",0,115); 
    LCD.WriteAt("of the overall sunfish population in nearly every stream.",0,125);
    closeButton.SetProperties("X",0,50,15,15,RED,RED);
    information.Draw();
    closeButton.Draw();

    }/*else if(strcmp(species,"Yellow Perch")){
        information.SetProperties();
        closeButton();
    }else if(strcmp(species,"Crappie")){
        information.SetProperties();
        closeButton("X");

    }else if(strcmp(species,"Channell Catfish")){
        information.SetProperties();
        closeButton("X");

    }else if(strcmp(species,"Largemouth Bass")){
        information.SetProperties();
        closeButton("X");
    }else if(strcmp(species,"Walleye")){
        information.SetProperties();
        closeButton("X");

    }else if(strcmp(species,"Muskie")){
        information.SetProperties();
        closeButton("X");

    }*/
    LCD.SetFontColor(1);
}

int main() {
    // Clear background
    Character player;
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    //mainMenu();
    //showStore(player);
  


    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}