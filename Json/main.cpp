// ============================================================
// main.cpp  --  프로그램 진입점 + 콘솔 UI
//
// 역할:
//   - 사용자에게 메뉴를 보여줍니다.
//   - 키보드 입력을 받아 StudentManager의 기능을 호출합니다.
//   - 결과를 화면에 출력합니다.
//
// 주의:
//   - 데이터를 직접 다루지 않습니다.
//   - StudentManager를 통해서만 데이터에 접근합니다.
// ============================================================

#include <iostream>
#include <string>
#include <limits>    // numeric_limits (입력 오류 처리용)
#include "StudentManager.h"

// ----------------------------------------------------------
// printMenu()  --  콘솔 메뉴 출력
// ----------------------------------------------------------
void printMenu()
{
    std::cout << "\n================================\n";
    std::cout << "   Student Manager (PoC)\n";
    std::cout << "================================\n";
    std::cout << "  1. 학생 추가\n";
    std::cout << "  2. 전체 목록 조회\n";
    std::cout << "  0. 종료\n";
    std::cout << "--------------------------------\n";
    std::cout << "선택 >> ";
}

// ----------------------------------------------------------
// handleAdd()  --  학생 추가 처리
//
// 사용자로부터 이름과 나이를 입력받아 StudentManager에 전달합니다.
// ----------------------------------------------------------
void handleAdd(StudentManager& manager)
{
    std::string name;
    int age;

    std::cout << "\n[학생 추가]\n";
    std::cout << "이름: ";
    std::cin >> name;

    std::cout << "나이: ";
    std::cin >> age;

    manager.add(name, age);

    std::cout << ">> '" << name << "' 학생이 추가되었습니다.\n";
}

// ----------------------------------------------------------
// handleFindAll()  --  전체 목록 출력 처리
//
// StudentManager에서 목록을 받아 화면에 출력합니다.
// ----------------------------------------------------------
void handleFindAll(const StudentManager& manager)
{
    std::cout << "\n[전체 학생 목록]\n";

    // StudentManager로부터 학생 목록을 가져옵니다.
    const std::vector<Student>& students = manager.findAll();

    if (students.empty())
    {
        std::cout << "  등록된 학생이 없습니다.\n";
        return;
    }

    std::cout << "  ID  이름          나이\n";
    std::cout << "  --  ----------    ----\n";

    // 범위 기반 for 루프: students 안의 모든 Student를 순서대로 꺼냅니다.
    for (const Student& s : students)
    {
        // 출력 폭을 고정해 표처럼 정렬합니다.
        std::cout << "  [" << s.id << "]  "
                  << s.name << "\t\t"
                  << s.age << "세\n";
    }
}

// ----------------------------------------------------------
// main()  --  프로그램 시작점
// ----------------------------------------------------------
int main()
{
    // StudentManager 객체를 하나 생성합니다.
    // 이 객체가 학생 데이터를 관리합니다.
    StudentManager manager;

    int choice = -1;  // 사용자가 선택한 메뉴 번호

    while (true)
    {
        printMenu();
        std::cin >> choice;

        // 숫자가 아닌 값을 입력했을 때 오류 상태를 초기화합니다.
        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << ">> 숫자를 입력해 주세요.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            handleAdd(manager);
            break;

        case 2:
            handleFindAll(manager);
            break;

        case 0:
            std::cout << "\n프로그램을 종료합니다.\n";
            return 0;

        default:
            std::cout << ">> 0~2 사이의 번호를 입력해 주세요.\n";
            break;
        }
    }
}
