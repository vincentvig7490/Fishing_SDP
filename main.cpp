
#include "FEHLCD.h"
#include "FEHUtility.h"
/*Screen goes from 0-319 in x*/
/*Screen goes from 0-239 in y*/

/*PLOT:
You are fisherman in Lake Erie, who practices safe fishing practices
You must make a set amount of profit everyday to move on.

FISH THAT YOU CAN CATCH (Rarer as you go down):
Bluegill: $10 (Keep at 6" or above)
Yellow Perch: $15 (Keep at 7" or above)
Crappie: $20 (Keep at 9" or above)
Chanell Catfish: $30 (Keep at 14" or above)
Largemouth Bass:$50 (Keep at 12" or above)
Walleye:$60 (Keep at 15" or above)
Muskie:$150 (Keep at 30" or above)

*/
class Character{
    public:
    Character();
    void setMoney(int x);
    void setFishCaught();

    private:
    int currentMoney;
    int totalMoneyCollected;
    int numFishCaught;
    float largestFish;
};

Character::Character(){
    currentMoney=0;
    totalMoneyCollected=0;
    numFishCaught=0;
    largestFish=0;
}

void Character::setMoney(int x){
    currentMoney+=x;
    totalMoneyCollected+=abs(x);

}
void Character::setFishCaught(){
    numFishCaught++;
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
    FEHIcon::Icon menu[4];
    FEHIcon::Icon returnmenu[1];
    char menulabels[4][20]={"START","STATS","INSTRUCTIONS","CREDITS"};
    char returnbutton[1][20]={"RETURN"};
    while(1){
        LCD.SetBackgroundColor(BLACK);
        LCD.Clear();
        FEHIcon::DrawIconArray(menu, 2, 2, 10, 10, 5, 5, menulabels, BLUE, GREEN);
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




int main() {
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    mainMenu();


    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}