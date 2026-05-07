# Phase 0 Design — 단위 테스트 작성

## 목표

`gilded_rose.cpp`를 **수정하지 않고**, 현재 동작을 완전히 검증하는 테스트 스위트를 작성한다.  
이후 모든 Phase의 리팩토링은 이 테스트들이 전부 통과하는 상태를 유지해야 한다.

## 변경 파일

| 파일 | 변경 유형 |
|------|----------|
| `GildedRose/gilded_rose_test.cpp` | 수정 (테스트 추가) |

`gilded_rose.cpp`, `gilded_rose.h`, `main.cpp` 은 **변경 없음**.

---

## 현재 코드 동작 정밀 분석

`updateQuality()` 의 실행 순서:

```
① quality 1차 조정  (sellIn 감소 전)
② sellIn 감소       (Sulfuras 제외)
③ quality 2차 조정  (sellIn 감소 후, sellIn < 0 인 경우만)
```

이 순서 때문에 `sellIn=0` 아이템은 ①에서 한 번, ③에서 한 번 — 하루에 2번 quality가 변한다.

---

## 테스트 케이스 목록

테스트 픽스처: `TEST(GildedRoseTest, <TestName>)`  
공통 패턴: Arrange → Act(`app.updateQuality()`) → Assert

---

### 1. 일반 아이템 (Normal Item)

아이템명: `"Normal Item"` (Sulfuras·Aged Brie·Backstage passes 가 아닌 임의 문자열)

| # | 테스트명 | 초기값 (sellIn, quality) | 기대값 (sellIn, quality) | 검증 의도 |
|---|---------|--------------------------|--------------------------|-----------|
| 1 | `NormalItem_QualityDecreasesBy1` | (10, 20) | (9, 19) | 매일 quality -1, sellIn -1 |
| 2 | `NormalItem_SellInZero_QualityDecreasesByTwice` | (0, 20) | (-1, 18) | 만료 당일: quality -2 |
| 3 | `NormalItem_Expired_QualityDecreasesByTwice` | (-1, 20) | (-2, 18) | 만료 후: quality -2/day |
| 4 | `NormalItem_QualityNeverNegative_BeforeExpiry` | (5, 0) | (4, 0) | quality=0 → 감소 없음 |
| 5 | `NormalItem_QualityNeverNegative_OnExpiry` | (0, 1) | (-1, 0) | 만료 당일: ①에서 0 → ③ 감소 안 함 |
| 6 | `NormalItem_QualityNeverNegative_AfterExpiry` | (-1, 0) | (-2, 0) | 만료 후 quality=0 → 유지 |

**경계값 상세 추적 (케이스 5)**  
- ① quality=1 → 0  
- ② sellIn=0 → -1  
- ③ sellIn < 0: quality=0 > 0? No → 변화 없음  
- 결과: (-1, 0)

---

### 2. Aged Brie

| # | 테스트명 | 초기값 (sellIn, quality) | 기대값 (sellIn, quality) | 검증 의도 |
|---|---------|--------------------------|--------------------------|-----------|
| 1 | `AgedBrie_QualityIncreasesBy1` | (10, 20) | (9, 21) | 매일 quality +1 |
| 2 | `AgedBrie_Expired_QualityIncreasesByTwice` | (0, 20) | (-1, 22) | 만료 당일: quality +2 |
| 3 | `AgedBrie_Expired_QualityIncreasesByTwice2` | (-1, 20) | (-2, 22) | 만료 후: quality +2/day |
| 4 | `AgedBrie_QualityMaxAt50` | (5, 50) | (4, 50) | 상한 50 유지 |
| 5 | `AgedBrie_QualityCapAt50_OnExpiry` | (0, 49) | (-1, 50) | 만료 당일: ①+1=50 → ③ 상한 도달 |
| 6 | `AgedBrie_QualityCapAt50_AlreadyMax_OnExpiry` | (0, 50) | (-1, 50) | 만료 당일: 이미 50 → 유지 |

**경계값 상세 추적 (케이스 5)**  
- ① quality=49 < 50 → quality=50  
- ② sellIn=0 → -1  
- ③ sellIn < 0, Aged Brie: quality=50 < 50? No → 변화 없음  
- 결과: (-1, 50)

---

### 3. Sulfuras, Hand of Ragnaros

| # | 테스트명 | 초기값 (sellIn, quality) | 기대값 (sellIn, quality) | 검증 의도 |
|---|---------|--------------------------|--------------------------|-----------|
| 1 | `Sulfuras_NeverChanges` | (0, 80) | (0, 80) | sellIn·quality 모두 불변 |
| 2 | `Sulfuras_NeverChanges_WhenExpired` | (-1, 80) | (-1, 80) | 만료 상태에서도 불변 |

---

### 4. Backstage passes to a TAFKAL80ETC concert

quality 증가 규칙 (①단계에서 sellIn **감소 전** 값 기준):

| sellIn 값 | quality 변화 |
|-----------|-------------|
| > 10 | +1 |
| ≤ 10 (< 11) | +2 |
| ≤ 5 (< 6) | +3 |
| 만료 후 (sellIn이 ①후 → -1) | = 0 |

| # | 테스트명 | 초기값 (sellIn, quality) | 기대값 (sellIn, quality) | 검증 의도 |
|---|---------|--------------------------|--------------------------|-----------|
| 1 | `BackstagePasses_QualityIncreasesBy1_MoreThan10Days` | (15, 20) | (14, 21) | >10일: +1 |
| 2 | `BackstagePasses_QualityIncreasesBy1_11Days` | (11, 20) | (10, 21) | sellIn=11: +1 (경계 바깥) |
| 3 | `BackstagePasses_QualityIncreasesBy2_10Days` | (10, 20) | (9, 22) | sellIn=10: +2 (경계 진입) |
| 4 | `BackstagePasses_QualityIncreasesBy2_6Days` | (6, 20) | (5, 22) | sellIn=6: +2 (경계 바깥) |
| 5 | `BackstagePasses_QualityIncreasesBy3_5Days` | (5, 20) | (4, 23) | sellIn=5: +3 (경계 진입) |
| 6 | `BackstagePasses_QualityIncreasesBy3_1Day` | (1, 20) | (0, 23) | sellIn=1: +3 |
| 7 | `BackstagePasses_QualityDropsToZero_AfterConcert` | (0, 20) | (-1, 0) | 콘서트 종료: quality=0 |
| 8 | `BackstagePasses_QualityCapAt50_10Days` | (10, 49) | (9, 50) | +2이나 50 상한 |
| 9 | `BackstagePasses_QualityCapAt50_5Days` | (5, 49) | (4, 50) | +3이나 50 상한 |
| 10 | `BackstagePasses_QualityCapAt50_AlreadyMax` | (5, 50) | (4, 50) | 이미 50이면 유지 |

**경계값 상세 추적 (케이스 7: 콘서트 당일)**  
- ① quality=20 < 50 → +1=21; sellIn=0 < 11 → +1=22; sellIn=0 < 6 → +1=23  
- ② sellIn=0 → -1  
- ③ sellIn < 0, Backstage passes → quality=0  
- 결과: (-1, 0)

---

### 5. 복수 아이템

| # | 테스트명 | 설명 |
|---|---------|------|
| 1 | `MultipleItems_EachUpdatedIndependently` | 일반 아이템 + Aged Brie 혼재 시 각각 독립적으로 업데이트됨 확인 |

초기: `[("Normal Item", 5, 10), ("Aged Brie", 3, 10)]`  
기대: `[("Normal Item", 4, 9), ("Aged Brie", 2, 11)]`

---

## 테스트 코드 구조 스케치

```cpp
// gilded_rose_test.cpp

#include "gmock/gmock.h"
#include "gilded_rose.h"

using std::vector;
using std::string;

// 기존 테스트 유지
TEST(GildedRoseTest, Foo) { ... }

// 일반 아이템
TEST(GildedRoseTest, NormalItem_QualityDecreasesBy1) { ... }
// ... (위 목록 순서대로)

// Aged Brie
TEST(GildedRoseTest, AgedBrie_QualityIncreasesBy1) { ... }
// ...

// Sulfuras
TEST(GildedRoseTest, Sulfuras_NeverChanges) { ... }
// ...

// Backstage passes
TEST(GildedRoseTest, BackstagePasses_QualityIncreasesBy1_MoreThan10Days) { ... }
// ...

// 복수 아이템
TEST(GildedRoseTest, MultipleItems_EachUpdatedIndependently) { ... }
```

---

## 완료 기준

- 위 24개 테스트가 모두 `PASSED` 상태
- `gilded_rose.cpp` 변경 없음
- 빌드 경고 없음 (x64 Debug)
