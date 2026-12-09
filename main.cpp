#include "eBook.h"
#include <memory>
#include <vector>

// -try구문안에 객체를 입력받고, 출력하는 테스트를 해보기 

// -catch구문에서는 예외클래스를 잡습니다. 

// cerr을 이용해 메시지를 콘솔창으로 출력합니다. 

// 1. 본인이름학번의 네임스페이스

// -본인이름학번 네임스페이스 예: 이름이 김프로이고 학번이 3727500일 경우 KimPro3727500

// using 지시자는 cpp파일에서는 영역 { block } 안에서 사용, 헤더파일엔 using 지시자는 사용하지 않고 네임스페이스 지정자를 사용합니다.

// -using 지시자 예: { using namespace std; cout << "Enter your id: "; }

// -네임스페이스 지정자 예: std::cout << "Enter your id: ";
int main()
{
    using namespace Leeseonghui2649027; 
    eBook e{"Programming", 1, 10000, 80};
    e.print(); 
    book b{e}; b.print();
    
    eBook* ePtr{&e}; ePtr->print(); // e를 참조하는데 e는 eBook형, eBook에 있는 print함수를 호출함. 
    book* bPtr{ePtr}; bPtr->print(); //bPtr은 book형인 ePtr을 가리키지만, ePtr은 eBook형의 e를 가리키므로 
    //결국에는 eBook의 print함수가 호출됨. 
    std::cout << std::endl;    

    book* dbPtr{new eBook{"engineering", 2, 30000, 80} }; dbPtr->print(); //eBook.print()가 호출됨. 
    //delete dbPtr;
    std::cout << std::endl;

    std::unique_ptr<book> up{std::make_unique<eBook>("C", 3, 30000, 90)}; up->print();

    // std::vector로도 테스트 (포인터변수, 동적할당, 스마트포인터로 각각 모두 다 해보기)

    // 클래스1 객체형 std::vector를 선언하고 첫번째에는 클래스1형, 두번째에는 클래스3형을 넣어준 후 각각 print함수 호출
    std::vector<book*> v1; 
    v1.push_back (ePtr); v1.push_back (bPtr); v1.push_back(dbPtr);
    for (const auto& vi : v1) vi->print(); std::cout << std::endl; // 세개다 dynamic으로 햇다면 for구문으로 지워야 함. 
    // 포인터변수, 동적할당, 스마트포인터
    delete dbPtr; 

    std::vector<std::unique_ptr<book> > v2; v2.push_back(std::move(up)); for (const auto& vi : v2) vi->print(); 
    try 
    {
        book b{"title1", 1, -1}; //invalidbook으로 잡아줌 
        
    }
    catch(const myException& e) //&는 해도 되고 안 해도됨 
    {
        std::cerr << e.getMessage(); //플로싱의 개념이 있음 

    }
    
    
    
    return 0; //std::move를 해야 함. 그 이유는 shared가 아니라 unique이기 때문.
}






// 3. 클래스3.h: 지난 실습에서 만든 클래스를 이용

// -print함수를 가상으로 



// 4. main.cpp: 테스트

// -slicing problem
    
// 클래스3 객체를 원하는 값으로 초기화하여 선언한 후 print함수 호출

// 클래스1 객체를 클래스3 객체로 초기화하여 선언한 후 print함수 호출

// -slicing problem defeated (pointer)

// 클래스3 객체를 가리키는 포인터변수 선언한 후 print함수 호출

// 클래스1을 가리키는 포인터변수를 선언, 클래스3 객체를 가리키는 포인터변수를 할당 후 print함수 호출

// -slicing problem defeated (dynamic)

// 클래스1을 가리키는 포인터변수를 선언, 클래스3으로 동적할당, print함수 호출, 동적할당 해제

// -slicing problem defeated (smart pointer)

// 스마트포인터로도 테스트



// std::vector로도 테스트

// 클래스1 객체형 std::vector를 선언하고 첫번째에는 클래스1형, 두번째에는 클래스3형을 넣어준 후 각각 print함수 호출

// 포인터변수, 동적할당, 스마트포인터