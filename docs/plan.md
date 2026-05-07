# Gilded Rose 리팩토링 계획

## 현재 코드 분석

### 비즈니스 규칙 (gilded_rose.cpp 역분석)

| 아이템 종류 | sellIn 변화 | quality 변화 |
|---|---|---|
| 일반 아이템 | -1/day | -1/day; 만료 후 -2/day; 하한 0 |
| Aged Brie | -1/day | +1/day; 만료 후 +2/day; 상한 50 |
| Sulfuras | 변화 없음 | 변화 없음 (항상 80) |
| Backstage passes | -1/day | >10일: +1, ≤10일: +2, ≤5일: +3; 만료 후 0 |
| Conjured (미구현) | -1/day | -2/day; 만료 후 -4/day; 하한 0 |

### 현재 코드의 문제점

1. **깊은 중첩 if문** — 단일 루프 안에 4단계 이상 중첩
2. **매직 스트링** — 아이템 이름이 코드 곳곳에 하드코딩
3. **중복 조건** — `quality < 50`, `quality > 0` 체크가 반복
4. **불명확한 표현** — `quality - quality` (→ `0` 으로 바꿔야 함)
5. **테스트 부재** — 현재 테스트는 이름 동일성 1건만 검증
6. **Conjured 미구현** — 요구사항에 있으나 코드에 없음

---

## 작업 흐름 (각 Phase 공통)

각 Phase는 아래 순서를 반드시 지킨다.

1. **Design 문서 작성** — `docs/design/phaseN.md` 에 구체적인 변경 내용·인터페이스·테스트 케이스 목록 작성
2. **사람이 Design 검토** — 승인 전까지 구현 진행 금지
3. **구현** — Design 문서 대로 코드 작성
4. **사람이 코드 검토** — 승인 후 다음 Phase로 이동

---

## 리팩토링 전략

> **원칙**: 테스트를 먼저 작성하고, 모든 단계에서 테스트가 통과하는 상태를 유지하며 진행한다.  
> 각 단계는 독립적으로 빌드·테스트가 가능해야 한다.

---

## Phase 0 — 단위 테스트 작성 (코드 변경 없음)

목표: 현재 동작을 완전히 문서화하는 테스트 스위트를 완성한다.  
`gilded_rose.cpp`는 이 단계에서 **절대 수정하지 않는다**.

### 0-1. 일반 아이템

```
- [ ] 만료 전: quality -1, sellIn -1
- [ ] 만료 당일(sellIn=0 → -1 후): quality -2 (하루에 2씩 감소 시작)
- [ ] 만료 후: quality가 이미 0이면 0 유지
- [ ] quality 상한 없음(일반은 50 초과 입력 가능하나 감소만 함)
```

### 0-2. Aged Brie

```
- [ ] 만료 전: quality +1, sellIn -1
- [ ] 만료 후: quality +2 (빠르게 증가)
- [ ] quality 50 도달 시 더 이상 증가하지 않음
```

### 0-3. Sulfuras, Hand of Ragnaros

```
- [ ] sellIn 변화 없음
- [ ] quality 변화 없음
```

### 0-4. Backstage passes to a TAFKAL80ETC concert

```
- [ ] sellIn > 10: quality +1
- [ ] sellIn = 10 (경계): quality +2
- [ ] sellIn = 6 (경계): quality +2
- [ ] sellIn = 5 (경계): quality +3
- [ ] sellIn = 1: quality +3
- [ ] sellIn = 0 (만료): quality = 0
- [ ] quality 50 상한 적용
```

### 0-5. 공통 경계값

```
- [ ] quality=0인 일반 아이템 → quality는 음수가 되지 않음
- [ ] quality=50인 Aged Brie → quality는 51이 되지 않음
- [ ] 여러 아이템이 섞인 경우 각각 독립적으로 업데이트됨
```

---

## Phase 1 — 소규모 변경 (의미 명확화, 구조 유지)

목표: 동작을 바꾸지 않고 코드 가독성만 높인다.

### 1-1. 매직 스트링 → 상수 추출

```cpp
// gilded_rose.h 또는 gilded_rose.cpp 상단
static const std::string AGED_BRIE        = "Aged Brie";
static const std::string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const std::string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";
static const std::string CONJURED         = "Conjured Mana Cake";
```

### 1-2. `quality - quality` → `0`

```cpp
// 변경 전
items[i].quality = items[i].quality - items[i].quality;
// 변경 후
items[i].quality = 0;
```

### 1-3. `quality` 클램핑 헬퍼 인라인 정리

중복 `if (quality < 50)` / `if (quality > 0)` 블록을 읽기 쉬운 형태로 정돈한다 (함수 추출 전 단계).

**검증**: Phase 0 테스트 전체 통과 확인.

---

## Phase 2 — 중규모 변경 (조건 구조 단순화)

목표: 중첩을 줄이고 각 아이템 유형의 처리 경로를 명확히 분리한다.

### 2-1. 아이템 유형 판별 함수 추출

```cpp
bool isAgedBrie(const Item& item);
bool isSulfuras(const Item& item);
bool isBackstagePasses(const Item& item);
bool isConjured(const Item& item);
```

### 2-2. `updateQuality` 내부를 유형별 분기로 재구성

```cpp
for (auto& item : items) {
    if      (isSulfuras(item))         { /* no-op */ }
    else if (isAgedBrie(item))         { updateAgedBrie(item); }
    else if (isBackstagePasses(item))  { updateBackstagePasses(item); }
    else if (isConjured(item))         { updateConjured(item); }
    else                               { updateNormalItem(item); }
}
```

### 2-3. quality 클램핑 헬퍼 함수 추출

```cpp
void clampQuality(Item& item);   // [0, 50] 범위로 제한
```

**검증**: Phase 0 테스트 전체 통과 확인.

---

## Phase 3 — 대규모 변경 (전략 패턴 도입)

목표: 새 아이템 유형 추가 시 `updateQuality` 본문을 수정하지 않아도 되는 구조.

### 3-1. 업데이트 전략 인터페이스 정의

```cpp
class UpdateStrategy {
public:
    virtual void update(Item& item) = 0;
    virtual ~UpdateStrategy() = default;
};
```

### 3-2. 유형별 전략 클래스 구현

```cpp
class NormalItemStrategy       : public UpdateStrategy { ... };
class AgedBrieStrategy         : public UpdateStrategy { ... };
class SulfurasStrategy         : public UpdateStrategy { ... };
class BackstagePassesStrategy  : public UpdateStrategy { ... };
class ConjuredStrategy         : public UpdateStrategy { ... };
```

### 3-3. 전략 팩토리

```cpp
std::unique_ptr<UpdateStrategy> makeStrategy(const Item& item);
```

### 3-4. GildedRose::updateQuality 단순화

```cpp
void GildedRose::updateQuality() {
    for (auto& item : items) {
        makeStrategy(item)->update(item);
    }
}
```

**검증**: Phase 0 테스트 전체 통과 확인.

---

## Phase 4 — Conjured 아이템 구현

목표: 미구현 요구사항을 추가한다.

### 4-1. Conjured 테스트 먼저 작성 (Red)

```
- [ ] 만료 전: quality -2
- [ ] 만료 후: quality -4
- [ ] quality 하한 0
```

### 4-2. ConjuredStrategy 구현 (Green)

### 4-3. 리팩토링 (Refactor)

**검증**: Phase 0 + Phase 4 테스트 전체 통과 확인.

---

## 단계별 체크리스트

| 단계 | 작업 | 테스트 | 상태 |
|------|------|--------|------|
| Phase 0 | 전체 비즈니스 규칙 테스트 작성 | 신규 | ✅ |
| Phase 1-1 | 매직 스트링 → 상수 | 0 전체 | ⬜ |
| Phase 1-2 | `quality - quality` → `0` | 0 전체 | ⬜ |
| Phase 1-3 | quality 조건문 정리 | 0 전체 | ⬜ |
| Phase 2-1 | 유형 판별 함수 추출 | 0 전체 | ⬜ |
| Phase 2-2 | updateQuality 분기 재구성 | 0 전체 | ⬜ |
| Phase 2-3 | clampQuality 추출 | 0 전체 | ⬜ |
| Phase 3-1~4 | 전략 패턴 도입 | 0 전체 | ⬜ |
| Phase 4 | Conjured 구현 | 0 + 4 | ⬜ |

---

## 참고

- 테스트 커버리지 측정:  
  ```
  'C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe' --sources C:*.cpp --export_type=html:coverage -- .\x64\Debug\GildedRose.exe
  ```
  결과 리포트: `.\Coverage\` 디렉토리
- Google Test / Google Mock 1.11.0 사용 (NuGet: gmock.1.11.0)
- 빌드: Visual Studio 2022, C++20, x64 Debug
