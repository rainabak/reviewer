# Phase 2 Design — 중규모 변경 (조건 구조 단순화)

## 목표

중첩 if문을 제거하고, 각 아이템 유형의 처리 경로를 독립된 함수로 분리한다.  
`updateQuality()` 본문은 유형 분기 + 위임 호출만 남긴다.  
동작은 Phase 0 테스트 기준으로 완전히 동일해야 한다.

## 변경 파일

| 파일 | 변경 유형 |
|------|----------|
| `GildedRose/gilded_rose.cpp` | 수정 |
| `GildedRose/gilded_rose.h` | 변경 없음 |
| `GildedRose/gilded_rose_test.cpp` | 변경 없음 |

---

## 변경 2-1 — 유형 판별 함수 추출

`gilded_rose.cpp` 내 `static` 함수로 추가 (공개 인터페이스 변경 없음).

```cpp
static bool isAgedBrie(const Item& item)       { return item.name == AGED_BRIE; }
static bool isSulfuras(const Item& item)        { return item.name == SULFURAS; }
static bool isBackstagePasses(const Item& item) { return item.name == BACKSTAGE_PASSES; }
```

---

## 변경 2-2 — quality 증감 헬퍼 함수 추출

계획의 `clampQuality` 대신, 증가/감소 의도를 분리한 두 함수로 설계한다.  
(`clampQuality` 는 사후 보정이지만, 이 방식은 각 연산의 의도를 직접 표현한다.)

```cpp
static void increaseQuality(Item& item) { if (item.quality < 50) item.quality++; }
static void decreaseQuality(Item& item) { if (item.quality > 0)  item.quality--; }
```

---

## 변경 2-3 — 유형별 업데이트 함수 추출

### updateNormalItem

```cpp
static void updateNormalItem(Item& item)
{
    decreaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        decreaseQuality(item);
}
```

**동작 추적 (sellIn=0, quality=20):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 20 |
| decreaseQuality | 0 | 19 |
| sellIn-- | -1 | 19 |
| sellIn<0 → decreaseQuality | -1 | 18 |

**동작 추적 (sellIn=0, quality=1):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 1 |
| decreaseQuality | 0 | 0 |
| sellIn-- | -1 | 0 |
| sellIn<0 → decreaseQuality (quality=0, 조건 불충족) | -1 | 0 |

---

### updateAgedBrie

```cpp
static void updateAgedBrie(Item& item)
{
    increaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        increaseQuality(item);
}
```

**동작 추적 (sellIn=0, quality=20):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 20 |
| increaseQuality | 0 | 21 |
| sellIn-- | -1 | 21 |
| sellIn<0 → increaseQuality | -1 | 22 |

**동작 추적 (sellIn=0, quality=49):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 49 |
| increaseQuality | 0 | 50 |
| sellIn-- | -1 | 50 |
| sellIn<0 → increaseQuality (quality=50, 조건 불충족) | -1 | 50 |

---

### updateBackstagePasses

```cpp
static void updateBackstagePasses(Item& item)
{
    increaseQuality(item);
    if (item.sellIn < 11) increaseQuality(item);
    if (item.sellIn < 6)  increaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = 0;
}
```

> **주의**: `sellIn` 체크는 `sellIn--` **이전** 값 기준이다. 원본과 동일한 순서를 유지한다.

**동작 추적 (sellIn=10, quality=20):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 10 | 20 |
| increaseQuality | 10 | 21 |
| sellIn=10 < 11 → increaseQuality | 10 | 22 |
| sellIn=10 < 6? No | 10 | 22 |
| sellIn-- | 9 | 22 |
| sellIn<0? No | 9 | 22 |

**동작 추적 (sellIn=5, quality=20):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 5 | 20 |
| increaseQuality | 5 | 21 |
| sellIn=5 < 11 → increaseQuality | 5 | 22 |
| sellIn=5 < 6 → increaseQuality | 5 | 23 |
| sellIn-- | 4 | 23 |
| sellIn<0? No | 4 | 23 |

**동작 추적 (sellIn=0, quality=20):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 0 | 20 |
| increaseQuality | 0 | 21 |
| sellIn=0 < 11 → increaseQuality | 0 | 22 |
| sellIn=0 < 6 → increaseQuality | 0 | 23 |
| sellIn-- | -1 | 23 |
| sellIn<0 → quality=0 | -1 | 0 |

**동작 추적 (sellIn=10, quality=49):**

| 단계 | sellIn | quality |
|------|--------|---------|
| 초기 | 10 | 49 |
| increaseQuality | 10 | 50 |
| sellIn=10 < 11 → increaseQuality (quality=50, 불충족) | 10 | 50 |
| sellIn=10 < 6? No | 10 | 50 |
| sellIn-- | 9 | 50 |

---

## 변경 2-4 — updateQuality 단순화

인덱스 기반 루프 → range-based for, 중첩 if → 유형별 위임

```cpp
void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        if      (isSulfuras(item))        { /* 변화 없음 */ }
        else if (isAgedBrie(item))        { updateAgedBrie(item); }
        else if (isBackstagePasses(item)) { updateBackstagePasses(item); }
        else                              { updateNormalItem(item); }
    }
}
```

---

## 최종 코드 (변경 후 전체)

```cpp
#include "gilded_rose.h"

using std::vector;
using std::string;

static const string AGED_BRIE        = "Aged Brie";
static const string SULFURAS         = "Sulfuras, Hand of Ragnaros";
static const string BACKSTAGE_PASSES = "Backstage passes to a TAFKAL80ETC concert";

static bool isAgedBrie(const Item& item)       { return item.name == AGED_BRIE; }
static bool isSulfuras(const Item& item)        { return item.name == SULFURAS; }
static bool isBackstagePasses(const Item& item) { return item.name == BACKSTAGE_PASSES; }

static void increaseQuality(Item& item) { if (item.quality < 50) item.quality++; }
static void decreaseQuality(Item& item) { if (item.quality > 0)  item.quality--; }

static void updateNormalItem(Item& item)
{
    decreaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        decreaseQuality(item);
}

static void updateAgedBrie(Item& item)
{
    increaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        increaseQuality(item);
}

static void updateBackstagePasses(Item& item)
{
    increaseQuality(item);
    if (item.sellIn < 11) increaseQuality(item);
    if (item.sellIn < 6)  increaseQuality(item);
    item.sellIn--;
    if (item.sellIn < 0)
        item.quality = 0;
}

GildedRose::GildedRose(vector<Item>& items) : items(items)
{
}

void GildedRose::updateQuality()
{
    for (auto& item : items)
    {
        if      (isSulfuras(item))        { /* 변화 없음 */ }
        else if (isAgedBrie(item))        { updateAgedBrie(item); }
        else if (isBackstagePasses(item)) { updateBackstagePasses(item); }
        else                              { updateNormalItem(item); }
    }
}
```

---

## 완료 기준

- Phase 0 테스트 26개 전부 `PASSED`
- `gilded_rose.h`, `gilded_rose_test.cpp` 변경 없음
- 빌드 경고 없음 (C4819 제외)
