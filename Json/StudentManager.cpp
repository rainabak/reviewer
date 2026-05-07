// ============================================================
// StudentManager.cpp  --  학생 관리자 클래스 구현 (Implementation)
//
// 역할:
//   - StudentManager.h에서 선언한 함수들의 실제 동작을 작성합니다.
//   - UI(화면 출력)는 여기에 두지 않습니다.
//     화면 출력은 main.cpp가 담당합니다.
// ============================================================

#include "StudentManager.h"

// ----------------------------------------------------------
// add()  --  학생 추가 구현
// ----------------------------------------------------------
void StudentManager::add(const std::string& name, int age)
{
    // Student 구조체 변수를 하나 만들고 값을 채웁니다.
    Student s;
    s.id   = nextId_++;  // 현재 nextId_ 값을 id로 쓰고, 이후 1 증가
    s.name = name;
    s.age  = age;

    // 채운 학생 데이터를 목록 끝에 추가합니다.
    students_.push_back(s);
}

// ----------------------------------------------------------
// findAll()  --  전체 목록 반환 구현
// ----------------------------------------------------------
const std::vector<Student>& StudentManager::findAll() const
{
    // 저장된 학생 목록을 그대로 반환합니다.
    // 복사가 아닌 참조(reference) 반환이므로 효율적입니다.
    return students_;
}
