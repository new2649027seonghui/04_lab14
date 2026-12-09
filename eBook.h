//#pragma once 안해도 되는 이유: 이미 my 
#include "book.h"
// 1. 본인이름학번의 네임스페이스
// -본인이름학번 네임스페이스 예: 이름이 김프로이고 학번이 3727500일 경우 KimPro3727500
// using 지시자는 cpp파일에서는 영역 { block } 안에서 사용, 헤더파일엔 using 지시자는 사용하지 않고 네임스페이스 지정자를 사용합니다.
// -using 지시자 예: { using namespace std; cout << "Enter your id: "; }
// -네임스페이스 지정자 예: std::cout << "Enter your id: ";
// 2. 클래스1.h: 지난 실습에서 만든 클래스1 사용 및 변경
// -input: 매개변수를 std::istream&로, 기본값은 std::cin으로
// -입력연산자>>: input함수를 이용
// -print: 매개변수를 std::ostream&로, 기본값은 std::cout으로, 공백채움문자설정과 출력폭설정으로 변경하기 (멤버함수나 조작기 이용)
// -출력연산자<<: print함수를 이용
// 3. 클래스3.h: 클래스1을 공개적으로 상속하는 클래스3 정의
// 1의 본인이름학번의 네임스페이스 안에 클래스를 정의하고 멤버함수들도 모두 인라인으로 구현합니다. 
// private 
// -멤버 추가
// -추가한 멤버의 조건이 맞지 않을 경우 프로그램 종료하는 test멤버함수
// public 멤버함수
// -생성자: 모든 멤버변수 초기화, 기본값 설정, 클래스1 생성자 호출, test멤버함수 호출
// -접근함수들: 추가한 멤버 get, set함수
// -print(재정의)
// -출력연산자<<
// -입력연산자>>



// 3. 클래스3.h: 지난 실습에서 만든 클래스를 이용

// -print함수를 가상으로 
namespace Leeseonghui2649027
{
    class eBook : public book 
    {
        int rate; 
        void testRate()
        {
            if (rate<0 || rate > 100)
            {
                throw myException{"Invalid ebook rate\n"};
            }
        }
    public:
        eBook (const std::string& t = "no title yet", int d = 1, int p = 0, int r =80)
        :book{t,d,p}, rate{r} { testRate();}
        int getRate() const {return rate; }
        int getPrice() const override 
        {
            return price *rate/100 ;
        } 
        void setRate(int r) { rate =r; testRate();  }
        virtual void print(std::ostream& os = std::cout) const override //상속을 이용하기 떄문에 가능 ) const // book b; b.print(); 
        {
            os << title << "(";
            os.width(4); os.fill('0');
            os << id << "): " << getPrice() << " won (eBook) " << rate << "%"<<'\n';
        }
        friend std::ostream& operator<<(std::ostream& os, const eBook& e)
        {
            e.print(os); 
            return os; 
        }
        friend std::istream& operator>>(std::istream& is, eBook& e)
        {
            
            is >> static_cast<book&>(e);
            std::cout << "Enter eBook rate:";
            is >> e.rate;  e.testRate();
            return is; 
        }
    };


}