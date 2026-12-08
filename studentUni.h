#include "student.h"

namespace hongyejin2649058
{
    class studentUni : public student //공개적으로 상속
    {
        std::string major;//public 멤버 함수
        void testMajor()
        {
            if (major[0] >= '0' && major[0] <= '9')
            {
                std::cout << "Wrong Major";
                std::exit(1);
            }
        }
    public:
        studentUni(const std::string& n = "No name yet", int id = 1234567, int s = 0, const std::string& m = "No major yet")
        :student{n,id,s}, major{m} //생성자
        {
            testMajor();
        }
        const std::string& getMajor() const {return major;} //major의 자료형인 std::string으로 받
        void setMajor(const std::string& m) {major = m; testMajor();}
        void print(std::ostream& os = std::cout) const
        {
            student::print(os); //상속받은 student의 내용도 출력해야하므로 student의 print 사용
            os << "Major: " << major << '\n';
        }
        //print 재정의: 부모의 함수를 자식 클래스의 상황에 맞게 다시 정의하는 것
        friend std::ostream& operator<<(std::ostream& os, const studentUni& s)
        {
            s.print(os);
            return os;
        }
        
        friend std::istream& operator>>(std::istream& is, studentUni& s) 
        {
            is >> static_cast<student&>(s); //상속 받은 student의 형의 studentUni와 다른 형이므로 형변환
            std::cout << "Enter the major: ";
            is >> s.major; //이제 studentUni의 public 멤버변수 입력받는 것
            s.testMajor();

            return is;
            //파일 설명 보충: 파일을 왜 저딴식으로 적냐? 왜냐하면 getline으로 입력한 것은 줄바꿈이 나올 때까지 읽고
            //>>로 입력한 것은 줄바꿈이나 공백을 기준으로 읽기 때문에 저렇게 쓴거다!
        }
    };
}