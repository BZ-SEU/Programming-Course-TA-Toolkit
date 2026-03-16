#include <iostream>
using namespace std;
/**
 * implement trace:
 * 1, initialize lamp array
 * 2, destruct lamp array
 * 3, Tonggle func
 * 4, Operate func
 * 5, Control func
 * 6, main func
 * 
 * data
 * int CrewNumber
 * int LampNumber
 * bool LampArr True for light
 */
/**
 * @brief initialize lamp array
 * @param Lamparr
 * @param LampNumber
 */
void Constructor(bool*& LampArr,int LampNumber){
    LampArr=new bool[LampNumber];
    if (LampArr==nullptr){
        cout<<"memory crate error";
        exit(1);
    }
    for(int LampIndex=0;LampIndex<LampNumber;LampIndex++){
        LampArr[LampIndex]=1;
    }
}
/**
 * @brief release LampArr
 * @param LampArr
 */
void Destructor(bool*& LampArr){
    delete LampArr;     //Јї delete[] LampArr; 
    LampArr=nullptr;
}
/**
 * @brief press the button
 * @param LampArr
 * @param LampID the ID of the Lamp controled
 */
void ToggleLamp(bool*& LampArr,int LampID){     //? void ToggleLamp(bool* LampArr,int LampID)  ТаїЙ
    int LampIndex=LampID-1;
    LampArr[LampIndex]=! LampArr[LampIndex];
}
/**
 * @brief one crew control his/her lamps
 * @param LampArr
 * @param LampNumber
 * @param CrewID the ID of Crew
 */
void Operate(bool*& LampArr,int LampNumber ,int CrewID){
    for(int LampID=CrewID;LampID<=LampNumber;LampID+=CrewID){
        ToggleLamp(LampArr,LampID);
    }
}
/**
 * @brief crew control the lamps
 * @param LampArr
 * @param LampNumber
 * @param CrewNumber
 */
void Ctrllamp(bool*& LampArr,int LampNumber,int CrewNumber){
    for(int CrewID =1;CrewID<=CrewNumber;CrewID++){
        Operate(LampArr,LampNumber,CrewID);
    }
}
void Print(bool*& LampArr,int LampNumber){
    for(int LampIndex=0;LampIndex<LampNumber;LampIndex++){
        int LampID=LampIndex+1;
        if (LampArr[LampIndex])cout<<LampID<<"\t";
    }
}
int main(){
    bool* LampArr;
    int LampNumber,CrewNumber;
    //input number
    cout<<"please input LampNumber and Crew Number";
    cin>>LampNumber>>CrewNumber;
    //check
    if(LampNumber==0||CrewNumber==0){
        cout<<"invalid number";
        return 1;
    }
    //initialize
    Constructor(LampArr,LampNumber);
    // Play
    Ctrllamp(LampArr,LampNumber,CrewNumber);
    //output
    Print(LampArr,LampNumber);
    //destruct
    Destructor(LampArr);
}