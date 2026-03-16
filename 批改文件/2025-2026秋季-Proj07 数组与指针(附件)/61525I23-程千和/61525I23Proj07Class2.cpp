#include <iostream>
#include <cstdlib>
const int STU_NUM = 10;
const int COURSE_NUM = 5;
/**
 * @brief generate basic data for students .generate source for students in random.
 * 
 * @return NULL
 */
void CreateData(double g[][COURSE_NUM],int stuNum) {
    //input seed for random
   int seed;
   std::cout<<"Please input the seed for random";
   std::cin>>seed;
    srand(seed);

   //Enumerate every courses for every students
    for(int StudentIndex=0;StudentIndex<stuNum;StudentIndex++){
        for(int CourseIndex=0;CourseIndex<COURSE_NUM;CourseIndex++){
            //Generate and updata Scoures
            int Scoure = rand()%101;
            g[StudentIndex][CourseIndex]=Scoure;
        }
    }
}
/**
 * @brief output table for resualt
 * @param g the array for basic data for students
 * @param stuGPA GPA array for students
 * @param courseAvg Course Average Scoure array
 * @param stuNum Number of students 
 */
void print(double g[][COURSE_NUM],double stuGPA[],double courseAvg[],int stuNum){
    //print head for table
    std::cout<<"No\tC1 \t C2 \t C3 \t C4 \t C5 \t GPA \n ";
    //print each student
    for(int StudentIndex=0;StudentIndex<stuNum;StudentIndex++){
        //print ID
        std::cout<<StudentIndex+1<<"\t";
        //print scoure for each course
        for(int CourseIndex=0;CourseIndex<COURSE_NUM;CourseIndex++){
            std::cout<<g[StudentIndex][CourseIndex]<<"\t";
        }
        //print print GPA
        std::cout<<stuGPA[StudentIndex]<<std::endl;
        
    }
    //print dividor
    std::cout<<"-------------------------------------------------------------------\n";
    //print average scoures for courses
    std::cout<<"AVG\t";
    for(int CourseIndex=0;CourseIndex<COURSE_NUM;CourseIndex++){
        std::cout<<courseAvg[CourseIndex]<<"\t";
    }
}
/**
 * @brief calculate GPA for students.
 * @param g the array for basic data for students
 * @param credit credit for each course
 * @param stuGPA GPA array for students
 * @param stuNum Number of students 
 */
void CalcStuGPA(double g[][COURSE_NUM],double credit[],double stuGPA[],int stuNum){
    //enumerate each student
    for(int StudentIndex=0;StudentIndex<stuNum;StudentIndex++){
        //calculate numerator
        double Numerator=0;
        for(int CourseIndex=0;CourseIndex<COURSE_NUM;CourseIndex++){
            Numerator+=g[StudentIndex][CourseIndex]*credit[CourseIndex];
        }
        //calculate denominator
        double Denominator=0;
        for(int CourseIndex=0;CourseIndex<COURSE_NUM;CourseIndex++){
            Denominator+=credit[CourseIndex];
        }
        //calculate StudGPA
        double StudGPA=Numerator/Denominator;
        //updata StudGPA
        stuGPA[StudentIndex]=StudGPA;
    }
}
/**
 * @brief calculate average scoure for each course
 * @param g the array for basic data for students
 * @param courseAvg Course Average Scoure array
 * @param stuNum Number of students 
 */
void CalcCourseAvg(double g[][COURSE_NUM],double courseAvg[],int stuNum){
    //enumerate each course
    for(int CourseIndex=0;CourseIndex<COURSE_NUM;CourseIndex++){
        //enumerate each student
        double Numerator=0;
        for(int StudentIndex=0;StudentIndex<stuNum;StudentIndex++){
            Numerator+=g[StudentIndex][CourseIndex];
        }
        //calculate
        double Average=Numerator/stuNum;
        //updata average
        courseAvg[CourseIndex]=Average;
    }
}
int main1(){
    double StudGrade[STU_NUM][COURSE_NUM]={};
    double Credit[COURSE_NUM]={3,4,2.5,3,2};
    double stuGPA[STU_NUM]={};
    double courseAvg[COURSE_NUM]={};
    int stuNum=STU_NUM;
    CreateData(StudGrade,stuNum);
    CalcStuGPA(StudGrade,Credit,stuGPA,stuNum);
    CalcCourseAvg(StudGrade,courseAvg,stuNum);
    print(StudGrade, stuGPA, courseAvg,stuNum);

    return 0;
}
/**
 * 
 * 
 * Question 2:
 * 
 * 
 * 
 */
/**
 * implementation trace
 * 1 step : implement constructor and destructor functions to initialize dynamic array and release them
 * 2 step : modify CreateData and other functions to adapt the pointer style
 * 3 step : modify main function to declare the pointer required
 * NOTICE : I will only implement Constructor1,Destructor1 CreateData1 and main1.
 */
/**
 * @brief Initialize dynamic arrays
 * @param g the array for basic data for students
 * @param credit the array for credits of different courses
 * @param stuGPA GPA array for students
 * @param courseAvg Course Average Scoure array
 * @param StudentNumber the number of students
 * @param CourseNumber the number of courses
 */
/**
 * input StudentNumber and CourseNumber 
 * initialize 1st dim and check
 * initialize 2nd dim and check
 */
void Constructor1(double**& g,double*& credit ,double**& stuGPA ,double*& courseAvg,int& StudentNumber, int& CourseNumber){
    //input StudentNumber and Course Number
    std::cout<<"please input StudentNumber and Course Number";
    std::cin>>StudentNumber>>CourseNumber;
    //check
    if(StudentNumber==0 || CourseNumber==0){
        std::cout<<"invalid number!";
        exit(1);
    }
    //initialize g
    g=new double*[StudentNumber]{nullptr};
    if (g == nullptr){
        std::cout<<"new fail";
        exit(1);
    }
    for(int StudentIndex=0;StudentIndex<StudentNumber;StudentIndex++){
        g[StudentIndex]=new double[CourseNumber]{0};
        if (g[StudentIndex] == nullptr){
            std::cout<<"new fail";
            exit(1);
        }
    }
    //initialize credit
    credit = new double[CourseNumber]{0};
    if (credit == nullptr){
        std::cout<<"new fail";
        exit(1);
    }
    // initialize stuPGA
    stuGPA = new double*[StudentNumber]{nullptr};
    if (stuGPA==nullptr){
        std::cout<<"new fail";
        exit(1);
    }
    for (int StudentIndex=0;StudentIndex<StudentNumber;StudentIndex++){
        stuGPA[StudentIndex]=new double[CourseNumber]{0};
        if (stuGPA[StudentIndex]==nullptr){
            std::cout<<"new fail";
            exit(1);
        }
    }
    //initialize courseAvg
    courseAvg= new double[CourseNumber]{0};
    if(courseAvg==nullptr){
        std::cout<<"new fail";
        exit(1);
    }
    return;
}
/**
 * @brief Release dynamic arrays
 * @param g the array for basic data for students
 * @param credit the array for credits of different courses
 * @param stuGPA GPA array for students
 * @param courseAvg Course Average Scoure array
 * @param StudentNumber the number of students
 * @param CourseNumber the number of courses
 */
void Destructor1(double**& g,double*& credit ,double**& stuGPA ,double*& courseAvg,int& StudentNumber, int& CourseNumber){
    //release g
    for(int StudentIndex=0;StudentIndex<StudentNumber;StudentIndex++){
        delete g[StudentIndex];
    }
    delete g;
    g=nullptr;
    //initialize credit
    delete credit;
    credit=nullptr;
    // initialize stuPGA
    for (int StudentIndex=0;StudentIndex<StudentNumber;StudentIndex++){
        delete stuGPA[StudentIndex];
    }
    delete stuGPA;
    stuGPA=nullptr;
    //initialize courseAvg
    delete courseAvg;
    courseAvg=nullptr;
    return;
}
/**
 * @brief generate basic data for students .generate source for students in random.
 * 
 * @return NULL
 */
void CreateData1(double**& g,int stuNum,int CourseNumber) {
    //input seed for random
   int seed;
   std::cout<<"Please input the seed for random";
   std::cin>>seed;
    srand(seed);

   //Enumerate every courses for every students
    for(int StudentIndex=0;StudentIndex<stuNum;StudentIndex++){
        for(int CourseIndex=0;CourseIndex<CourseNumber;CourseIndex++){
            //Generate and updata Scoures
            int Scoure = rand()%101;
            g[StudentIndex][CourseIndex]=Scoure;
        }
    }
}
int main(){
    double **StudGrade=nullptr;
    double *Credit=nullptr;
    double **stuGPA=nullptr;        //? 一维动态数组即可
    double *courseAvg=nullptr;
    int StudentNumber,CourseNumber;
    Constructor1(StudGrade, Credit, stuGPA, courseAvg,StudentNumber,CourseNumber);
    CreateData1(StudGrade,StudentNumber,CourseNumber); 
    Destructor1(StudGrade, Credit, stuGPA, courseAvg,StudentNumber,CourseNumber);
    return 0;
}