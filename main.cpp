#include "studentUni.h"
#include <sstream>
#include <fstream>

namespace hongyejin2649058
{
    void parsingStudentUni(std::iostream& io)
    {
        io.clear();
        io.seekg(0, std::ios::beg); 
        //seekg-> 읽기 위치를 이동시키는 함수
        //0-> 이동할 거리 
        //std::ios::beg-> 파일의 시작 위치를 기준으로, 즉 시작 위치를 기준으로 0만큼, 움직이지 않고 처음부터 읽겠다는 것

        studentUni s;

        std::streambuf* origbuf(std::cout.rdbuf());
        std::cout.rdbuf(nullptr);
        io >> s; // s의 내용 읽고 저장
        std::cout.rdbuf(origbuf);

        io.clear();
        io.seekp(0, std::ios::end); //s의 내용 뒤에서 부터 입력 시작

        io << s;
        //seekp->쓰기 위치 이동 (put)
        //std::ios::end->파일의 끝을 기준으로 함
    }
}

int main()
{
    using namespace hongyejin2649058;

    studentUni s1;
    s1.setName("Lee");
    s1.setId(2649059);
    s1.setScore(90);
    s1.setGrade('A');
    s1.setMajor("Engineering");
    s1.print();

    studentUni s2{"Lee", 2345678, 90, "Communication"};
    std::cout << s2;

    std::stringstream ss;
    std::string s{"Hong\n2649058 100 A\n"};

    ss << s;
    parsingStudentUni(ss);
    std::cout << ss.str(); 
    //Hong
    // 2649058 100 A
    // Hong (2649058): 100 (A)
    // Major: A
    
    //str->stringstream 내부 버퍼에 저장된 문자열을 가져오거나, 새로운 문자열로 바꿀 때 사용
    //ss는 문자열 스트림이기 때문에 파일읽지X
    //단순히 내가 넣어 준 문자열을 저장, "studentUniData.txt"
    std::fstream fs{"studentUniData.txt"};
    if(!fs)
    {
        std::cout << "input file fail\n";
        std::exit(1);
    }

    parsingStudentUni(fs);
    return 0;

}

//결과값

//Lee (2649059): 090 (A)
// Major: Engineering
// Lee (2345678): 090 (A)
// Major: Communication
// studentUniData.txtstudentUniData.txt (1234567): 000 (F) -> ss가 받은 s를 이름으로 인식..?
// Major: No major yet

// stringstream 객체를 선언합니다. 
// string 객체를 선언, 4. 클래스3io.txt의 값으로 초기화합니다. 
// stringstream 객체에 string 객체를 써줍니다. 
// parsing클래스3 함수에 인자 stringstream 객체를 넣어 호출합니다. 
// 표준스트림으로 stringstream 객체의 버퍼값을 출력합니다.  

// fstream 객체를 선언하고 4. 클래스3io.txt 파일을 연결시킵니다. 
// 파일을 잘 읽었는지 체크를 해 준 후 parsing클래스3 함수에 인자로 fstream 객체를 넣어 호출합니다.