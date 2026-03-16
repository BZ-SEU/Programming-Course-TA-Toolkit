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
int main(){
    double StudGrade[STU_NUM][COURSE_NUM]={};
    double Credit[COURSE_NUM]={3,4,2.5,3,2};
    double stuGPA[STU_NUM]={};
    double courseAvg[COURSE_NUM]={};
    int stuNum=STU_NUM;
    CreateData(StudGrade,stuNum);
    CalcStuGPA(StudGrade,Credit,stuGPA,stuNum);
    CalcCourseAvg(StudGrade,courseAvg,stuNum);
    print(StudGrade, stuGPA, courseAvg,stuNum);
}