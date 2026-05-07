# Phase 4 Design — Conjured 아이템 구현

## 목표

미구현 요구사항인 Conjured 아이템을 Red → Green → Refactor 순서로 추가한다.  
`updateQuality()` 본문은 수정하지 않는다.

## 변경 파일

| 파일 | 변경 유형 | 단계 |
|------|----------|------|
| `GildedRose/gilded_rose_test.cpp` | 수정 (테스트 추가) | Red |
| `GildedRose/gilded_rose.cpp` | 수정 (전략 추가) | Green |
| `GildedRose/gilded_rose.h` | 변경 없음 | — |

---

## Conjured 비즈니스 규칙

- 아이템명: `"Conjured Mana Cake"`
- 만료 전: quality **-2**/day (일반 아이템의 2배)
- 만료 후 (sellIn < 0): quality **-4**/day (만료 전의 2배)
- quality 하한: 0

---

## Step 1 — Red: Conjured 테스트 작성

`gilded_rose_test.cpp`에 아래 6개 테스트를 추가한다.  
이 시점에는 Conjured가 `NormalItemStrategy`로 처리되므로 **FAIL**이 기대 동작이다.

### 테스트 케이스

| # | 테스트명 | 초기값 (sellIn, quality) | 기대값 (sellIn, quality) | 검증 의도 |
|---|---------|--------------------------|--------------------------|-----------|
| 1 | `Conjured_QualityDecreasesByTwice` | (10, 20) | (9, 18) | 만료 전: -2/day |
| 2 | `Conjured_Expired_QualityDecreasesByFour` | (0, 20) | (-1, 16) | 만료 당일: 총 -4 |
| 3 | `Conjured_Expired_QualityDecreasesByFour2` | (-1, 20) | (-2, 16) | 만료 후: -4/day |
| 4 | `Conjured_QualityNeverNegative_BeforeExpiry` | (5, 1) | (4, 0) | 하한 0 (quality=1 → -1만 적용) |
| 5 | `Conjured_QualityNeverNegative_OnExpiry` | (0, 3) | (-1, 0) | 만료 당일: 하한 0 |
| 6 | `Conjured_QualityNeverNegative_AlreadyZero` | (5, 0) | (4, 0) | quality=0 → 유지 |

### 경계값 상세 추적

**케이스 2 (sellIn=0, quality=20):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 20 |
| decreaseQuality ×2 | 0 | 18 |
| sellIn-- | -1 | 18 |
| sellIn<0 → decreaseQuality ×2 | -1 | 16 |

**케이스 4 (sellIn=5, quality=1):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 5 | 1 |
| decreaseQuality: 1→0 | 5 | 0 |
| decreaseQuality: 0→0 (하한) | 5 | 0 |
| sellIn-- | 4 | 0 |
| sellIn<0? No | 4 | 0 |

**케이스 5 (sellIn=0, quality=3):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 3 |
| decreaseQuality ×2: 3→1 | 0 | 1 |
| sellIn-- | -1 | 1 |
| sellIn<0 → decreaseQuality: 1→0, decreaseQuality: 0→0 (하한) | -1 | 0 |

---

## Step 2 — Green: ConjuredStrategy 구현

### gilded_rose.cpp 변경 내용

**상수 추가** (기존 상수 블록 끝에):
```cpp
static const string CONJURED = "Conjured Mana Cake";
```

**ConjuredStrategy 클래스 추가** (BackstagePassesStrategy 다음):
```cpp
class ConjuredStrategy : public UpdateStrategy
{
public:
    void update(Item& item) override
    {
        decreaseQuality(item);
        decreaseQuality(item);
        item.sellIn--;
        if (item.sellIn < 0)
        {
            decreaseQuality(item);
            decreaseQuality(item);
        }
    }
};
```

**makeStrategy 한 줄 추가** (NormalItemStrategy 반환 앞):
```cpp
if (item.name == CONJURED) return make_unique<ConjuredStrategy>();
```

`updateQuality()` 본문은 **수정하지 않는다**.

---

## Step 3 — Refactor

구조상 추가 리팩토링이 필요한 부분 없음.  
Phase 3에서 마련한 전략 패턴 덕분에 Green 단계의 변경이 이미 최소화되어 있다.

---

## 최종 gilded_rose.cpp 변경 부분 (diff 수준)

```
+ static const string CONJURED = "Conjured Mana Cake";

+ class ConjuredStrategy : public UpdateStrategy
+ {
+ public:
+     void update(Item& item) override
+     {
+         decreaseQuality(item);
+         decreaseQuality(item);
+         item.sellIn--;
+         if (item.sellIn < 0)
+         {
+             decreaseQuality(item);
+             decreaseQuality(item);
+         }
+     }
+ };

  static unique_ptr<UpdateStrategy> makeStrategy(const Item& item)
  {
      if (item.name == SULFURAS)         return make_unique<SulfurasStrategy>();
      if (item.name == AGED_BRIE)        return make_unique<AgedBrieStrategy>();
      if (item.name == BACKSTAGE_PASSES) return make_unique<BackstagePassesStrategy>();
+     if (item.name == CONJURED)         return make_unique<ConjuredStrategy>();
      return make_unique<NormalItemStrategy>();
  }
```

---

## 완료 기준

- Phase 0 기존 테스트 26개 + Conjured 신규 테스트 6개 = **총 32개 PASSED**
- `gilded_rose.h` 변경 없음
- `updateQuality()` 본문 변경 없음
- 빌드 경고 없음 (C4819 제외)
